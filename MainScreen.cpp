// =====================================================================
//  MainScreen.cpp  -  Kampüs Ağı ana penceresinin çalışma anı kodu
//
//  Kontroller (yer, renk, yazı) MainScreen.h içindedir ve Visual Studio
//  tasarım ekranında sürükle-bırak ile düzenlenebilir. Bu dosya:
//   1) yumuşak görünümü uygular (yuvarlak köşe, imleçle büyüme, halkalar)
//   2) saf C++ çekirdeğini bağlar (AVL, Trie, Dijkstra, Stack, Queue,
//      Min-Heap, takas grafı, dolap yöneticisi)
//   3) düğme ve sekme olaylarını yönetir
//
//  Tasarım ekranında bir kontrolün Tag özelliğine yazarsan:
//    card   -> yuvarlak köşe + imleç gelince büyür (küçük kartlar)
//    panel  -> yalnızca yuvarlak köşe (büyük kartlar, formlar)
//    btn    -> yuvarlak köşe + hafif büyüme
//    circle -> daire (avatar)
//
//  Doluluk sayıları gerçek veriden hesaplanır (ComputeOccupancy): şu an
//  süren rezervasyonlar + alanların anlık doluluğu (currentOccupancy).
//  Sensör / turnike verisi gelince yalnızca currentOccupancy'yi güncellemen yeter.
//  Haritadaki rota, kampüs grafında Dijkstra / A* ile hesaplanır.
// =====================================================================
#include "MainScreen.h"
#include "UiKit.h"
#include "MapCanvas.h"          // CampusConfig.h de buradan gelir
#include "CampusSetupForm.h"
#include "UiFx.h"
#include "UiSkin.h"         // yumuşak görünüm (yuvarlak kutular, açılır listeler, geçişler)
#include "AccountRules.h"
#include "AdminDialogs.h"     // kurum yöneticisi: öğrenci listesi, kayıt defteri
#include "UiWidgets.h"       // duyurular, çalışma odası, saatler, öneri listesi, bildirim kutusu, takas zinciri

#include <string>
#include <vector>
#include <cstdlib>
#include <cctype>
#include "AVLTree.h"
#include "HashTable.h"     // kendi hash tablomuz (hazir unordered_map yerine)
#include "MinHeap.h"       // kendi min-heap'imiz (hazir priority_queue yerine)
#include "Trie.h"
#include "SortSearchEngine.h"
#include "ActionStack.h"
#include "WaitlistQueue.h"
#include "Reservation.h"
#include "User.h"
#include "FacilityNode.h"
#include "SensoryFilter.h"
#include "BarterGraph.h"
#include "LockerEscrowManager.h"
#include "GhostBusterEngine.h"
#include "CampusGraph.h"
#include "FileManager.h"

// Metin kutularına gri ipucu yazısı (Windows EM_SETCUEBANNER mesajı)
ref class KampusNative abstract sealed
{
public:
    [System::Runtime::InteropServices::DllImport("user32.dll", CharSet = System::Runtime::InteropServices::CharSet::Unicode, EntryPoint = "SendMessageW")]
    static System::IntPtr SendMessage(System::IntPtr hWnd, int msg, System::IntPtr wParam, System::String^ lParam);
};

// ---------------------------------------------------------------------
//  Saf C++ çekirdek nesneleri (pencere ömrü boyunca yaşar)
// ---------------------------------------------------------------------
namespace {
    SmartCampus::Trie* g_trie = nullptr;
    SmartCampus::AVLTree<int, SmartCampus::Reservation>* g_resTree = nullptr;
    SmartCampus::ActionStack<SmartCampus::UserAction>* g_undo = nullptr;
    SmartCampus::HashTable<std::string, SmartCampus::WaitlistQueue<SmartCampus::WaitlistEntry>>* g_waitlists = nullptr;
    SmartCampus::HashTable<std::string, SmartCampus::User>* g_users = nullptr;
    std::vector<SmartCampus::Reservation>* g_cancelled = nullptr;
    std::vector<SmartCampus::FacilityNode>* g_spots = nullptr;
    std::vector<int>* g_selfResIds = nullptr;
    SmartCampus::BarterGraph* g_barter = nullptr;
    SmartCampus::LockerEscrowManager* g_lockers = nullptr;
    SmartCampus::GhostBusterEngine* g_ghost = nullptr;
    SmartCampus::CampusGraph* g_campus = nullptr;
    std::string* g_userId = nullptr;
    int g_nextResId = 3001;
    int g_nextItemId = 100;

    // Kalıcı kayıt dosyaları (çalışma klasöründeki data/ altında)
    // Demo modunda konsol menüsüyle ortak dosyalar; okul (kurum) modunda data/kurum/ altı
    const char* g_saveUsers = "data/users_trust_score.csv";
    const char* g_saveReservations = "data/gui_reservations.json";
    const char* g_saveBarter = "data/gui_barter.json";
    bool g_loaded = false;   // kayıtlar okunmadan dosyaya yazılmaz

    // Ana sayfa kartları: 0 Derslik, 1 Kütüphane, 2 Yemekhane, 3 Spor, 4 Otopark, 5 Dolap
    // (ComputeOccupancy her 5 saniyede rezervasyonlardan yeniden hesaplar)
    int g_used[6] = { 0, 0, 0, 0, 0, 0 };
    int g_cap[6] = { 1, 1, 1, 1, 1, 10 };
    bool g_hasCat[6] = { true, true, true, true, true, true };   // okulda bu tür alan tanımlı mı
    int g_hallSpots = 0;   // derslik kartındaki yerlerden kaçı konferans salonu

    // Sıralama ve arama için karşılaştırıcılar (lambda yerine: C++/CLI sınıf üyelerinde lambda yok)
    struct IntLess { bool operator()(int a, int b) const { return a < b; } };
    struct KeyLess {
        bool operator()(const std::pair<long long, int>& a, const std::pair<long long, int>& b) const { return a.first < b.first; }
    };
    struct ResIdKey { int operator()(const SmartCampus::Reservation& r) const { return r.reservationId; } };
    struct ItemIdLess {
        bool operator()(const SmartCampus::BarterItem& a, const SmartCampus::BarterItem& b) const { return a.itemId < b.itemId; }
    };
}

namespace CampusReservationNetwork {

    using namespace System;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Windows::Forms;
    using namespace System::Collections::Generic;

    // -----------------------------------------------------------------
    //  Formun çalışma anı durumu (tek ana pencere olduğu için statik)
    // -----------------------------------------------------------------
    ref class AppState abstract sealed
    {
    public:
        static bool userReady;
        static bool devMode;
        static bool filling;
        static int logoClicks;
        static DateTime logoFirstClick;
        static bool isGuest;
        static String^ userName;
        static String^ userEmail;
        static String^ userDept;
        static int clockTicks;
        static System::Windows::Forms::Timer^ clock;
        static System::Windows::Forms::Timer^ barterTimer;
        static ListBox^ suggestions;
        static List<String^>^ suggestTargets;
        static System::Windows::Forms::ContextMenuStrip^ profileMenu;
        static System::Windows::Forms::ContextMenuStrip^ notifMenu;
        static List<String^>^ notifications;
        static int unread;
        static Dictionary<String^, String^>^ names;
        static List<String^>^ searchTexts;
        static List<String^>^ searchTargets;
        static Dictionary<int, DateTime>^ resDay;
        static Dictionary<int, String^>^ resPurpose;
        static Dictionary<int, cli::array<String^>^>^ listing;
        static Dictionary<Control^, int>^ cardOf;
        static Dictionary<String^, String^>^ measured;
        static Dictionary<Control^, System::Drawing::Font^>^ baseFonts;
        static Dictionary<Control^, Color>^ baseColors;
        static Dictionary<int, bool>^ remindedStart;
        static Dictionary<int, bool>^ remindedEnd;
        static cli::array<Panel^>^ rings;
        static cli::array<Label^>^ values;
        static cli::array<Panel^>^ cards;
        static Random^ rng;
        static CampusConfig^ config;           // okulun kampüs kurulumu (ya da demo kampüs)
        static bool demoMode;                  // true: sunum için örnek veri
        static List<String^>^ placeIds;        // haritadaki açılır listelerin düğüm sırası
        static int activeResId;
        static int selectedResId;
        static int qrId;
        static int myItemId;
        static int cycleId;
        static int barterStep;
        static List<int>^ cycleItems;
        static int receiveItemId;
        static DateTime barterDeadline;
        static bool ghostActive;
        static int ghostResId;
        static DateTime ghostDeadline;
        static String^ ghostCode;
        static bool raceDone;
        static double raceQs;
        static double raceMs;
        static double raceHs;
        static long long raceQsCmp;
        static long long raceMsCmp;
        static long long raceHsCmp;
        static int raceN;
        static int raceQsN;
        static bool highContrast;
        static bool isAdmin;                   // kurum yöneticisi (Yönetim paneli açık)
        static Button^ adminNav;               // menüdeki "Yönetim" düğmesi
        static bool largeText;
        static Image^ avatar;
        static String^ lockerStation;
        static int lockerMeters;
        static Dictionary<String^, List<String^>^>^ spotGroups;   // aramadaki alan grubu -> o grubun yerleri
        static String^ pinnedSpot;             // aramadan seçilen yer / grup: rezervasyon önce oraya yapılır
        // Tema: kullanıcının seçtiği renk (profil + uygulama vurgusu)
        static Color accent;
        static Dictionary<Control^, int>^ themeRoles;
        // Ana sayfa: yaklaşan rezervasyon kartları
        static List<int>^ upcomingIds;
        static int upcomingTotal;
        static List<RectangleF>^ upHits;       // tıklanabilir alanlar (son çizimden)
        static List<String^>^ upActs;          // her alanın işi: "res:12", "nav:3", "all"
        static int upHover;
        // Rezervasyon listem: imlecin üzerinde olduğu satır
        static int hoverResRow;
        static Dictionary<Control^, int>^ cardStripes;   // kart -> üst şerit rengi (0 = tema rengi)
        // 9 Aralık: SORUNLAR listesi
        static SuggestHost^ suggestHost;       // "Bunu mu arıyorsunuz?" kutusu
        static AnnounceCard^ announceCard;     // ana sayfa: duyurular (yalnızca yönetici yazar)
        static StudyCard^ studyCard;           // ana sayfa: ortak çalışma odası
        static HoursCard^ hoursCard;           // ana sayfa: açılış saatleri
        static System::Windows::Forms::Timer^ chainTimer;   // takas zinciri ve çizimler için yumuşak animasyon
        static float chainPhase;
        static String^ lockerStationId;        // seçilen dolap istasyonunun harita kimliği
        static List<Control^>^ ortamControls;  // Ortam satırı (yalnızca kütüphane seçiliyken görünür)
        static Button^ mapEditButton;          // Harita: yöneticiye "Haritayı düzenle"
        static float uiScale;                  // ekran ölçeği (tasarım 120 dpi = 1.0)
        static bool adminReady;                // yönetici araçları kuruldu mu
        static Button^ annNav;                 // menüdeki "Duyurular" düğmesi (sekme 5)
        static TabPage^ annPage;               // Duyurular sayfası
        static AnnounceBoard^ annBoard;        // sayfadaki bütün duyurular
        static Panel^ annComposer;             // yöneticinin yeni duyuru kutusu
        static TextBox^ annBox;
        static Label^ annCount;
        static Panel^ adminToolsCard;          // Yönetim paneli: yönetici araçları kartı
        static int searchLeft0;                // arama kutusunun ilk konumu (menü sığmazsa daraltılır)
        static int searchRight0;
    };

    // =================================================================
    //  Küçük yardımcılar
    // =================================================================
    static void InitState()
    {
        AppState::notifications = gcnew List<String^>();
        AppState::suggestTargets = gcnew List<String^>();
        AppState::names = gcnew Dictionary<String^, String^>();
        AppState::searchTexts = gcnew List<String^>();
        AppState::searchTargets = gcnew List<String^>();
        AppState::resDay = gcnew Dictionary<int, DateTime>();
        AppState::resPurpose = gcnew Dictionary<int, String^>();
        AppState::listing = gcnew Dictionary<int, cli::array<String^>^>();
        AppState::cardOf = gcnew Dictionary<Control^, int>();
        AppState::measured = gcnew Dictionary<String^, String^>();
        AppState::baseFonts = gcnew Dictionary<Control^, System::Drawing::Font^>();
        AppState::baseColors = gcnew Dictionary<Control^, Color>();
        AppState::remindedStart = gcnew Dictionary<int, bool>();
        AppState::remindedEnd = gcnew Dictionary<int, bool>();
        AppState::cycleItems = gcnew List<int>();
        AppState::rng = gcnew Random();
        AppState::placeIds = gcnew List<String^>();
        AppState::spotGroups = gcnew Dictionary<String^, List<String^>^>();
        AppState::pinnedSpot = nullptr;
        AppState::accent = UiTheme::Argb(13, 118, 108);
        AppState::themeRoles = nullptr;
        AppState::upcomingIds = gcnew List<int>();
        AppState::upcomingTotal = 0;
        AppState::upHits = gcnew List<RectangleF>();
        AppState::upActs = gcnew List<String^>();
        AppState::upHover = -1;
        AppState::hoverResRow = -1;
        AppState::cardStripes = gcnew Dictionary<Control^, int>();
        AppState::ortamControls = gcnew List<Control^>();
        AppState::chainPhase = 0.0f;
        AppState::lockerStationId = nullptr;
        AppState::demoMode = true;
        AppState::activeResId = -1;
        AppState::selectedResId = -1;
        AppState::qrId = -1;
        AppState::myItemId = -1;
        AppState::cycleId = -1;
        AppState::receiveItemId = -1;
        AppState::ghostResId = -1;
        AppState::userName = L"Eyl\u00fcl U\u00e7ar";
        AppState::userEmail = L"";
        AppState::userDept = L"";
    }

    static bool Is(Object^ tag, String^ text)
    {
        return String::Equals(dynamic_cast<String^>(tag), text);
    }

    // Arama anahtarı: Türkçe harfler sadeleşir, küçük harf, tek boşluk
    static String^ Key(String^ s)
    {
        if (s == nullptr) return L"";
        String^ k = AccountRules::FoldTurkish(s)->ToLowerInvariant();
        k = k->Replace(L"\u00b7", L" ")->Replace(L"\u2013", L" ")->Replace(L"/", L" ");
        while (k->Contains(L"  ")) k = k->Replace(L"  ", L" ");
        return k->Trim();
    }

    static std::string ToStd(String^ s)
    {
        std::string out;
        if (s == nullptr) return out;
        String^ f = AccountRules::FoldTurkish(s);
        for (int i = 0; i < f->Length; i++)
        {
            wchar_t c = f[i];
            out.push_back(c < 128 ? (char)c : '?');
        }
        return out;
    }

    static String^ ToNet(const std::string& s)
    {
        return gcnew String(s.c_str());
    }

    static String^ SelfId() { return ToNet(*g_userId); }

    // ---- Tema renkleri ----
    static cli::array<String^>^ ThemeNames()
    {
        return gcnew cli::array<String^> { L"Turkuaz", L"Mor", L"Mavi", L"Lacivert", L"Ye\u015fil", L"Turuncu", L"Mercan", L"Pembe" };
    }

    static cli::array<int>^ ThemeHex()
    {
        return gcnew cli::array<int> { 0x0D766C, 0x6C5CC4, 0x2563EB, 0x1E3A8A, 0x16884A, 0xD96A12, 0xE2553E, 0xD63384 };
    }

    static Color FromHex(int v)
    {
        return Color::FromArgb(255, (v >> 16) & 255, (v >> 8) & 255, v & 255);
    }

    static Color AccentText(Color a) { return UiFx::Mix(a, UiTheme::Argb(24, 39, 71), 0.22f); }
    static Color AccentTint(Color a, float t) { return UiFx::Mix(a, Color::White, t); }

    static Bitmap^ ColorSwatch(Color c)
    {
        Bitmap^ b = gcnew Bitmap(16, 16);
        Graphics^ g = Graphics::FromImage(b);
        g->SmoothingMode = SmoothingMode::AntiAlias;
        SolidBrush^ br = gcnew SolidBrush(c);
        g->FillEllipse(br, 1, 1, 14, 14);
        delete br;
        delete g;
        return b;
    }

    // Rezervasyon türlerinin rengi ve harfi: 0 derslik, 1 kütüphane, 2 grup, 3 spor, 4 otopark, 5 yemek
    static Color TypeColorOf(int typeIdx)
    {
        switch (typeIdx)
        {
        case 0: return UiTheme::Argb(13, 118, 108);
        case 2: return UiTheme::Argb(79, 70, 229);
        case 3: return UiTheme::Argb(232, 93, 60);
        case 4: return UiTheme::Argb(31, 150, 100);
        case 5: return UiTheme::Argb(214, 140, 20);
        default: return UiTheme::Argb(108, 92, 196);
        }
    }

    static String^ GlyphOf(int typeIdx)
    {
        cli::array<String^>^ g = gcnew cli::array<String^> { L"D", L"K", L"G", L"S", L"P", L"Y" };
        return g[Math::Max(0, Math::Min(5, typeIdx))];
    }

    // Ana sayfa kartlarının renkleri (şeritlerle aynı aile)
    static cli::array<Color>^ HomeCardColors()
    {
        return gcnew cli::array<Color> { UiTheme::Argb(13, 118, 108), UiTheme::Argb(124, 107, 232), UiTheme::Argb(245, 176, 40),
            UiTheme::Argb(255, 134, 94), UiTheme::Argb(77, 175, 133), UiTheme::Argb(108, 92, 196) };
    }

    static int NowMinutes()
    {
        DateTime n = DateTime::Now;
        return n.Hour * 60 + n.Minute;
    }

    static String^ Clock(int minutes)
    {
        if (minutes < 0) minutes = 0;
        return String::Format(L"{0:00}:{1:00}", (minutes / 60) % 24, minutes % 60);
    }

    static String^ Spaced(String^ pin)
    {
        if (String::IsNullOrEmpty(pin)) return L"\u2013 \u2013 \u2013 \u2013";
        System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();
        for (int i = 0; i < pin->Length; i++)
        {
            if (i > 0) sb->Append(L' ');
            sb->Append(pin[i]);
        }
        return sb->ToString();
    }

    static String^ Countdown(double seconds)
    {
        if (seconds < 0) seconds = 0;
        int s = (int)seconds;
        if (s >= 3600) return String::Format(L"{0} sa {1:00} dk", s / 3600, (s % 3600) / 60);
        return String::Format(L"{0:00}:{1:00}", s / 60, s % 60);
    }

    static Color Level(double pct)
    {
        if (pct < 60.0) return UiTheme::Argb(13, 118, 108);
        if (pct < 85.0) return UiTheme::Argb(230, 160, 40);
        return UiTheme::Argb(240, 110, 70);
    }

    static Color LevelText(double pct)
    {
        if (pct < 60.0) return UiTheme::Argb(13, 118, 108);
        if (pct < 85.0) return UiTheme::Argb(150, 98, 0);
        return UiTheme::Argb(201, 79, 42);
    }

    static String^ Lu(int n)
    {
        // 2'li, 3'lü, 4'lü, 5'li, 6'lı
        if (n == 3 || n == 4) return String::Format(L"{0}'l\u00fc", n);
        if (n == 6) return L"6'l\u0131";
        return String::Format(L"{0}'li", n);
    }

    static String^ NiceName(String^ id)
    {
        String^ n = nullptr;
        if (id != nullptr && AppState::names->TryGetValue(id, n)) return n;
        return id;
    }

    static DateTime ResDay(int id)
    {
        DateTime d;
        if (AppState::resDay->TryGetValue(id, d)) return d;
        return DateTime::Today;
    }

    static String^ DayText(DateTime d)
    {
        int diff = d.Date.Subtract(DateTime::Today).Days;
        if (diff == 0) return L"Bug\u00fcn";
        if (diff == 1) return L"Yar\u0131n";
        if (diff == -1) return L"D\u00fcn";
        return d.ToString(L"d MMM ddd", AccountRules::Turkish());
    }

    // Gün farkı * 1440 + dakika: farklı günleri tek sayıyla sıralamak için
    static long long ResKey(int id, int minutes)
    {
        return (long long)ResDay(id).Date.Subtract(DateTime::Today).Days * 1440 + minutes;
    }

    static bool IsOpen(SmartCampus::ReservationStatus s)
    {
        return s == SmartCampus::ReservationStatus::PENDING_CHECKIN ||
            s == SmartCampus::ReservationStatus::ACTIVE ||
            s == SmartCampus::ReservationStatus::GHOST_REPORTED;
    }

    static String^ StatusText(SmartCampus::ReservationStatus s)
    {
        switch (s)
        {
        case SmartCampus::ReservationStatus::PENDING_CHECKIN: return L"Check-in bekliyor";
        case SmartCampus::ReservationStatus::ACTIVE: return L"Aktif \u2713";
        case SmartCampus::ReservationStatus::GHOST_REPORTED: return L"\u0130hbar edildi";
        case SmartCampus::ReservationStatus::COMPLETED: return L"Tamamland\u0131";
        default: return L"Gelinmedi (\u221215 puan)";
        }
    }

    static String^ PinFor(int id)
    {
        return Convert::ToString(1000 + (id * 7919) % 9000);
    }

    static SmartCampus::FacilityNode* FindSpot(const std::string& id)
    {
        for (size_t i = 0; i < g_spots->size(); i++)
            if ((*g_spots)[i].facilityId == id) return &(*g_spots)[i];
        return nullptr;
    }

    static bool GuestAllowedType(SmartCampus::FacilityType t)
    {
        return t == SmartCampus::FacilityType::LIBRARY_DESK ||
            t == SmartCampus::FacilityType::SPORTS_FIELD ||
            t == SmartCampus::FacilityType::CAFETERIA;
    }

    // Rezervasyon türü kutusu: 0 Derslik, 1 Kütüphane masası, 2 Grup odası, 3 Spor, 4 Otopark, 5 Yemekhane
    static bool MatchesType(const SmartCampus::FacilityNode& f, int typeIdx)
    {
        switch (typeIdx)
        {
        case 0: return f.type == SmartCampus::FacilityType::BLOCK_CLASSROOM;
        case 1: return f.type == SmartCampus::FacilityType::LIBRARY_DESK && f.capacity == 1;
        case 2: return f.type == SmartCampus::FacilityType::LIBRARY_DESK && f.capacity > 1;
        case 3: return f.type == SmartCampus::FacilityType::SPORTS_FIELD;
        case 4: return f.type == SmartCampus::FacilityType::PARKING_LOT;
        default: return f.type == SmartCampus::FacilityType::CAFETERIA;
        }
    }

    static int TypeIndexOf(const SmartCampus::FacilityNode& f)
    {
        for (int i = 0; i < 6; i++) if (MatchesType(f, i)) return i;
        return 0;
    }

    static String^ Features(const SmartCampus::FacilityNode& f)
    {
        String^ s;
        if (f.noiseLevelDb <= 30) s = L"Sessiz";
        else if (f.noiseLevelDb <= 45) s = L"F\u0131s\u0131lt\u0131";
        else s = L"Grup";
        if (f.hasPowerOutlet) s = s + L" \u00b7 Priz";
        if (f.hasTypeCPort) s = s + L" \u00b7 Type-C";
        if (f.isWindowSide) s = s + L" \u00b7 Pencere";
        if (f.capacity > 1) s = s + String::Format(L" \u00b7 {0} ki\u015filik", f.capacity);
        return s;
    }

    static String^ Cap(String^ s)
    {
        if (String::IsNullOrEmpty(s)) return L"";
        s = s->Trim();
        if (s->Length == 0) return s;
        return Convert::ToString(Char::ToUpper(s[0], AccountRules::Turkish())) + s->Substring(1);
    }

    static cli::array<String^>^ ListingOf(int id)
    {
        cli::array<String^>^ v = nullptr;
        if (AppState::listing->TryGetValue(id, v)) return v;
        return gcnew cli::array<String^> { L"?", L"?", L"?" };
    }

    static void Cue(TextBox^ t, String^ text)
    {
        try { KampusNative::SendMessage(t->Handle, 0x1501, System::IntPtr(1), text); }
        catch (Exception^) {}
    }

    static ToolStripMenuItem^ AddMenu(System::Windows::Forms::ContextMenuStrip^ m, String^ text, String^ tag, EventHandler^ h, bool checkable)
    {
        ToolStripMenuItem^ it = gcnew ToolStripMenuItem(text);
        it->Tag = tag;
        it->CheckOnClick = checkable;
        it->Click += h;
        m->Items->Add(it);
        return it;
    }

    static int CountOpen(const std::string& user)
    {
        int n = 0;
        std::vector<SmartCampus::Reservation> all = g_resTree->getInOrderList();
        int now = NowMinutes();
        for (size_t i = 0; i < all.size(); i++)
        {
            const SmartCampus::Reservation& r = all[i];
            if (r.userId != user || !IsOpen(r.status)) continue;
            if (ResKey(r.reservationId, r.endTimeMinutes) < now) continue;
            n++;
        }
        return n;
    }

    // -----------------------------------------------------------------
    //  Örnek veri ekleyiciler
    // -----------------------------------------------------------------
    static void AddSpot(const char* id, String^ display, SmartCampus::FacilityType type, int cap, int occ,
        int noise, bool outlet, bool typeC, bool window, const char* tag)
    {
        SmartCampus::FacilityNode n(id, ToStd(display), "", type, cap, noise, outlet, typeC, window);
        n.currentOccupancy = occ;
        n.studyTag = tag;
        g_spots->push_back(n);
        Dictionary<String^, String^>^ names = AppState::names;
        names[gcnew String(id)] = display;
    }

    static SmartCampus::FacilityType PointType(CampusPoint^ p)
    {
        typedef SmartCampus::FacilityType FT;
        if (p->Kind == PointKind::Locker) return FT::SMART_LOCKER;
        switch (p->Category)
        {
        case BuildingKind::Library: return FT::LIBRARY_DESK;
        case BuildingKind::Cafeteria: return FT::CAFETERIA;
        case BuildingKind::Sports: return FT::SPORTS_FIELD;
        case BuildingKind::Parking: return FT::PARKING_LOT;
        case BuildingKind::LockerHall: return FT::SMART_LOCKER;
        default: return FT::BLOCK_CLASSROOM;
        }
    }

    // Kampüs grafı = okulun haritası. Düğümler binaların kapıları, kavşaklar,
    // girişler ve dolaplar; mesafeler haritadaki koordinatlardan (ölçekle metreye).
    static void BuildCampusGraph(MapCanvas^ canvas, CampusConfig^ cfg)
    {
        double k = cfg->MetersPerUnit;
        for each (CampusPoint^ p in cfg->Points)
        {
            std::string id = ToStd(p->Id);
            SmartCampus::FacilityNode n(id, ToStd(p->Name), id, PointType(p), 100, 50, false, false, false, p->X * k, p->Y * k);
            g_campus->addFacility(n);
        }
        for each (CampusRoad^ r in cfg->Roads)
        {
            CampusPoint^ a = cfg->Find(r->A);
            CampusPoint^ b = cfg->Find(r->B);
            if (a == nullptr || b == nullptr) continue;
            double meters = cfg->Distance(a, b) * k;
            double speed = 1.35;              // m/sn yürüme
            if (r->Stairs) speed = 1.0;       // merdivende daha yavaş
            g_campus->addPath(ToStd(a->Id), ToStd(b->Id), meters, (int)Math::Round(meters / speed), !r->Stairs);
        }
        canvas->SetConfig(cfg);
    }

    static void AddSearch(String^ text, String^ target)
    {
        int idx = AppState::searchTexts->Count;
        AppState::searchTexts->Add(text);
        AppState::searchTargets->Add(target);
        // Her kelimenin başından ekle: "grup" yazınca "KUT-G04 · Grup odası" da bulunsun
        cli::array<String^>^ words = Key(text)->Split(gcnew cli::array<wchar_t> { L' ' });
        for (int w = 0; w < words->Length; w++)
        {
            String^ tail = String::Join(L" ", words, w, words->Length - w);
            if (tail->Length > 0) g_trie->insert(ToStd(tail), std::to_string(idx));
        }
    }

    static void AddListing(int id, const std::string& owner, String^ ownerShown, String^ gives, String^ wants)
    {
        SmartCampus::BarterItem item(id, owner, ToStd(ownerShown), ToStd(Key(gives)), ToStd(Key(wants)));
        g_barter->addOrUpdateListing(item);
        Dictionary<int, cli::array<String^>^>^ l = AppState::listing;
        l[id] = gcnew cli::array<String^> { ownerShown, gives, wants };
    }

    static int AddReservation(const std::string& user, const std::string& fac, DateTime day, int start, int end,
        SmartCampus::ReservationStatus st, String^ purpose, bool watch)
    {
        if (start < 0) start = 0;
        if (end > 23 * 60 + 59) end = 23 * 60 + 59;
        int id = g_nextResId++;
        SmartCampus::Reservation r(id, user, fac, start, end, 1);
        r.status = st;
        if (st == SmartCampus::ReservationStatus::ACTIVE) r.checkedInUsers.push_back(user);
        g_resTree->insert(id, r);
        Dictionary<int, DateTime>^ days = AppState::resDay;
        days[id] = day.Date;
        Dictionary<int, String^>^ purposes = AppState::resPurpose;
        purposes[id] = purpose;
        // Bugünkü bekleyen rezervasyonlar GhostBuster'ın 15 dk sayacına girer (Min-Heap)
        if (watch && st == SmartCampus::ReservationStatus::PENDING_CHECKIN && day.Date.Equals(DateTime::Today))
            g_ghost->watchNewReservation(r, AccountRules::GetSettingInt(L"checkinLimit", 15));
        return id;
    }

    // =================================================================
    //  KALICI KAYIT (FileManager ile JSON / CSV)
    //  Örnek kişiler her açılışta yeniden kurulur. Gerçek kullanıcıların
    //  rezervasyonları, takas ilanları ve güven puanları saklanır.
    // =================================================================
    static bool IsSeedUser(const std::string& id)
    {
        if (!AppState::demoMode) return false;
        return id == "2026002" || id == "2026003" || id == "2026004" || id == "2026005";
    }

    static void PutSeedUsers(SmartCampus::HashTable<std::string, SmartCampus::User>& users)
    {
        users["2026002"] = SmartCampus::User("2026002", "Ahmet Yilmaz", "Elektrik-Elektronik", 95);
        users["2026003"] = SmartCampus::User("2026003", "Zeynep Kaya", "Endustri", 90);
        users["2026004"] = SmartCampus::User("2026004", "Mert Demir", "Mimarlik", 85);
        users["2026005"] = SmartCampus::User("2026005", "Selin Aydin", "Bilgisayar", 100);
    }

    // Dosyada Türkçe harfler sadeleşmiş durur ("Ders calisma"); ekranda doğru yazılsın
    static String^ PurposeDisplay(const std::string& saved)
    {
        cli::array<String^>^ known = gcnew cli::array<String^> { L"Ders \u00e7al\u0131\u015fma", L"Proje / grup \u00e7al\u0131\u015fmas\u0131", L"Toplant\u0131", L"Spor",
            L"Ders / toplant\u0131", L"Otopark", L"Yemek", L"Bekleme listesinden" };
        String^ k = Key(ToNet(saved));
        for (int i = 0; i < known->Length; i++)
            if (String::Equals(Key(known[i]), k)) return known[i];
        if (saved.empty()) return known[0];
        return Cap(ToNet(saved));
    }

    static String^ ItemDisplay(const std::string& saved)
    {
        cli::array<String^>^ known = gcnew cli::array<String^> {
            L"Suluk", L"Kulakl\u0131k", L"Kitap", L"Hesap makinesi", L"Powerbank", L"Ders notu",
            L"\u00c7anta", L"\u015eemsiye", L"Termos", L"\u015earj aleti", L"Mouse", L"Klavye", L"\u00c7izim seti", L"Laptop stand\u0131" };
        String^ k = Key(ToNet(saved));
        for (int i = 0; i < known->Length; i++)
            if (String::Equals(Key(known[i]), k)) return known[i];
        return Cap(ToNet(saved));
    }

    static void LoadSavedUsers()
    {
        try { SmartCampus::FileManager::loadUsersCSV(g_saveUsers, *g_users); }
        catch (Exception^) {}
        catch (...) {}
    }

    // Önceki oturumdan kalan rezervasyonlar ve takas ilanları
    static void LoadSavedActivity()
    {
        try
        {
            SmartCampus::AVLTree<int, SmartCampus::Reservation> saved;
            SmartCampus::FileManager::loadReservationsJSON(g_saveReservations, saved);
            std::vector<SmartCampus::Reservation> list = saved.getInOrderList();
            int now = NowMinutes();
            int limit = AccountRules::GetSettingInt(L"checkinLimit", 15);
            typedef SmartCampus::ReservationStatus RS;
            for (size_t i = 0; i < list.size(); i++)
            {
                SmartCampus::Reservation r = list[i];
                if (r.userId.empty() || r.facilityId.empty() || IsSeedUser(r.userId)) continue;
                DateTime day = DateTime::Today;
                DateTime parsed;
                if (!r.date.empty() && DateTime::TryParseExact(ToNet(r.date), L"yyyy-MM-dd",
                    System::Globalization::CultureInfo::InvariantCulture, System::Globalization::DateTimeStyles::None, parsed))
                    day = parsed.Date;
                if (DateTime::Compare(day, DateTime::Today.AddDays(-30)) < 0) continue;   // 30 günden eski kayıtlar atılır

                bool past = DateTime::Compare(day, DateTime::Today) < 0;
                bool isToday = day.Equals(DateTime::Today);
                RS st = r.status;
                // Program kapalıyken süresi dolanlar
                if (st == RS::PENDING_CHECKIN || st == RS::GHOST_REPORTED)
                {
                    if (past || (isToday && r.startTimeMinutes + limit < now)) st = RS::CANCELLED_NOSHOW;
                    else st = RS::PENDING_CHECKIN;
                }
                else if (st == RS::ACTIVE && (past || (isToday && r.endTimeMinutes <= now)))
                    st = RS::COMPLETED;
                AddReservation(r.userId, r.facilityId, day, r.startTimeMinutes, r.endTimeMinutes, st, PurposeDisplay(r.purpose), true);
            }

            SmartCampus::BarterGraph savedItems;
            SmartCampus::FileManager::loadBarterItemsJSON(g_saveBarter, savedItems);
            std::vector<SmartCampus::BarterItem> items = savedItems.getAllListings();
            SmartCampus::SortSearchEngine::mergeSort(items, ItemIdLess());   // kendi MergeSort'umuz
            for (size_t i = 0; i < items.size(); i++)
            {
                const SmartCampus::BarterItem& b = items[i];
                if (b.itemId < 100 || IsSeedUser(b.ownerUserId) || b.state == SmartCampus::EscrowState::SWAP_COMPLETED) continue;
                AddListing(b.itemId, b.ownerUserId, ToNet(b.ownerName), ItemDisplay(b.offeredItem), ItemDisplay(b.requestedItem));
                if (b.itemId >= g_nextItemId) g_nextItemId = b.itemId + 1;
            }
        }
        catch (Exception^) {}
        catch (...) {}
        g_loaded = true;
    }

    static void SaveAllData()
    {
        if (!g_loaded || g_resTree == nullptr) return;
        try
        {
            System::IO::Directory::CreateDirectory(L"data");
            if (!AppState::demoMode) System::IO::Directory::CreateDirectory(CampusConfig::Folder());

            SmartCampus::HashTable<std::string, SmartCampus::User> users = *g_users;
            if (AppState::demoMode) PutSeedUsers(users);   // örnek kişilerin puanı her açılışta sıfırdan başlar
            SmartCampus::FileManager::saveUsersCSV(g_saveUsers, users);

            SmartCampus::AVLTree<int, SmartCampus::Reservation> keep;
            std::vector<SmartCampus::Reservation> all = g_resTree->getInOrderList();
            for (size_t i = 0; i < all.size(); i++)
            {
                SmartCampus::Reservation r = all[i];
                if (IsSeedUser(r.userId)) continue;
                r.date = ToStd(ResDay(r.reservationId).ToString(L"yyyy-MM-dd", System::Globalization::CultureInfo::InvariantCulture));
                String^ p = nullptr;
                if (AppState::resPurpose->TryGetValue(r.reservationId, p)) r.purpose = ToStd(p);
                keep.insert(r.reservationId, r);
            }
            SmartCampus::FileManager::saveReservationsJSON(g_saveReservations, keep);

            SmartCampus::BarterGraph listings;
            std::vector<SmartCampus::BarterItem> items = g_barter->getAllListings();
            for (size_t i = 0; i < items.size(); i++)
            {
                SmartCampus::BarterItem b = items[i];
                if (b.itemId < 100 || IsSeedUser(b.ownerUserId) || b.state == SmartCampus::EscrowState::SWAP_COMPLETED) continue;
                // Yarım kalan takas güvenlik için sıfırlanır; açılışta zincir yeniden aranır
                b.state = SmartCampus::EscrowState::WAITING_FOR_CYCLE;
                b.assignedLockerId = "ATANMADI";
                b.dropOffPin = "";
                b.pickUpPin = "";
                listings.addListing(b);
            }
            SmartCampus::FileManager::saveBarterItemsJSON(g_saveBarter, listings);
        }
        catch (Exception^) {}
        catch (...) {}
    }

    // Okulun kurulumundaki alan grupları -> tek tek rezerve edilebilir yerler.
    // "Kütüphane · Sessiz masa · 300 adet" -> ZBK-S001 ... ZBK-S300  (kat yazılırsa ZBK-2-S001)
    // Aynı bina / kat / türde ikinci satır numarayı kaldığı yerden sürdürür (S301 ...).
    // Etiket "#" ile başlıyorsa ders etiketidir (#VeriYapilari); değilse alanın adıdır ("Halı saha").
    static void AddConfigSpots(CampusConfig^ cfg)
    {
        typedef SmartCampus::FacilityType FT;
        Dictionary<String^, int>^ lastNo = gcnew Dictionary<String^, int>();
        g_hallSpots = 0;
        for each (CampusSpace^ s in cfg->Spaces)
        {
            CampusPoint^ b = cfg->Find(s->Building);
            if (b == nullptr || s->Count <= 0) continue;
            String^ code = cfg->CodeOf(b);
            String^ floor = CampusConfig::FloorText(s->Floor);
            String^ kindName = CampusConfig::SpaceName(s->Kind);
            FT type = FT::LIBRARY_DESK;
            int cap = 1;
            int noise = 40;
            switch (s->Kind)
            {
            case SpaceKind::Classroom: type = FT::BLOCK_CLASSROOM; cap = Math::Max(1, s->Seats); noise = 40; break;
            case SpaceKind::Hall: type = FT::BLOCK_CLASSROOM; cap = Math::Max(1, s->Seats); noise = 40; break;
            case SpaceKind::QuietDesk: type = FT::LIBRARY_DESK; cap = 1; noise = 25; break;
            case SpaceKind::ComputerDesk: type = FT::LIBRARY_DESK; cap = 1; noise = 35; break;
            case SpaceKind::GroupRoom: type = FT::LIBRARY_DESK; cap = Math::Max(2, s->Seats); noise = 48; break;
            case SpaceKind::SportsField: type = FT::SPORTS_FIELD; cap = Math::Max(1, s->Seats); noise = 70; break;
            case SpaceKind::ParkingSpot: type = FT::PARKING_LOT; cap = 1; noise = 60; break;
            default: type = FT::CAFETERIA; cap = Math::Max(1, s->Seats); noise = 65; break;
            }
            if (s->Quiet && noise > 28) noise = 28;

            String^ tagText = L"";
            if (s->Tag != nullptr) tagText = s->Tag->Trim();
            std::string studyTag = "";
            String^ label = kindName;                       // "Sessiz masa"
            if (tagText->StartsWith(L"#")) studyTag = ToStd(tagText);
            else if (tagText->Length > 0) label = kindName + L" \u00b7 " + tagText;   // "Spor sahası · Halı saha"

            String^ prefix = CampusConfig::SpaceId(code, s, 0);   // "ZBK-S000": numarasız kök
            int startNo = 0;
            lastNo->TryGetValue(prefix, startNo);
            List<String^>^ group = gcnew List<String^>();
            int count = Math::Min(s->Count, 3000);
            for (int n = 1; n <= count; n++)
            {
                String^ id = CampusConfig::SpaceId(code, s, startNo + n);
                String^ display = id + L" \u00b7 " + label;
                if (floor->Length > 0) display = display + L" \u00b7 " + floor;
                std::string sid = ToStd(id);
                AddSpot(sid.c_str(), display, type, cap, 0, noise, s->Outlet, s->Kind == SpaceKind::ComputerDesk, s->Window, studyTag.c_str());
                group->Add(id);
            }
            lastNo[prefix] = startNo + count;
            if (s->Kind == SpaceKind::Hall) g_hallSpots += count;

            // Arama: her alan grubu için tek kayıt ("Ziraat Bankası Kütüphanesi · Konferans salonu · Hasan Polatkan")
            if (group->Count > 0)
            {
                String^ text = b->Name + L" \u00b7 " + label;
                if (floor->Length > 0) text = text + L" \u00b7 " + floor;
                AppState::spotGroups[group[0]] = group;
                AddSearch(text, L"fac:" + group[0]);
            }
        }
    }

    // Ana sayfa kartlarının alt yazısı: okulda ne kadar alan tanımlı
    static cli::array<String^>^ CardSubtitles()
    {
        int rooms = 0, desks = 0, groups = 0, seats = 0, fields = 0, parking = 0;
        typedef SmartCampus::FacilityType FT;
        for (size_t i = 0; i < g_spots->size(); i++)
        {
            const SmartCampus::FacilityNode& f = (*g_spots)[i];
            if (f.type == FT::BLOCK_CLASSROOM) rooms++;
            else if (f.type == FT::LIBRARY_DESK && f.capacity == 1) desks++;
            else if (f.type == FT::LIBRARY_DESK) groups++;
            else if (f.type == FT::CAFETERIA) seats += f.capacity;
            else if (f.type == FT::SPORTS_FIELD) fields++;
            else if (f.type == FT::PARKING_LOT) parking++;
        }
        g_hasCat[0] = rooms > 0;
        g_hasCat[1] = desks + groups > 0;
        g_hasCat[2] = seats > 0;
        g_hasCat[3] = fields > 0;
        g_hasCat[4] = parking > 0;
        g_hasCat[5] = true;
        cli::array<String^>^ t = gcnew cli::array<String^>(6);
        t[0] = String::Format(L"{0} derslik", rooms);
        if (g_hallSpots > 0) t[0] = String::Format(L"{0} derslik \u00b7 {1} salon", rooms - g_hallSpots, g_hallSpots);
        t[1] = String::Format(L"{0} masa \u00b7 {1} grup odas\u0131", desks, groups);
        t[2] = String::Format(L"{0} ki\u015filik", seats);
        t[3] = String::Format(L"{0} saha", fields);
        t[4] = String::Format(L"{0} park yeri", parking);
        t[5] = L"E\u015fya takas\u0131";
        for (int i = 0; i < 5; i++) if (!g_hasCat[i]) t[i] = L"Bu okulda tan\u0131ml\u0131 de\u011fil";
        return t;
    }

    // Pencere kapanınca kaydet (MainScreen.h'ye dokunmadan bağlanır)
    ref class SaveHooks abstract sealed
    {
    public:
        static void OnClosed(Object^ sender, FormClosedEventArgs^ e) { SaveAllData(); }
    };

    // Sınav haftası: bekleme listeleri öğrenci > misafir, sonra güven puanına göre dizilir (Max-Heap)
    static int ApplyExamPriority()
    {
        if (!AccountRules::GetSettingBool(L"examWeek", false)) return 0;
        int n = 0;
        for (auto it = g_waitlists->begin(); it != g_waitlists->end(); ++it)
        {
            if (it->second.size() < 2) continue;
            SmartCampus::PriorityWaitlist::reorder(it->second);
            n++;
        }
        return n;
    }

    static String^ TrustRulesText()
    {
        int p = 15;
        if (g_ghost != nullptr) p = g_ghost->getPenaltyPoints();
        if (g_users != nullptr && g_userId != nullptr)
        {
            SmartCampus::HashTable<std::string, SmartCampus::User>::const_iterator it = g_users->find(*g_userId);
            if (it != g_users->end() && !it->second.canMakePriorityReservation())
                return L"Hafta i\u00e7i 12\u201317\r\nsana kapal\u0131.\r\nHer check-in +5;\r\n40'ta yeniden a\u00e7\u0131l\u0131r.";
        }
        return String::Format(L"Check-in: +5\r\nGelmeme: \u2212{0}\r\n40 alt\u0131: hafta i\u00e7i\r\n12\u201317 kapal\u0131.", p);
    }

    // =================================================================
    //  KURULUM
    // =================================================================
    // Üst menüye tasarımdaki düğmenin aynısı gibi yeni düğme
    static Button^ MakeNavButton(Button^ like, String^ text)
    {
        Button^ nb = gcnew Button();
        nb->Text = text;
        nb->Font = like->Font;
        nb->FlatStyle = FlatStyle::Flat;
        nb->FlatAppearance->BorderSize = 0;
        nb->UseVisualStyleBackColor = false;
        nb->BackColor = Color::White;
        nb->ForeColor = UiTheme::Argb(90, 98, 130);
        int w = TextRenderer::MeasureText(text, like->Font).Width + (int)(like->Height * 0.7f);
        nb->Size = System::Drawing::Size(Math::Max(w, like->Height * 2), like->Height);
        nb->Location = Point(like->Right + 4, like->Top);
        nb->Anchor = like->Anchor;
        nb->Tag = like->Tag;
        nb->Cursor = Cursors::Hand;
        like->Parent->Controls->Add(nb);
        nb->BringToFront();
        return nb;
    }

    void MainScreen::ApplyStyle()
    {
        this->SuspendLayout();
        InitState();
        // Pencere simgesi: exe'nin simgesi (app.rc · app.ico)
        try { this->Icon = System::Drawing::Icon::ExtractAssociatedIcon(Application::ExecutablePath); }
        catch (Exception^) {}

        // Canlı renkler olduğu gibi kalır (UiTheme.h); MapTree sadece uyumluluk için
        UiSkin::MapTree(this);

        // Sekme başlıkları: tasarım ekranında görünür, program çalışırken gizli
        tabMain->Appearance = TabAppearance::FlatButtons;
        tabMain->ItemSize = System::Drawing::Size(0, 1);
        tabMain->SizeMode = TabSizeMode::Fixed;

        navButtons = gcnew System::Collections::Generic::List<Button^>();
        navButtons->Add(btnNavHome);
        navButtons->Add(btnNavMap);
        navButtons->Add(btnNavBarter);
        navButtons->Add(btnNavReservations);
        AppState::uiScale = cardNewRes->Width / 650.0f;   // tasarım 650 px genişliğe göre

        // Menü: sekme 4 "Yönetim" (yalnızca kurum yöneticisinde görünür), sekme 5 "Duyurular" (herkes)
        {
            Button^ adminBtn = MakeNavButton(btnNavReservations, L"Y\u00f6netim");
            Button^ annBtn = MakeNavButton(btnNavReservations, L"Duyurular");
            annBtn->Left = btnNavReservations->Right + (int)(4 * AppState::uiScale);
            adminBtn->Left = annBtn->Right + (int)(4 * AppState::uiScale);
            adminBtn->Visible = false;
            navButtons->Add(adminBtn);   // indeks 4 = Yönetim paneli sekmesi
            navButtons->Add(annBtn);     // indeks 5 = Duyurular sekmesi
            AppState::adminNav = adminBtn;
            AppState::annNav = annBtn;
            BuildAnnouncementsPage();
        }

        AppState::cards = gcnew cli::array<Panel^> { cardClassrooms, cardLibrary, cardCafeteria, cardSports, cardParking, cardLockers };
        AppState::rings = gcnew cli::array<Panel^> { ringClassrooms, ringLibrary, ringCafeteria, ringSports, ringParking, ringLockers };
        AppState::values = gcnew cli::array<Label^> { lblClassroomsValue, lblLibraryValue, lblCafeteriaValue, lblSportsValue, lblParkingValue, lblLockersValue };

        // Yuvarlak köşeler, çift tampon, düz buton renkleri
        UiFx::SetDoubleBuffered(this);
        StyleTree(this);

        // Tasarımcıdaki düz harita panelinin yerine gerçek harita çizimi
        MapCanvas^ canvas = gcnew MapCanvas();
        canvas->Location = panelCampusMap->Location;
        canvas->Size = panelCampusMap->Size;
        canvas->Anchor = AnchorStyles::Top | AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right;   // pencere büyüyünce harita da büyür
        panelCampusMap->Visible = false;
        panelCampusMap->Parent->Controls->Add(canvas);
        mapCanvas = canvas;

        // Tablolar
        StyleGrid(dgvListings);
        StyleGrid(dgvMyReservations);
        StyleGrid(dgvBigO);
        dgvBigO->RowTemplate->Height = 24;
        dgvBigO->DefaultCellStyle->Font = gcnew System::Drawing::Font(L"Segoe UI", 8.5f);
        dgvBigO->Cursor = Cursors::Default;

        // Rezervasyon listem: her satır renkli bir kart (çizim PaintResRow'da)
        dgvMyReservations->ColumnHeadersVisible = false;
        dgvMyReservations->RowTemplate->Height = 84;
        dgvMyReservations->CellBorderStyle = DataGridViewCellBorderStyle::None;
        dgvMyReservations->BackgroundColor = Color::White;
        dgvMyReservations->RowPrePaint += gcnew DataGridViewRowPrePaintEventHandler(this, &MainScreen::OnResRowPrePaint);
        dgvMyReservations->RowPostPaint += gcnew DataGridViewRowPostPaintEventHandler(this, &MainScreen::PaintResRow);
        dgvMyReservations->Paint += gcnew PaintEventHandler(this, &MainScreen::PaintResEmpty);
        dgvMyReservations->CellMouseEnter += gcnew DataGridViewCellEventHandler(this, &MainScreen::OnResCellEnter);
        dgvMyReservations->MouseLeave += gcnew EventHandler(this, &MainScreen::OnResMouseLeave);

        // Ana sayfa: kartlar kendi renginin açık tonunda, üstte tema renginde karşılama bandı
        cli::array<Color>^ homeCols = HomeCardColors();
        for (int i = 0; i < 6; i++)
        {
            Color tint = UiFx::Mix(homeCols[i], Color::White, 0.9f);
            AppState::cards[i]->BackColor = tint;
            for each (Control^ ch in AppState::cards[i]->Controls)
                if (ch->BackColor.ToArgb() == Color::White.ToArgb()) ch->BackColor = tint;
        }
        lblGreeting->BackColor = Color::Transparent;
        lblGreetingSub->BackColor = Color::Transparent;
        dotLive->BackColor = Color::Transparent;
        tabHome->Paint += gcnew PaintEventHandler(this, &MainScreen::PaintPageBand);
        lblResPageTitle->BackColor = Color::Transparent;
        lblResPageInfo->BackColor = Color::Transparent;
        tabReservations->Paint += gcnew PaintEventHandler(this, &MainScreen::PaintPageBand);

        // Ana sayfa: yaklaşan rezervasyonların (renkli kartlar + hızlı işler)
        UiFx::SetDoubleBuffered(panelUpcoming);
        panelUpcoming->Paint += gcnew PaintEventHandler(this, &MainScreen::PaintUpcoming);
        panelUpcoming->MouseClick += gcnew MouseEventHandler(this, &MainScreen::OnUpcomingClick);
        panelUpcoming->MouseMove += gcnew MouseEventHandler(this, &MainScreen::OnUpcomingMove);

        // Rezervasyonlarım: kartların üstünde renk şeridi (0 = tema rengi)
        AppState::cardStripes[cardNewRes] = 0;
        AppState::cardStripes[cardMyRes] = 0;
        AppState::cardStripes[cardCheckIn] = UiTheme::Argb(13, 118, 108).ToArgb();
        AppState::cardStripes[cardTrust] = UiTheme::Argb(77, 175, 133).ToArgb();
        AppState::cardStripes[cardWaitlist] = UiTheme::Argb(230, 160, 40).ToArgb();
        AppState::cardStripes[cardGhost] = UiTheme::Argb(255, 134, 94).ToArgb();
        for each (KeyValuePair<Control^, int> kv in AppState::cardStripes)
            kv.Key->Paint += gcnew PaintEventHandler(this, &MainScreen::PaintCardTop);

        // Seçim çipleri: seçili olan tema renginde (RecolorChips)
        chkResOutlet->Appearance = System::Windows::Forms::Appearance::Button;
        chkResWindow->Appearance = System::Windows::Forms::Appearance::Button;
        cli::array<CheckBox^>^ boxes = gcnew cli::array<CheckBox^> { chkResOutlet, chkResWindow };
        for each (CheckBox^ cb in boxes)
        {
            cb->AutoSize = false;
            cb->FlatStyle = FlatStyle::Flat;
            cb->TextAlign = ContentAlignment::MiddleCenter;
            cb->Font = rdoQuiet->Font;
            cb->Top = rdoQuiet->Top;
            cb->Height = rdoQuiet->Height;
            cb->UseVisualStyleBackColor = false;
            UiFx::Round(cb, 12);
        }
        // Ortam satırı: Sessiz · Fısıltı · Grup · Priz, her birinin yanında (i) bilgi.
        // "Pencere" seçeneği kaldırıldı (kartın sağında yarım görünüp tıklanıyordu).
        float k = cardNewRes->Width / 650.0f;   // tasarımdaki 650 px genişliğe göre ölçek
        chkResWindow->Checked = false;
        chkResWindow->Visible = false;
        cli::array<ButtonBase^>^ ortam = gcnew cli::array<ButtonBase^> { rdoQuiet, rdoWhisper, rdoGroup, chkResOutlet };
        cli::array<String^>^ ortamTips = gcnew cli::array<String^> {
            L"Sessiz b\u00f6lge: konu\u015fma yok, telefon sessizde. Tek ba\u015f\u0131na ders \u00e7al\u0131\u015fmak i\u00e7in.",
            L"F\u0131s\u0131lt\u0131 b\u00f6lgesi: al\u00e7ak sesle k\u0131sa konu\u015fmalara izin var. \u0130kili \u00e7al\u0131\u015fma i\u00e7in uygun.",
            L"Grup b\u00f6lgesi: grup odalar\u0131 ve ortak masalar. Normal sesle tart\u0131\u015farak \u00e7al\u0131\u015f\u0131labilir.",
            L"Priz: masas\u0131nda elektrik prizi olan yerler \u00f6ne \u00e7\u0131kar (diz\u00fcst\u00fc bilgisayar \u015farj\u0131 i\u00e7in)." };
        int ox = rdoQuiet->Left;
        for (int i = 0; i < ortam->Length; i++)
        {
            ortam[i]->Left = ox;
            ortam[i]->Width = (int)(100 * k);
            Control^ dot = UiSkin::AddInfo(ortam[i], ortamTips[i], 4);
            AppState::ortamControls->Add(ortam[i]);
            if (dot != nullptr) AppState::ortamControls->Add(dot);
            ox = ortam[i]->Right + 4 + 18 + (int)(12 * k);
        }
        AppState::ortamControls->Add(lblNoise);

        // Açılır alanlar: yazılar sığsın ("12…" yerine "12:00")
        cmbResType->SetBounds((int)(22 * k), cmbResType->Top, (int)(204 * k), cmbResType->Height);
        lblResDate->Left = (int)(236 * k);
        dtpResDate->SetBounds((int)(236 * k), dtpResDate->Top, (int)(178 * k), dtpResDate->Height);
        lblResTime->Left = (int)(424 * k);
        cmbResStart->SetBounds((int)(424 * k), cmbResStart->Top, (int)(96 * k), cmbResStart->Height);
        cmbResDuration->SetBounds((int)(526 * k), cmbResDuration->Top, (int)(102 * k), cmbResDuration->Height);
        cmbResType->SelectedIndexChanged += gcnew EventHandler(this, &MainScreen::OnResTypeChanged);

        // Hayalet masa: düğmede sayaç yazısı yok; (i) ile anlatılır
        btnReportGhost->Text = L"Bildir";
        UiSkin::AddInfo(lblGhostTitle, L"Rezerve edilmi\u015f ama bo\u015f duran (ya da ama\u00e7 d\u0131\u015f\u0131 kullan\u0131lan) bir masan\u0131n kodunu yaz. "
            L"Sahibi 10 dakika i\u00e7inde check-in yapmazsa yer bo\u015fa \u00e7\u0131kar ve s\u0131radakine verilir.", 6);
        UiSkin::AddInfo(lblTrustTitle, L"Check-in yaparsan +5, gelmezsen \u221215 puan. Puan\u0131n 40'\u0131n alt\u0131na d\u00fc\u015ferse hafta i\u00e7i "
            L"12:00\u201317:00 aras\u0131 yer ay\u0131ramazs\u0131n. Takas\u0131 tamamlamak da +5 kazand\u0131r\u0131r.", 6);
        UiSkin::AddInfo(lblWaitlistTitle, L"Dolu bir alan i\u00e7in s\u0131raya girersin. Yer bo\u015fal\u0131nca s\u0131radaki ki\u015fiye otomatik atan\u0131r; "
            L"s\u0131nav haftas\u0131nda \u00f6\u011frenciler \u00f6ne al\u0131n\u0131r.", 6);
        tabReservations->Paint += gcnew PaintEventHandler(this, &MainScreen::PaintTrustNote);
        EventHandler^ chipToggle = gcnew EventHandler(this, &MainScreen::OnChipToggle);
        rdoQuiet->CheckedChanged += chipToggle;
        rdoWhisper->CheckedChanged += chipToggle;
        rdoGroup->CheckedChanged += chipToggle;
        rdoResUpcoming->CheckedChanged += chipToggle;
        rdoResPast->CheckedChanged += chipToggle;
        chkResOutlet->CheckedChanged += chipToggle;
        chkResWindow->CheckedChanged += chipToggle;
        RecolorChips();

        // Doluluk halkaları
        for (int i = 0; i < 6; i++) UiFx::MakeRing(AppState::rings[i], UiTheme::Argb(13, 118, 108), L"dolu");
        UiFx::MakeRing(ringTrust, UiTheme::Argb(13, 118, 108), L"puan");
        UiFx::AddPulse(dotLive);

        // Açılır kutuların ilk seçimleri
        cmbNearestType->SelectedIndex = 0; // Kütüphane
        cmbResType->SelectedIndex = 1;   // Kütüphane masası (Ortam satırı görünür)
        cmbResDuration->SelectedIndex = 1;
        cmbRaceSize->SelectedIndex = 1;
        cmbRaceData->SelectedIndex = 0;
        int startIdx = Math::Max(0, Math::Min(13, DateTime::Now.Hour + 1 - 8));
        cmbResStart->SelectedIndex = startIdx;

        // Rezervasyon en fazla 7 gün sonrası için (araştırma: gece yarısı kuyruğunu azaltır)
        dtpResDate->MinDate = DateTime::Today;
        dtpResDate->MaxDate = DateTime::Today.AddDays(7);
        dtpResDate->Value = DateTime::Today;

        // Arama önerileri: yuvarlak kutu, başlık "Bunu mu arıyorsunuz?" (UiWidgets.h)
        SuggestHost^ sh = gcnew SuggestHost();
        ListBox^ lb = sh->Picks;
        lb->Click += gcnew EventHandler(this, &MainScreen::OnSuggestionPicked);
        lb->KeyDown += gcnew KeyEventHandler(this, &MainScreen::OnSuggestionKeyDown);
        this->Controls->Add(sh);
        AppState::suggestions = lb;
        AppState::suggestHost = sh;

        // Profil menüsü: yuvarlak köşeli, ikonlu; erişilebilirlik seçenekleri anahtar (UiDialogs.h)
        System::Windows::Forms::ContextMenuStrip^ pm = gcnew System::Windows::Forms::ContextMenuStrip();
        pm->Font = gcnew System::Drawing::Font(L"Segoe UI", 10.0f);
        EventHandler^ ph = gcnew EventHandler(this, &MainScreen::OnProfileMenuItem);
        AddMenu(pm, L"Profil foto\u011fraf\u0131 y\u00fckle\u2026", L"photo", ph, false)->Image =
            UiStyle::IconBitmap((wchar_t)0xE722, L"F", UiTheme::Argb(37, 99, 235), UiTheme::Argb(225, 234, 253));
        AddMenu(pm, L"Foto\u011fraf\u0131 kald\u0131r", L"nophoto", ph, false)->Image =
            UiStyle::IconBitmap((wchar_t)0xE74D, L"x", UiTheme::Argb(107, 114, 128), UiTheme::Argb(238, 239, 244));
        ToolStripMenuItem^ themeMenu = gcnew ToolStripMenuItem(L"Profil rengi ve tema");
        themeMenu->Tag = L"themes";
        themeMenu->Image = UiStyle::IconBitmap((wchar_t)0xE790, L"R", UiTheme::Argb(13, 118, 108), UiTheme::Argb(222, 241, 238));
        cli::array<String^>^ themeNames = ThemeNames();
        cli::array<int>^ themeHex = ThemeHex();
        for (int i = 0; i < themeNames->Length; i++)
        {
            ToolStripMenuItem^ it = gcnew ToolStripMenuItem(themeNames[i]);
            it->Tag = String::Format(L"theme:{0:X6}", themeHex[i]);
            it->Image = UiStyle::Swatch(FromHex(themeHex[i]));
            it->Click += ph;
            themeMenu->DropDownItems->Add(it);
        }
        pm->Items->Add(themeMenu);
        pm->Items->Add(gcnew ToolStripSeparator());
        AddMenu(pm, L"Y\u00fcksek kontrastl\u0131 yaz\u0131", L"contrast", ph, true)->Image =
            UiStyle::IconBitmap((wchar_t)0xE706, L"K", UiTheme::Argb(108, 92, 196), UiTheme::Argb(237, 233, 254));
        AddMenu(pm, L"B\u00fcy\u00fck yaz\u0131", L"bigtext", ph, true)->Image =
            UiStyle::IconBitmap((wchar_t)0xE8E9, L"A", UiTheme::Argb(22, 136, 74), UiTheme::Argb(222, 244, 230));
        pm->Items->Add(gcnew ToolStripSeparator());
        AddMenu(pm, L"Masa\u00fcst\u00fcne k\u0131sayol olu\u015ftur", L"shortcut", ph, false)->Image =
            UiStyle::IconBitmap((wchar_t)0xE71B, L"K", UiTheme::Argb(217, 106, 18), UiTheme::Argb(254, 240, 222));
        pm->Items->Add(gcnew ToolStripSeparator());
        ToolStripMenuItem^ logout = AddMenu(pm, L"\u00c7\u0131k\u0131\u015f yap", L"logout", ph, false);
        logout->ForeColor = UiTheme::Argb(206, 60, 44);
        logout->Image = UiStyle::IconBitmap((wchar_t)0xE7E8, L"x", UiTheme::Argb(206, 60, 44), UiTheme::Argb(253, 232, 228));
        ModernMenuRenderer::Apply(pm);
        AppState::profileMenu = pm;

        System::Windows::Forms::ContextMenuStrip^ nm = gcnew System::Windows::Forms::ContextMenuStrip();
        nm->Font = gcnew System::Drawing::Font(L"Segoe UI", 9.5f);
        ModernMenuRenderer::Apply(nm);
        nm->ShowImageMargin = false;
        AppState::notifMenu = nm;

        // Saat: geri sayımlar, canlı doluluk, GhostBuster, hatırlatmalar
        AppState::clock = gcnew System::Windows::Forms::Timer();
        AppState::clock->Interval = 1000;
        AppState::clock->Tick += gcnew EventHandler(this, &MainScreen::OnClockTick);

        InitCore();
        // Kart alt yazıları okulun kurulumundan
        cli::array<String^>^ subs = CardSubtitles();
        lblClassroomsSub->Text = subs[0];
        lblLibrarySub->Text = subs[1];
        lblCafeteriaSub->Text = subs[2];
        lblSportsSub->Text = subs[3];
        lblParkingSub->Text = subs[4];
        lblLockersSub->Text = subs[5];
        LoadAdminSettings();
        WireEvents();

        panelStatus->Visible = false;

        // ---------------- Ana sayfa sağ sütun ----------------
        // Duyurular (en üstte, yalnızca yönetici yazar) · Aktif rezervasyon · Ortak çalışma odası · Açılış saatleri
        {
            // Yükseklikler tasarım ölçüsünde; ekran ölçeğiyle (k) çarpılır, böylece 100% ekranda da sığar
            int colX = cardActiveRes->Left;
            int colW = cardActiveRes->Width;
            int gap = (int)(14 * k);
            AnnounceCard^ ann = gcnew AnnounceCard();
            ann->K = k;
            ann->Bounds = Rectangle(colX, cardActiveRes->Top, colW, (int)(150 * k));
            ann->CardClicked += gcnew CardActionHandler(this, &MainScreen::OnHomeCardAction);
            panelHomeRight->Controls->Add(ann);
            AppState::announceCard = ann;
            cardActiveRes->Top = ann->Bottom + gap;

            StudyCard^ study = gcnew StudyCard();
            study->K = k;
            study->Bounds = Rectangle(colX, cardActiveRes->Bottom + gap, colW, (int)(228 * k));
            study->CardClicked += gcnew CardActionHandler(this, &MainScreen::OnHomeCardAction);
            panelHomeRight->Controls->Add(study);
            AppState::studyCard = study;

            HoursCard^ hours = gcnew HoursCard();
            hours->K = k;
            hours->Bounds = Rectangle(colX, study->Bottom + gap, colW, (int)(184 * k));
            hours->CardClicked += gcnew CardActionHandler(this, &MainScreen::OnHomeCardAction);
            panelHomeRight->Controls->Add(hours);
            AppState::hoursCard = hours;
            panelHomeRight->AutoScroll = true;
        }

        // ---------------- Harita ----------------
        lblNearestTitle->AutoSize = false;
        lblNearestTitle->Text = L"Bulundu\u011fun konumdan nereye gitmek istersin?";
        lblNearestTitle->Size = System::Drawing::Size(cardNearest->Width - 40, (int)(52 * k));
        cmbNearestType->Top = lblNearestTitle->Bottom + 6;
        btnFindNearest->Top = cmbNearestType->Top - 2;
        lblNearestResult->Top = btnFindNearest->Bottom + 10;
        lblNearestResult->Text = L"";   // açıklama yazısı kaldırıldı; sonuç burada görünür
        cardNearest->Height = lblNearestResult->Bottom + 12;
        chkAccessibleRoute->Text = L"Engelsiz rota";
        chkAccessibleRoute->AutoSize = true;
        UiSkin::AddInfo(chkAccessibleRoute, L"Engelsiz rota merdivenli yollar\u0131 atlar; rampa ve asans\u00f6rl\u00fc yollar\u0131 se\u00e7er.", 4);
        UiSkin::AddInfo(lblRouteTitle, L"Ba\u015flang\u0131\u00e7 ve var\u0131\u015f se\u00e7; rota haritada \u00e7izilir. Haritay\u0131 fare tekerle\u011fiyle ya da "
            L"sa\u011f alttaki + / \u2212 d\u00fc\u011fmeleriyle yak\u0131nla\u015ft\u0131rabilir, s\u00fcr\u00fckleyerek kayd\u0131rabilirsin.", 6);

        // ---------------- Takas: sol taraf ----------------
        chkBarterRules->Text = L"Yasakl\u0131 e\u015fya vermiyorum";
        chkBarterRules->AutoSize = true;
        UiSkin::AddInfo(chkBarterRules, L"\u0130la\u00e7, g\u0131da, kimlik, para, alt\u0131n, sigara ve alkol takas edilemez. "
            L"E\u015fyan temiz ve \u00e7al\u0131\u015f\u0131r durumda olmal\u0131.", 6);
        lblOffer->Left += 30;
        lblWant->Left += 30;
        UiFx::SetDoubleBuffered(cardNewListing);
        cardNewListing->Paint += gcnew PaintEventHandler(this, &MainScreen::PaintListingCard);
        txtOfferItem->TextChanged += gcnew EventHandler(this, &MainScreen::OnBarterTextChanged);
        txtWantItem->TextChanged += gcnew EventHandler(this, &MainScreen::OnBarterTextChanged);
        // Dolap kartı: konum (yer + kat) iki satır, PIN yuvarlak kutucuklarda
        lblLockerName->AutoSize = false;
        lblLockerName->SetBounds(lblLockerTitle->Left + 36, lblLockerTitle->Bottom + 10, cardLocker->Width - lblLockerTitle->Left - 58, 46);
        lblPinCaption->Top = lblLockerName->Bottom + 8;
        lblPin->Visible = false;
        lblDeadline->Top = lblPinCaption->Bottom + 64;
        UiFx::SetDoubleBuffered(cardLocker);
        cardLocker->Paint += gcnew PaintEventHandler(this, &MainScreen::PaintLockerCard);
        UiFx::SetDoubleBuffered(panelCycleViz);

        // Takas zinciri ve çizimler: yumuşak animasyon
        AppState::chainTimer = gcnew System::Windows::Forms::Timer();
        AppState::chainTimer->Interval = 40;
        AppState::chainTimer->Tick += gcnew EventHandler(this, &MainScreen::OnChainTick);
        AppState::chainTimer->Start();

        LayoutNewRes();
        SetActiveNav(0);

        // Yumuşak görünüm: pürüzsüz yuvarlak düğmeler, yuvarlak metin kutuları,
        // tek oklu açılır listeler, onay kutuları, el işareti (UiSkin.h)
        UiSkin::Exclude(btnNotifications);   // zil kendi çiziliyor
        UiSkin::Apply(this);

        // Üst menü: pencere daralınca düğmeler sıkışır, arama kutusu daralır; hiçbir şey üst üste binmez
        this->MinimumSize = System::Drawing::Size((int)(1180 * k), (int)(720 * k));
        panelNavRight->LocationChanged += gcnew EventHandler(this, &MainScreen::OnTopBarMoved);
        LayoutTopBar();

        this->ResumeLayout(false);
        this->PerformLayout();
    }

    static bool InsideHoverCard(Control^ c)
    {
        Control^ p = c->Parent;
        while (p != nullptr)
        {
            if (Is(p->Tag, L"card")) return true;
            p = p->Parent;
        }
        return false;
    }

    static void EnableHovers(Control^ parent)
    {
        for each (Control^ c in parent->Controls)
        {
            if (!InsideHoverCard(c))
            {
                if (Is(c->Tag, L"card")) UiFx::EnableHover(c, 4);
                else if (Is(c->Tag, L"btn")) UiFx::EnableHover(c, 2);
                else if (Is(c->Tag, L"circle")) UiFx::EnableHover(c, 3);
            }
            EnableHovers(c);
        }
    }

    void MainScreen::StyleTree(Control^ parent)
    {
        for each (Control^ c in parent->Controls)
        {
            if (Is(c->Tag, L"card") || Is(c->Tag, L"panel")) UiFx::Round(c, 18);
            else if (Is(c->Tag, L"btn")) UiFx::Round(c, 12);
            else if (Is(c->Tag, L"circle")) UiFx::Circle(c);

            if (dynamic_cast<Panel^>(c) != nullptr || dynamic_cast<TabPage^>(c) != nullptr)
                UiFx::SetDoubleBuffered(c);

            ButtonBase^ b = dynamic_cast<ButtonBase^>(c);
            if (b != nullptr && b->FlatStyle == FlatStyle::Flat)
            {
                Color back = b->BackColor;
                b->FlatAppearance->MouseOverBackColor = UiFx::Mix(back, UiTheme::Argb(24, 39, 71), 0.07f);
                b->FlatAppearance->MouseDownBackColor = UiFx::Mix(back, UiTheme::Argb(24, 39, 71), 0.15f);
            }
            StyleTree(c);
        }
    }

    void MainScreen::StyleGrid(DataGridView^ g)
    {
        g->EnableHeadersVisualStyles = false;
        g->ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle::None;
        g->ColumnHeadersDefaultCellStyle->BackColor = Color::White;
        g->ColumnHeadersDefaultCellStyle->ForeColor = UiTheme::Argb(90, 98, 130);
        g->ColumnHeadersDefaultCellStyle->SelectionBackColor = Color::White;
        g->ColumnHeadersDefaultCellStyle->SelectionForeColor = UiTheme::Argb(90, 98, 130);
        g->ColumnHeadersDefaultCellStyle->Font = gcnew System::Drawing::Font(L"Segoe UI", 9.0f, FontStyle::Bold);
        g->ColumnHeadersDefaultCellStyle->Padding = System::Windows::Forms::Padding(6, 0, 0, 0);
        g->CellBorderStyle = DataGridViewCellBorderStyle::SingleHorizontal;
        g->GridColor = UiTheme::Argb(237, 233, 254);
        g->RowTemplate->Height = 38;
        g->DefaultCellStyle->Font = gcnew System::Drawing::Font(L"Segoe UI", 9.5f);
        g->DefaultCellStyle->ForeColor = UiTheme::Argb(24, 39, 71);
        g->DefaultCellStyle->BackColor = Color::White;
        g->DefaultCellStyle->SelectionBackColor = UiTheme::Argb(237, 233, 254);
        g->DefaultCellStyle->SelectionForeColor = UiTheme::Argb(24, 39, 71);
        g->DefaultCellStyle->Padding = System::Windows::Forms::Padding(6, 0, 0, 0);
        g->Cursor = Cursors::Hand;
        g->CellMouseEnter += gcnew DataGridViewCellEventHandler(this, &MainScreen::OnGridCellEnter);
        g->CellMouseLeave += gcnew DataGridViewCellEventHandler(this, &MainScreen::OnGridCellLeave);
        UiFx::Round(g, 12);
    }

    void MainScreen::WireEvents()
    {
        this->Shown += gcnew EventHandler(this, &MainScreen::OnFormShown);
        this->FormClosed += gcnew FormClosedEventHandler(&SaveHooks::OnClosed);
        this->KeyDown += gcnew KeyEventHandler(this, &MainScreen::OnFormKeyDown);

        // ---- üst menü ----
        EventHandler^ nav = gcnew EventHandler(this, &MainScreen::OnNavClick);
        for each (Button^ b in navButtons) b->Click += nav;
        lblAppLogo->Click += gcnew EventHandler(this, &MainScreen::OnLogoClick);
        txtGlobalSearch->TextChanged += gcnew EventHandler(this, &MainScreen::OnSearchTextChanged);
        txtGlobalSearch->KeyDown += gcnew KeyEventHandler(this, &MainScreen::OnSearchKeyDown);
        btnGlobalSearch->Click += gcnew EventHandler(this, &MainScreen::OnSearchClick);
        btnNotifications->Click += gcnew EventHandler(this, &MainScreen::OnNotificationsClick);
        btnNotifications->Paint += gcnew PaintEventHandler(this, &MainScreen::PaintBell);
        EventHandler^ prof = gcnew EventHandler(this, &MainScreen::OnProfileClick);
        picTopAvatar->Click += prof;
        lblUserSummary->Click += prof;
        lblUserTrust->Click += prof;
        picTopAvatar->Paint += gcnew PaintEventHandler(this, &MainScreen::PaintAvatar);

        // ---- ana sayfa ----
        dotLive->Paint += gcnew PaintEventHandler(this, &MainScreen::PaintLiveDot);
        EventHandler^ cardClick = gcnew EventHandler(this, &MainScreen::OnStatCardClick);
        Dictionary<Control^, int>^ cardOf = AppState::cardOf;
        for (int i = 0; i < 6; i++)
        {
            Panel^ cd = AppState::cards[i];
            cardOf[cd] = i;
            cd->Click += cardClick;
            for each (Control^ ch in cd->Controls)
            {
                cardOf[ch] = i;
                ch->Click += cardClick;
                ch->Cursor = Cursors::Hand;
            }
        }
        btnCheckInNow->Click += gcnew EventHandler(this, &MainScreen::OnCheckInNow);
        btnCancelActive->Click += gcnew EventHandler(this, &MainScreen::OnCancelActive);

        // ---- harita ----
        EventHandler^ route = gcnew EventHandler(this, &MainScreen::OnRouteInputChanged);
        cmbStartNode->SelectedIndexChanged += route;
        cmbEndNode->SelectedIndexChanged += route;
        chkAccessibleRoute->CheckedChanged += route;
        safe_cast<MapCanvas^>(mapCanvas)->AlgorithmChanged += route;   // haritadaki Dijkstra / A* düğmesi
        btnFindRoute->Click += gcnew EventHandler(this, &MainScreen::OnStartRoute);
        btnFindNearest->Click += gcnew EventHandler(this, &MainScreen::OnFindNearest);

        // ---- takas ----
        btnPublishListing->Click += gcnew EventHandler(this, &MainScreen::OnPublishListing);
        btnConfirmDrop->Click += gcnew EventHandler(this, &MainScreen::OnConfirmDrop);
        btnConfirmPickup->Click += gcnew EventHandler(this, &MainScreen::OnConfirmPickup);
        btnReportListing->Click += gcnew EventHandler(this, &MainScreen::OnReportListing);
        panelCycleViz->Paint += gcnew PaintEventHandler(this, &MainScreen::PaintCycle);
        panelSteps->Paint += gcnew PaintEventHandler(this, &MainScreen::PaintSteps);

        // ---- rezervasyonlarım ----
        btnFindSlots->Click += gcnew EventHandler(this, &MainScreen::OnFindSlots);
        rdoResUpcoming->CheckedChanged += gcnew EventHandler(this, &MainScreen::OnResFilterChanged);
        dgvMyReservations->SelectionChanged += gcnew EventHandler(this, &MainScreen::OnMyResSelectionChanged);
        btnDoCheckIn->Click += gcnew EventHandler(this, &MainScreen::OnDoCheckIn);
        btnExtendRes->Click += gcnew EventHandler(this, &MainScreen::OnExtendRes);
        btnCancelSelected->Click += gcnew EventHandler(this, &MainScreen::OnCancelSelected);
        btnLeaveWaitlist->Click += gcnew EventHandler(this, &MainScreen::OnLeaveWaitlist);
        btnReportGhost->Click += gcnew EventHandler(this, &MainScreen::OnReportGhost);
        panelQr->Paint += gcnew PaintEventHandler(this, &MainScreen::PaintQr);

        // ---- geliştirici ----
        btnRunRace->Click += gcnew EventHandler(this, &MainScreen::OnRunRace);
        btnAvlTest->Click += gcnew EventHandler(this, &MainScreen::OnAvlTest);
        btnTrieTest->Click += gcnew EventHandler(this, &MainScreen::OnTrieTest);
        btnDijkstraTest->Click += gcnew EventHandler(this, &MainScreen::OnDijkstraTest);
        btnSaveAdmin->Click += gcnew EventHandler(this, &MainScreen::OnSaveAdmin);
        btnCampusSetup->Click += gcnew EventHandler(this, &MainScreen::OnCampusSetup);
        panelRaceChart->Paint += gcnew PaintEventHandler(this, &MainScreen::PaintRace);

        // İmleç gelince büyüme (kartlar, düğmeler, avatar)
        EnableHovers(this);

        // Haritadaki ilk rota yazısı
        OnRouteInputChanged(nullptr, nullptr);
    }

    // -----------------------------------------------------------------
    //  Saf C++ çekirdeği örnek kampüs verisiyle kur
    // -----------------------------------------------------------------
    void MainScreen::InitCore()
    {
        g_trie = new SmartCampus::Trie();
        g_resTree = new SmartCampus::AVLTree<int, SmartCampus::Reservation>();
        g_undo = new SmartCampus::ActionStack<SmartCampus::UserAction>();
        g_waitlists = new SmartCampus::HashTable<std::string, SmartCampus::WaitlistQueue<SmartCampus::WaitlistEntry>>();
        g_users = new SmartCampus::HashTable<std::string, SmartCampus::User>();
        g_cancelled = new std::vector<SmartCampus::Reservation>();
        g_spots = new std::vector<SmartCampus::FacilityNode>();
        g_selfResIds = new std::vector<int>();
        g_barter = new SmartCampus::BarterGraph();
        g_lockers = new SmartCampus::LockerEscrowManager();
        g_ghost = new SmartCampus::GhostBusterEngine();
        g_ghost->setPenaltyPoints(AccountRules::GetSettingInt(L"penalty", 15));   // Yönetim panelinden ayarlanır
        g_ghost->setCheckInLimit(AccountRules::GetSettingInt(L"checkinLimit", 15));
        g_campus = new SmartCampus::CampusGraph();
        g_userId = new std::string("2026001");
        AccountRules::EnsureRegistry();

        // ---- okulun kampüs kurulumu (Yönetim > Kampüs Kurulumu) ya da sunum için demo ----
        AppState::demoMode = AccountRules::GetSettingBool(L"demoMode", !CampusConfig::Exists());
        if (AppState::demoMode) AppState::config = CampusConfig::Demo();
        else
        {
            AppState::config = CampusConfig::Load();
            if (AppState::config->CountOf(PointKind::Building) == 0)
            {
                AppState::config = CampusConfig::Demo();   // kurulum boş / bozuk: demo ile aç
                AppState::demoMode = true;
            }
        }
        if (!AppState::demoMode)
        {
            g_saveUsers = "data/kurum/guven_puanlari.csv";
            g_saveReservations = "data/kurum/rezervasyonlar.json";
            g_saveBarter = "data/kurum/takas.json";
        }

        typedef SmartCampus::FacilityType FT;
        // ---- rezerve edilebilir alanlar ----
        if (AppState::demoMode)
        {
            AddSpot("MUH-B102", L"MUH-B102 \u00b7 Derslik", FT::BLOCK_CLASSROOM, 45, 10, 38, true, false, false, "");
            AddSpot("A-101", L"A-101 \u00b7 Derslik", FT::BLOCK_CLASSROOM, 40, 30, 35, true, false, true, "#MAT105");
            AddSpot("B-204", L"B-204 \u00b7 Bilgisayar Lab", FT::BLOCK_CLASSROOM, 30, 27, 40, true, true, false, "#VeriYapilari");
            AddSpot("KUT-D01", L"KUT-D01 \u00b7 Sessiz masa", FT::LIBRARY_DESK, 1, 0, 22, true, true, true, "#VeriYapilari");
            AddSpot("KUT-S12", L"KUT-S12 \u00b7 Sessiz masa", FT::LIBRARY_DESK, 1, 0, 25, false, false, true, "");
            AddSpot("KUT-D07", L"KUT-D07 \u00b7 Bilgisayarl\u0131 masa", FT::LIBRARY_DESK, 1, 0, 30, true, true, false, "");
            AddSpot("KUT-G03", L"KUT-G03 \u00b7 Grup odas\u0131", FT::LIBRARY_DESK, 6, 2, 48, true, true, true, "#Proje");
            AddSpot("KUT-G04", L"KUT-G04 \u00b7 Grup odas\u0131", FT::LIBRARY_DESK, 6, 0, 45, true, false, true, "");
            AddSpot("SAHA-FUTBOL", L"A\u00e7\u0131k hal\u0131 saha", FT::SPORTS_FIELD, 14, 0, 75, false, false, false, "");
            AddSpot("SAHA-BASKET", L"Kapal\u0131 basketbol ve voleybol", FT::SPORTS_FIELD, 12, 0, 70, false, false, false, "");
            AddSpot("OTO-A18", L"Otopark A-18 \u00b7 \u015farjl\u0131", FT::PARKING_LOT, 1, 0, 60, true, false, false, "");
            AddSpot("OTO-B07", L"Otopark B-07", FT::PARKING_LOT, 1, 0, 60, false, false, false, "");
            AddSpot("YEMEKHANE", L"Yemekhane \u00b7 30 dk dilim", FT::CAFETERIA, 200, 130, 70, false, false, true, "");
        }
        else AddConfigSpots(AppState::config);

        // ---- kampüs grafı = harita (Dijkstra / A* bu graf üzerinde çalışır) ----
        BuildCampusGraph(safe_cast<MapCanvas^>(mapCanvas), AppState::config);

        // Harita açılır listeleri: binalar ve girişler
        cmbStartNode->Items->Clear();
        cmbEndNode->Items->Clear();
        AppState::placeIds->Clear();
        int startIdx = 0;
        int endIdx = -1;
        for each (CampusPoint^ p in AppState::config->Points)
        {
            if (p->Kind != PointKind::Building && p->Kind != PointKind::Gate) continue;
            if (p->Kind == PointKind::Gate && startIdx == 0 && AppState::placeIds->Count > 0 &&
                AppState::config->Find(AppState::placeIds[0])->Kind != PointKind::Gate) startIdx = AppState::placeIds->Count;
            if (p->Kind == PointKind::Building && p->Category == BuildingKind::Library && endIdx < 0) endIdx = AppState::placeIds->Count;
            AppState::placeIds->Add(p->Id);
            cmbStartNode->Items->Add(p->Name);
            cmbEndNode->Items->Add(p->Name);
        }
        if (endIdx < 0 || endIdx == startIdx) endIdx = (startIdx == 0) ? 1 : 0;
        if (AppState::placeIds->Count > 0) cmbStartNode->SelectedIndex = startIdx;
        if (endIdx < AppState::placeIds->Count) cmbEndNode->SelectedIndex = endIdx;

        // ---- kayıtlı kullanıcılar (güven puanları) ----
        LoadSavedUsers();
        if (AppState::demoMode)
        {
            PutSeedUsers(*g_users);
            DateTime today = DateTime::Today;
            int now = NowMinutes();
            typedef SmartCampus::ReservationStatus RS;
            // Ahmet masayı tuttu ama gelmedi: 5 dk sonra GhostBuster düşürür (ihbar demosu: KUT-D01)
            if (now >= 10 && now < 22 * 60)
                AddReservation("2026002", "KUT-D01", today, now - 10, now + 110, RS::PENDING_CHECKIN, L"Ders \u00e7al\u0131\u015fma", true);
            if (now < 22 * 60)
                AddReservation("2026005", "KUT-G03", today, now, now + 120, RS::ACTIVE, L"Proje / grup \u00e7al\u0131\u015fmas\u0131", false);
            // 18:00 sahalar dolu (bekleme listesi demosu)
            for (int d = 0; d <= 1; d++)
            {
                AddReservation("2026003", "SAHA-FUTBOL", today.AddDays(d), 18 * 60, 19 * 60, RS::PENDING_CHECKIN, L"Spor", false);
                AddReservation("2026004", "SAHA-BASKET", today.AddDays(d), 18 * 60, 19 * 60, RS::PENDING_CHECKIN, L"Spor", false);
            }
            (*g_waitlists)["SAHA-FUTBOL"].enqueue(SmartCampus::WaitlistEntry("2026004", "Mert D.", "SAHA-FUTBOL", now, 85));

            // ---- takas ilanları (A -> B -> C -> A demosu: kullanıcı "Kitap verir, Suluk ister" yazınca zincir kapanır) ----
            AddListing(1, "2026002", L"Ahmet Y.", L"Suluk", L"Kulakl\u0131k");
            AddListing(2, "2026003", L"Zeynep K.", L"Kulakl\u0131k", L"Kitap");
            AddListing(3, "2026004", L"Mert D.", L"Hesap makinesi", L"Powerbank");
            AddListing(4, "2026005", L"Selin A.", L"Powerbank", L"Ders notu");
        }

        // ---- önceki oturumdan kalan rezervasyon ve ilanlar ----
        LoadSavedActivity();

        // ---- arama dizini (Trie) ----
        if (AppState::demoMode)
        {
            for (size_t i = 0; i < g_spots->size(); i++)
            {
                String^ id = ToNet((*g_spots)[i].facilityId);
                AddSearch(NiceName(id), L"fac:" + id);
            }
        }
        for (int i = 0; i < AppState::placeIds->Count; i++)
            AddSearch(AppState::config->Find(AppState::placeIds[i])->Name + L" (harita)", L"place:" + Convert::ToString(i));
        cli::array<String^>^ items = gcnew cli::array<String^> { L"Suluk", L"Kulakl\u0131k", L"Kitap", L"Hesap makinesi", L"Powerbank", L"Ders notu" };
        for (int i = 0; i < items->Length; i++) AddSearch(items[i] + L" (takas)", L"item:" + items[i]);
        AddSearch(L"Rezervasyonlar\u0131m", L"page:3");
        AddSearch(L"Bekleme listesi", L"page:3");
        AddSearch(L"Hayalet masa bildir", L"page:3");
        AddSearch(L"Check-in", L"page:3");
        AddSearch(L"Takas ilan\u0131 ver", L"page:2");
        AddSearch(L"Engelsiz rota", L"page:1");
        AddSearch(L"Duyurular", L"page:5");
        AddSearch(L"A\u00e7\u0131l\u0131\u015f saatleri", L"page:0");
    }

    void MainScreen::LoadAdminSettings()
    {
        txtDomain->Text = AccountRules::GetDomain();
        numCheckinLimit->Value = System::Decimal(Math::Max(5, Math::Min(60, AccountRules::GetSettingInt(L"checkinLimit", 15))));
        numPenalty->Value = System::Decimal(Math::Max(0, Math::Min(50, AccountRules::GetSettingInt(L"penalty", 15))));
        numMaxRes->Value = System::Decimal(Math::Max(1, Math::Min(5, AccountRules::GetSettingInt(L"maxRes", 2))));
        numCycleLimit->Value = System::Decimal(Math::Max(2, Math::Min(6, AccountRules::GetSettingInt(L"cycleLimit", 4))));
        chkExamWeek->Checked = AccountRules::GetSettingBool(L"examWeek", false);
        chkGuestAccess->Checked = AccountRules::GetSettingBool(L"guestAccess", true);
        chkShowStatusBar->Checked = AccountRules::GetSettingBool(L"statusBar", true);
        lblTrustRules->Text = TrustRulesText();
    }

    // -----------------------------------------------------------------
    //  Giriş yapan kullanıcı
    // -----------------------------------------------------------------
    // -----------------------------------------------------------------
    //  Kurum yöneticisi araçları (Yönetim paneli · Kurum ayarları kartı)
    // -----------------------------------------------------------------
    ref class AdminTools abstract sealed
    {
    public:
        static void OnRegistry(Object^ sender, EventArgs^ e)
        {
            AdminDialogs::ShowRegistry(safe_cast<Control^>(sender)->FindForm());
        }

        static void OnLog(Object^ sender, EventArgs^ e)
        {
            AdminDialogs::ShowLog(safe_cast<Control^>(sender)->FindForm());
        }

        static void OnAdmins(Object^ sender, EventArgs^ e)
        {
            AdminDialogs::EditAdmins(safe_cast<Control^>(sender)->FindForm());
        }

        // Veri klasörü (hesaplar, öğrenci listesi, kayıt defteri, rezervasyonlar, ilanlar) Explorer'da açılır
        static void OnDataFolder(Object^ sender, EventArgs^ e)
        {
            try
            {
                String^ dir = System::IO::Path::GetFullPath(AccountRules::DataDir());
                System::Diagnostics::Process::Start(L"explorer.exe", L"\"" + dir + L"\"");
            }
            catch (Exception^ ex)
            {
                UiDialogs::Show(nullptr, L"Veri klas\u00f6r\u00fc", L"Klas\u00f6r a\u00e7\u0131lamad\u0131: " + ex->Message, 3);
            }
        }

        static Button^ Add(Control^ parent, String^ text, int x, int y, int w, float k, EventHandler^ h)
        {
            Button^ b = Add(parent, text, x, y, w, h);
            b->Height = (int)(36 * k);
            return b;
        }

        static Button^ Add(Control^ parent, String^ text, int x, int y, int w, EventHandler^ h)
        {
            Button^ b = gcnew Button();
            b->Text = text;
            b->Font = gcnew System::Drawing::Font(L"Segoe UI Semibold", 9.5f);
            b->FlatStyle = FlatStyle::Flat;
            b->FlatAppearance->BorderSize = 1;
            b->FlatAppearance->BorderColor = UiStyle::AccentTint(0.55f);
            b->FlatAppearance->MouseOverBackColor = UiStyle::AccentTint(0.78f);
            b->BackColor = UiStyle::AccentTint(0.9f);
            b->ForeColor = UiStyle::AccentText();
            b->UseVisualStyleBackColor = false;
            b->Location = Point(x, y);
            b->Size = System::Drawing::Size(w, 32);
            b->Click += h;
            parent->Controls->Add(b);
            b->BringToFront();
            UiSkin::ApplyTo(b);
            return b;
        }
    };

    void MainScreen::SetCurrentUser(String^ fullName, String^ email, String^ department, bool isGuest)
    {
        if (String::IsNullOrWhiteSpace(fullName)) fullName = L"Eyl\u00fcl U\u00e7ar";
        if (email == nullptr) email = L"";
        if (String::IsNullOrWhiteSpace(department))
        {
            if (isGuest) department = L"Misafir";
            else department = L"Bilgisayar M\u00fchendisli\u011fi";
        }

        // Kullanici kimligi: okul numarasi (kayittan, hesaptan ya da no@alanadi e-postasindan)
        String^ no = nullptr;
        if (!isGuest) no = AccountRules::StudentNoOf(email);
        std::string newId;
        if (!isGuest && !String::IsNullOrEmpty(no)) newId = ToStd(no);
        else if (!isGuest && email->Length == 0) newId = "2026001";
        else newId = "M-" + ToStd(Key(email));

        AppState::userName = AccountRules::NormalizeName(fullName);
        AppState::userEmail = email;
        AppState::userDept = department;
        AppState::isGuest = isGuest;

        // Kurum yöneticisi (Kurum ayarlarında kayıtlı e-posta): Yönetim paneli her zaman açık
        AccountInfo^ accInfo = AccountRules::FindAccount(email);
        AppState::isAdmin = AccountRules::IsAdminEmail(email) || (accInfo != nullptr && String::Equals(accInfo->Role, L"yonetici"));
        if (AppState::isAdmin) AppState::isGuest = false;
        if (AppState::announceCard != nullptr)
        {
            AppState::announceCard->CanPost = AppState::isAdmin;   // duyuruyu yalnızca yönetici yazar
            AppState::announceCard->Invalidate();
        }

        std::string oldId = *g_userId;
        *g_userId = newId;
        if (g_users->count(newId) == 0)
            (*g_users)[newId] = SmartCampus::User(newId, ToStd(AppState::userName), ToStd(department), isGuest ? 80 : 100);

        if (!AppState::userReady)
        {
            // Önceki oturumdan kayıtlı rezervasyonları varsa örnek veri eklenmez
            std::vector<SmartCampus::Reservation> existing = g_resTree->getInOrderList();
            for (size_t i = 0; i < existing.size(); i++)
                if (existing[i].userId == newId) g_selfResIds->push_back(existing[i].reservationId);

            int now = NowMinutes();
            if (g_selfResIds->empty() && AppState::demoMode)
            {
                // Kullanıcının kendi örnek verisi (ilk açılış, yalnızca demo)
                DateTime today = DateTime::Today;
                int s = ((now + 9) / 5) * 5;
                typedef SmartCampus::ReservationStatus RS;
                String^ fac = L"KUT-G04";
                if (isGuest) fac = L"KUT-S12";
                if (s + 120 <= 23 * 60 + 59)
                    g_selfResIds->push_back(AddReservation(newId, ToStd(fac), today, s, s + 120, RS::PENDING_CHECKIN, L"Proje / grup \u00e7al\u0131\u015fmas\u0131", true));
                else
                    g_selfResIds->push_back(AddReservation(newId, ToStd(fac), today.AddDays(1), 600, 720, RS::PENDING_CHECKIN, L"Ders \u00e7al\u0131\u015fma", false));
                if (!isGuest)
                    g_selfResIds->push_back(AddReservation(newId, "B-204", today.AddDays(1), 600, 720, RS::PENDING_CHECKIN, L"Ders \u00e7al\u0131\u015fma", false));
                g_selfResIds->push_back(AddReservation(newId, isGuest ? "KUT-D07" : "A-101", today.AddDays(-1), 840, 960, RS::COMPLETED, L"Ders \u00e7al\u0131\u015fma", false));
                g_selfResIds->push_back(AddReservation(newId, "SAHA-FUTBOL", today.AddDays(-3), 1080, 1140, RS::COMPLETED, L"Spor", false));
            }
            if (AppState::demoMode)
                (*g_waitlists)["SAHA-FUTBOL"].enqueue(SmartCampus::WaitlistEntry(newId, ToStd(AccountRules::MaskedName(AppState::userName)),
                    "SAHA-FUTBOL", now, (*g_users)[newId].trustScore, !isGuest));
            ApplyExamPriority();

            // Kayıtlı takas ilanı varsa kaldığı yerden devam eder
            std::vector<SmartCampus::BarterItem> items = g_barter->getAllListings();
            for (size_t i = 0; i < items.size(); i++)
            {
                if (items[i].ownerUserId != newId || items[i].itemId < 100) continue;
                if (items[i].state != SmartCampus::EscrowState::WAITING_FOR_CYCLE) continue;
                AppState::myItemId = items[i].itemId;
                AppState::barterStep = 0;
                ListingOf(items[i].itemId)[0] = AccountRules::MaskedName(AppState::userName);
            }
            AppState::userReady = true;
        }
        else if (oldId != newId)
        {
            // Örnek veriyi yeni kullanıcıya taşı
            for (size_t i = 0; i < g_selfResIds->size(); i++)
            {
                SmartCampus::Reservation* r = g_resTree->search((*g_selfResIds)[i]);
                if (r != nullptr) r->userId = newId;
            }
            for (auto it = g_waitlists->begin(); it != g_waitlists->end(); ++it)
            {
                std::vector<SmartCampus::WaitlistEntry> v = it->second.toVector();
                it->second.clear();
                for (size_t i = 0; i < v.size(); i++)
                {
                    if (v[i].userId == oldId)
                    {
                        v[i].userId = newId;
                        v[i].isStudent = !isGuest;
                    }
                    it->second.enqueue(v[i]);
                }
            }
            if (AppState::myItemId >= 0)
            {
                SmartCampus::BarterItem* b = g_barter->getListing(AppState::myItemId);
                if (b != nullptr) b->ownerUserId = newId;
            }
        }
        if (AppState::isAdmin && !AppState::adminReady)
        {
            AppState::adminReady = true;
            float k = AppState::uiScale;
            AppState::adminNav->Visible = true;   // menüde "Yönetim" (sekme 4)
            LayoutTopBar();

            // Yönetim paneli: "Yönetici araçları" kartı (veri yapısı testleri kartının yerinde;
            // o kart geliştirici modunda geri gelir)
            Panel^ tools = gcnew Panel();
            tools->BackColor = Color::White;
            tools->Bounds = cardDsDemo->Bounds;
            tools->Anchor = cardDsDemo->Anchor;
            cardDsDemo->Parent->Controls->Add(tools);
            UiFx::Round(tools, 18);
            UiFx::SetDoubleBuffered(tools);
            UiSkin::ApplyTo(tools);   // pürüzsüz yuvarlak kenar
            Label^ tt = gcnew Label();
            tt->AutoSize = true;
            tt->Font = lblDsDemoTitle->Font;
            tt->ForeColor = lblDsDemoTitle->ForeColor;
            tt->Text = L"Y\u00f6netici ara\u00e7lar\u0131";
            tt->Location = lblDsDemoTitle->Location;
            tools->Controls->Add(tt);
            int bw = (int)(205 * k);
            int c1 = (int)(20 * k), c2 = (int)(240 * k), c3 = (int)(460 * k);
            int r1 = (int)(60 * k), r2 = (int)(108 * k), r3 = (int)(156 * k);
            AdminTools::Add(tools, L"\u00d6\u011frenci listesi", c1, r1, bw, k, gcnew EventHandler(&AdminTools::OnRegistry));
            AdminTools::Add(tools, L"Kay\u0131t defteri", c2, r1, bw, k, gcnew EventHandler(&AdminTools::OnLog));
            AdminTools::Add(tools, L"Y\u00f6netici hesaplar\u0131", c3, r1, bw, k, gcnew EventHandler(&AdminTools::OnAdmins));
            AdminTools::Add(tools, L"Duyurular", c1, r2, bw, k, gcnew EventHandler(this, &MainScreen::OnAdminAnnounce));
            AdminTools::Add(tools, L"A\u00e7\u0131l\u0131\u015f saatleri", c2, r2, bw, k, gcnew EventHandler(this, &MainScreen::OnAdminHours));
            AdminTools::Add(tools, L"Deneme ilanlar\u0131 ekle", c3, r2, bw, k, gcnew EventHandler(this, &MainScreen::OnAdminSeedListings));
            AdminTools::Add(tools, L"Veri klas\u00f6r\u00fcn\u00fc a\u00e7", c1, r3, bw, k, gcnew EventHandler(&AdminTools::OnDataFolder));
            AdminTools::Add(tools, L"Kamp\u00fcs haritas\u0131", c2, r3, bw, k, gcnew EventHandler(this, &MainScreen::OnCampusSetup));
            UiSkin::AddInfo(tt, L"\u00d6\u011frenci listesi: hesap a\u00e7abilecek \u00f6\u011frenciler. Kay\u0131t defteri: her kay\u0131t denemesi. "
                L"Deneme ilanlar\u0131: test \u00f6\u011frencileri ad\u0131na takas ilan\u0131 koyar (tek ba\u015f\u0131na zincir denemek i\u00e7in). "
                L"Veri klas\u00f6r\u00fc: b\u00fct\u00fcn kay\u0131t dosyalar\u0131 (hesaplar, rezervasyonlar, ilanlar).", 6);
            cardDsDemo->Visible = AppState::devMode;
            tools->Visible = !AppState::devMode;
            tools->BringToFront();
            AppState::adminToolsCard = tools;

            // Harita sekmesinde: kampüs değişince yönetici haritayı buradan düzenler
            AppState::mapEditButton = AdminTools::Add(panelMapRight, L"Haritay\u0131 d\u00fczenle (Kamp\u00fcs Kurulumu)", cardNearest->Left,
                cardNearest->Bottom + (int)(14 * k), cardNearest->Width, k, gcnew EventHandler(this, &MainScreen::OnCampusSetup));
            AppState::mapEditButton->Height = (int)(42 * k);

            // Duyurular sayfası: yönetici yazma kutusu
            RefreshAnnouncements();
            UiSkin::AddInfo(lblAdminTitle, L"Bu ayarlar b\u00fct\u00fcn okul i\u00e7in ge\u00e7erlidir. Check-in s\u00fcresi dolunca rezervasyon d\u00fc\u015fer; "
                L"gelmeme cezas\u0131 g\u00fcven puan\u0131ndan d\u00fc\u015f\u00fcl\u00fcr. Takas zinciri s\u0131n\u0131r\u0131 en fazla ka\u00e7 ki\u015filik zincir aranaca\u011f\u0131n\u0131 belirler.", 6);
            lblDevTitle->Text = L"Y\u00f6netim Paneli";
            lblDevInfo->Text = L"Kurum y\u00f6neticisi giri\u015fi \u00b7 kurum ayarlar\u0131, \u00f6\u011frenci listesi, kay\u0131t defteri, duyurular ve kamp\u00fcs haritas\u0131 burada.";
            lblDevInfo->AutoSize = true;
        }
        RefreshUserUi();
    }

    // =================================================================
    //  GENEL: menü, durum çubuğu, bildirimler
    // =================================================================
    // Üst menü yerleşimi: görünen menü düğmeleri yan yana dizilir. Pencere dar olduğunda
    // önce düğmelerin iç boşluğu azalır, sonra arama kutusu daralır (en sonda gizlenir).
    void MainScreen::LayoutTopBar()
    {
        if (navButtons == nullptr || navButtons->Count == 0 || txtGlobalSearch == nullptr) return;
        float k = AppState::uiScale;
        if (k <= 0.0f) k = 1.0f;
        Control^ frame = UiSkin::FrameOf(txtGlobalSearch);
        if (frame == nullptr) return;   // yumuşak görünüm henüz uygulanmadı (ApplyStyle sonunda çağrılır)
        if (AppState::searchRight0 == 0)
        {
            AppState::searchLeft0 = txtGlobalSearch->Left;
            AppState::searchRight0 = txtGlobalSearch->Right;
        }
        int framePad = txtGlobalSearch->Left - frame->Left;
        int gap = (int)(5 * k);
        cli::array<int>^ pads = gcnew cli::array<int> { (int)(38 * k), (int)(24 * k), (int)(14 * k) };
        int boxLeft = AppState::searchLeft0;
        for (int p = 0; p < pads->Length; p++)
        {
            int x = btnNavHome->Left;
            for (int i = 0; i < navButtons->Count; i++)
            {
                Button^ b = navButtons[i];
                if (Object::ReferenceEquals(b, AppState::adminNav) && !AppState::isAdmin) continue;   // Yönetim yalnızca yöneticide
                if (Object::ReferenceEquals(b, btnNavBarter) && AppState::isGuest) continue;          // misafirde Takas yok
                int w = TextRenderer::MeasureText(b->Text, b->Font).Width + pads[p];
                b->SetBounds(x, b->Top, w, b->Height);
                x += w + gap;
            }
            int navRight = x - gap;
            // arama kutusunun yuvarlak çerçevesi menünün en az 16 px sağında başlasın
            int allowedFrameLeft = navRight + (int)(16 * k) - panelNavRight->Left;
            boxLeft = Math::Max(AppState::searchLeft0, allowedFrameLeft + framePad);
            if (AppState::searchRight0 - boxLeft >= (int)(150 * k)) break;
        }
        bool fits = AppState::searchRight0 - boxLeft >= (int)(80 * k);
        if (fits) txtGlobalSearch->SetBounds(boxLeft, txtGlobalSearch->Top, AppState::searchRight0 - boxLeft, txtGlobalSearch->Height);
        txtGlobalSearch->Visible = fits;
        btnNavReservations->Invalidate();
    }

    void MainScreen::OnTopBarMoved(Object^ sender, EventArgs^ e)
    {
        LayoutTopBar();
    }

    void MainScreen::SetActiveNav(int index)
    {
        if (index == 4 && !AppState::devMode && !AppState::isAdmin) index = 0;
        if (index == 2 && AppState::isGuest)
        {
            ShowToast(L"Ak\u0131ll\u0131 dolap takas\u0131 \u00f6\u011frencilere \u00f6zel.", false);
            return;
        }
        // Sayfalar arası yumuşak (yavaş) geçiş
        bool fade = AppState::userReady && this->Visible && tabMain->SelectedIndex != index;
        if (fade) UiSkin::BeginFade(tabMain);
        tabMain->SelectedIndex = index;
        for (int i = 0; i < navButtons->Count; i++)
        {
            bool active = (i == index);
            Button^ b = navButtons[i];
            b->BackColor = active ? AccentTint(AppState::accent, 0.88f) : Color::White;
            b->ForeColor = active ? AccentText(AppState::accent) : UiTheme::Argb(90, 98, 130);
            b->FlatAppearance->MouseOverBackColor = active ? AccentTint(AppState::accent, 0.82f) : AccentTint(AppState::accent, 0.95f);
        }
        HideSuggestions();
        if (!AppState::userReady) return;
        if (index == 2) { RefreshMarket(); RefreshBarter(); }
        if (index == 3) { RefreshMyReservations(); RefreshWaitlist(); RefreshTrust(); }
        if (index == 4) RefreshDevTable();
        if (index == 5) RefreshAnnouncements();
        if (fade) UiSkin::EndFade(tabMain, 280);
    }

    void MainScreen::OnNavClick(Object^ sender, EventArgs^ e)
    {
        for (int i = 0; i < navButtons->Count; i++)
        {
            if (Object::ReferenceEquals(navButtons[i], sender))
            {
                SetActiveNav(i);
                return;
            }
        }
    }

    void MainScreen::ToggleDevMode()
    {
        AppState::devMode = !AppState::devMode;
        panelStatus->Visible = AppState::devMode && chkShowStatusBar->Checked;
        // Haritada algoritma görünümü (Dijkstra / A*, gezilen düğümler) yalnızca geliştiriciye
        safe_cast<MapCanvas^>(mapCanvas)->DeveloperView = AppState::devMode;
        if (AppState::adminToolsCard != nullptr)
        {
            cardDsDemo->Visible = AppState::devMode;
            AppState::adminToolsCard->Visible = !AppState::devMode;
        }
        OnRouteInputChanged(nullptr, nullptr);
        if (AppState::devMode)
        {
            SetActiveNav(4);
            ShowToast(L"Geli\u015ftirici modu a\u00e7\u0131k \u00b7 kapatmak i\u00e7in Ctrl+Shift+D", false);
        }
        else
        {
            if (tabMain->SelectedIndex == 4 && !AppState::isAdmin) SetActiveNav(0);
            ShowToast(L"Geli\u015ftirici modu kapand\u0131", false);
        }
    }

    void MainScreen::OnLogoClick(Object^ sender, EventArgs^ e)
    {
        DateTime now = DateTime::Now;
        if (AppState::logoClicks == 0 || now.Subtract(AppState::logoFirstClick).TotalSeconds > 3.0)
        {
            AppState::logoClicks = 0;
            AppState::logoFirstClick = now;
        }
        AppState::logoClicks++;
        if (AppState::logoClicks >= 5)
        {
            AppState::logoClicks = 0;
            ToggleDevMode();
        }
        else if (tabMain->SelectedIndex != 4) SetActiveNav(0);
    }

    void MainScreen::OnFormKeyDown(Object^ sender, KeyEventArgs^ e)
    {
        if (e->Control && e->Shift && e->KeyCode == Keys::D)
        {
            ToggleDevMode();
            e->Handled = true;
            e->SuppressKeyPress = true;
        }
        else if (e->KeyCode == Keys::Escape) HideSuggestions();
    }

    void MainScreen::SetStatus(String^ text)
    {
        lblStatus->Text = text;
    }

    void MainScreen::Measure(String^ key, String^ text)
    {
        Dictionary<String^, String^>^ m = AppState::measured;
        m[key] = text;
        SetStatus(String::Format(L"{0} \u00b7 {1}", key->ToUpperInvariant(), text));
        if (AppState::devMode && tabMain->SelectedIndex == 4) RefreshDevTable();
    }

    void MainScreen::AddNotification(String^ text)
    {
        String^ line = String::Format(L"{0:HH:mm}  {1}", DateTime::Now, text);
        AppState::notifications->Insert(0, line);
        while (AppState::notifications->Count > 20) AppState::notifications->RemoveAt(AppState::notifications->Count - 1);
        AppState::unread++;
        btnNotifications->Invalidate();
    }

    void MainScreen::ShowToast(String^ text, bool withUndo)
    {
        if (withUndo) UiFx::Toast(this, text, L"Geri Al", gcnew EventHandler(this, &MainScreen::OnUndo));
        else UiFx::Toast(this, text, nullptr, nullptr);
    }

    void MainScreen::OnNotificationsClick(Object^ sender, EventArgs^ e)
    {
        // Yuvarlak bildirim kutusu: her bildirim simgeli bir kart (UiWidgets.h · NotifView)
        HideSuggestions();
        AppState::unread = 0;
        btnNotifications->Invalidate();
        NotifView::ShowPopup(btnNotifications, AppState::notifications);
    }

    void MainScreen::OnFormShown(Object^ sender, EventArgs^ e)
    {
        if (!AppState::userReady)
            SetCurrentUser(L"Eyl\u00fcl U\u00e7ar", L"eylul.ucar@" + AccountRules::GetDomain(), L"Bilgisayar M\u00fchendisli\u011fi", false);
        Cue(txtGlobalSearch, L"Ara: masa, derslik, e\u015fya\u2026");
        Cue(txtOfferItem, L"\u00d6rnek: Kitap");
        Cue(txtWantItem, L"\u00d6rnek: Suluk");
        String^ deskCue = L"KUT-D01";
        if (!AppState::demoMode)
        {
            deskCue = L"Masa kodu";
            for (size_t i = 0; i < g_spots->size(); i++)
                if ((*g_spots)[i].type == SmartCampus::FacilityType::LIBRARY_DESK) { deskCue = ToNet((*g_spots)[i].facilityId); break; }
        }
        Cue(txtGhostCode, deskCue);
        RefreshStats();
        RefreshStudyRoom();
        RefreshAnnouncements();
        {
            List<String^>^ ann = CampusNotes::LoadAnnouncements();
            if (ann->Count > 0) AddNotification(L"Duyuru: " + CampusNotes::TextOf(ann[0]));
        }
        if (AppState::myItemId >= 0 && AppState::barterStep == 0) RunBarterSearch(false);   // kayıtlı ilan
        AppState::clock->Start();
        AddNotification(L"Ho\u015f geldin! Check-in s\u00fcresinde yap\u0131lmazsa yer s\u0131radaki ki\u015fiye ge\u00e7er.");
        if (!AppState::isGuest && AppState::demoMode)
            AddNotification(L"\u0130pucu: Takas sekmesinde Kitap verip Suluk istersen 3'l\u00fc zincir hemen kapan\u0131r.");
        if (AppState::isAdmin)
        {
            SetActiveNav(4);   // yönetici girişinde doğrudan Yönetim paneli
            AddNotification(L"Kurum y\u00f6neticisi olarak giri\u015f yapt\u0131n: Y\u00f6netim paneli a\u00e7\u0131ld\u0131.");
        }
    }

    void MainScreen::OnClockTick(Object^ sender, EventArgs^ e)
    {
        AppState::clockTicks++;

        // Otomatik kayıt: dakikada bir (kapanışta da kaydedilir)
        if (AppState::clockTicks % 60 == 0) SaveAllData();

        // Canlı doluluk: 5 saniyede bir rezervasyonlardan yeniden hesaplanır (ComputeOccupancy)
        if (AppState::clockTicks % 5 == 0) RefreshStats();
        if (AppState::clockTicks % 15 == 0) RefreshStudyRoom();
        if (AppState::clockTicks % 60 == 0 && AppState::hoursCard != nullptr) AppState::hoursCard->Invalidate();

        // Takas ilanı bekliyorsa zincir 20 saniyede bir kendiliğinden aranır
        if (AppState::clockTicks % 20 == 0 && AppState::myItemId >= 0 && AppState::barterStep == 0) RunBarterSearch(false);

        ProcessGhosts();
        CheckReminders();
        RefreshActiveCard();
        if (AppState::clockTicks % 30 == 0) RefreshUpcoming();

        // Geri sayımlar
        int qrId = AppState::qrId;
        SmartCampus::Reservation* r = qrId > 0 ? g_resTree->search(qrId) : nullptr;
        if (r != nullptr && r->status == SmartCampus::ReservationStatus::PENDING_CHECKIN && ResDay(r->reservationId).Equals(DateTime::Today))
        {
            DateTime deadline = DateTime::Today.AddMinutes(r->startTimeMinutes + AccountRules::GetSettingInt(L"checkinLimit", 15));
            lblCheckInCountdown->Text = L"Check-in s\u00fcresi\r\n" + Countdown(deadline.Subtract(DateTime::Now).TotalSeconds);
        }
        if (AppState::barterStep == 1)
            lblDeadline->Text = L"Son b\u0131rakma: " + Countdown(AppState::barterDeadline.Subtract(DateTime::Now).TotalSeconds);
        if (AppState::ghostActive)
            lblGhostInfo->Text = String::Format(L"{0} i\u00e7in {1} kald\u0131. Sahibi gelmezse yer bo\u015fa \u00e7\u0131kar.",
                AppState::ghostCode, Countdown(AppState::ghostDeadline.Subtract(DateTime::Now).TotalSeconds));
    }

    // GhostBuster: süresi dolan check-in ve ihbarları işle (Min-Heap)
    void MainScreen::ProcessGhosts()
    {
        g_ghost->setCurrentDay((int)DateTime::Today.DayOfWeek);   // yoğun saat kuralı için
        std::vector<std::string> logs = g_ghost->processExpiredTimers(NowMinutes(), *g_resTree, *g_users, *g_waitlists);
        if (logs.empty()) return;

        // Bekleme listesinden yer devri: yeni açılan rezervasyonlar
        std::vector<int> handed = g_ghost->takeHandoffs();
        for (size_t i = 0; i < handed.size(); i++)
        {
            int hid = handed[i];
            Dictionary<int, DateTime>^ days = AppState::resDay;
            days[hid] = DateTime::Today;
            Dictionary<int, String^>^ purposes = AppState::resPurpose;
            purposes[hid] = L"Bekleme listesinden";
            SmartCampus::Reservation* h = g_resTree->search(hid);
            if (h != nullptr && h->userId == *g_userId)
            {
                g_selfResIds->push_back(hid);
                String^ place = NiceName(ToNet(h->facilityId));
                ShowToast(String::Format(L"S\u0131ra sana geldi! {0} {1}\u2013{2} art\u0131k senin. {3} dk i\u00e7inde check-in yap.",
                    place, Clock(h->startTimeMinutes), Clock(h->endTimeMinutes), g_ghost->getCheckInLimit()), false);
                AddNotification(String::Format(L"Bekleme listesinden {0} sana devredildi.", place));
            }
        }

        Measure(L"heap", String::Format(L"{0} saya\u00e7 doldu \u00b7 {1} izleniyor", (int)logs.size(), g_ghost->getWatchedCount()));
        bool mine = false;
        for (size_t i = 0; i < g_selfResIds->size(); i++)
        {
            SmartCampus::Reservation* r = g_resTree->search((*g_selfResIds)[i]);
            if (r != nullptr && r->status == SmartCampus::ReservationStatus::CANCELLED_NOSHOW && !AppState::remindedEnd->ContainsKey(-r->reservationId))
            {
                Dictionary<int, bool>^ shown = AppState::remindedEnd;
                shown[-r->reservationId] = true;
                mine = true;
            }
        }
        if (mine)
        {
            ShowToast(String::Format(L"Check-in yap\u0131lmad\u0131\u011f\u0131 i\u00e7in rezervasyonun d\u00fc\u015ft\u00fc (g\u00fcven puan\u0131 \u2212{0}).", g_ghost->getPenaltyPoints()), false);
            AddNotification(L"Rezervasyonun check-in yap\u0131lmad\u0131\u011f\u0131 i\u00e7in d\u00fc\u015ft\u00fc.");
            if (!(*g_users)[*g_userId].canMakePriorityReservation())
                AddNotification(L"G\u00fcven puan\u0131n 40'\u0131n alt\u0131na d\u00fc\u015ft\u00fc: hafta i\u00e7i 12:00\u201317:00 aras\u0131 rezervasyon kapal\u0131. Her check-in +5 puan.");
        }
        if (AppState::ghostActive)
        {
            int ghostId = AppState::ghostResId;
            SmartCampus::Reservation* g = g_resTree->search(ghostId);
            if (g == nullptr || g->status == SmartCampus::ReservationStatus::CANCELLED_NOSHOW)
            {
                AppState::ghostActive = false;
                lblGhostInfo->Text = String::Format(L"{0} art\u0131k bo\u015f! Rezerve etmek i\u00e7in Yeni rezervasyon > K\u00fct\u00fcphane masas\u0131.", AppState::ghostCode);
                ShowToast(String::Format(L"\u0130hbar etti\u011fin {0} bo\u015fa \u00e7\u0131kt\u0131.", AppState::ghostCode), false);
                AddNotification(String::Format(L"{0} sahibi gelmedi, yer bo\u015fa \u00e7\u0131kt\u0131.", AppState::ghostCode));
            }
        }
        for (size_t i = 0; i < logs.size(); i++)
            if (!mine) AddNotification(L"Kamp\u00fcs: bir rezervasyon s\u00fcresinde onaylanmad\u0131 ve bo\u015fa \u00e7\u0131kt\u0131.");
        RefreshMyReservations();
        RefreshTrust();
        RefreshUserUi();
    }

    void MainScreen::CheckReminders()
    {
        int now = NowMinutes();
        std::vector<SmartCampus::Reservation> all = g_resTree->getInOrderList();
        for (size_t i = 0; i < all.size(); i++)
        {
            const SmartCampus::Reservation& r = all[i];
            if (r.userId != *g_userId || !ResDay(r.reservationId).Equals(DateTime::Today)) continue;
            int id = r.reservationId;
            int toStart = r.startTimeMinutes - now;
            int toEnd = r.endTimeMinutes - now;
            if (r.status == SmartCampus::ReservationStatus::PENDING_CHECKIN &&
                toStart >= 0 && toStart <= 10 && !AppState::remindedStart->ContainsKey(id))
            {
                Dictionary<int, bool>^ d = AppState::remindedStart;
                d[id] = true;
                AddNotification(String::Format(L"{0} {1}'de ba\u015fl\u0131yor. Check-in yapmay\u0131 unutma.", NiceName(ToNet(r.facilityId)), Clock(r.startTimeMinutes)));
            }
            if (r.status == SmartCampus::ReservationStatus::ACTIVE &&
                toEnd >= 0 && toEnd <= 10 && !AppState::remindedEnd->ContainsKey(id))
            {
                Dictionary<int, bool>^ d = AppState::remindedEnd;
                d[id] = true;
                AddNotification(String::Format(L"{0} i\u00e7in 10 dk kald\u0131. S\u0131ra yoksa +30 dk uzatabilirsin.", NiceName(ToNet(r.facilityId))));
            }
        }
    }

    // =================================================================
    //  KULLANICI, PROFİL, ERİŞİLEBİLİRLİK
    // =================================================================
    void MainScreen::RefreshUserUi()
    {
        String^ first = AppState::userName->Split(gcnew cli::array<wchar_t> { L' ' })[0];
        int h = DateTime::Now.Hour;
        String^ hello;
        if (h < 12) hello = L"G\u00fcnayd\u0131n";
        else if (h < 18) hello = L"Merhaba";
        else hello = L"\u0130yi ak\u015famlar";
        if (AppState::isAdmin)
            lblGreeting->Text = String::Format(L"{0} {1}, kamp\u00fcs\u00fc buradan y\u00f6netebilirsin.", hello, first);
        else if (AppState::isGuest)
            lblGreeting->Text = String::Format(L"{0} {1}, kamp\u00fcse ho\u015f geldin!", hello, first);
        else
            lblGreeting->Text = String::Format(L"{0} {1}, bug\u00fcn nerede \u00e7al\u0131\u015fmak istersin?", hello, first);

        int trust = (*g_users)[*g_userId].trustScore;
        lblUserSummary->Text = AppState::userName;
        if (AppState::isAdmin) lblUserTrust->Text = L"Kurum y\u00f6neticisi";
        else if (AppState::isGuest) lblUserTrust->Text = String::Format(L"Misafir \u00b7 G\u00fcven {0}", trust);
        else lblUserTrust->Text = String::Format(L"\u00d6\u011frenci \u00b7 G\u00fcven {0}", trust);

        // Misafir: takas yok, derslik/otopark kilitli
        btnNavBarter->Visible = !AppState::isGuest;
        LayoutTopBar();   // menü düğmeleri yan yana; sığmazsa arama kutusu daralır

        RefreshAvatar();
        ApplyUserTheme();
        RefreshStats();
        RefreshUpcoming();
        RefreshActiveCard();
        RefreshMyReservations();
        RefreshWaitlist();
        RefreshTrust();
        RefreshBarter();
        RefreshMarket();
    }

    static String^ PhotoPath()
    {
        String^ dir = System::IO::Path::Combine(AccountRules::DataDir(), L"photos");
        String^ key = Key(AppState::userEmail);
        if (key->Length == 0) key = L"demo";
        key = key->Replace(L"@", L"_")->Replace(L".", L"_");
        return System::IO::Path::Combine(dir, key + L".png");
    }

    // Her kullanıcının rengi ayrı saklanır: settings.txt -> tema_<e-posta>=0D766C
    static String^ ThemeKey()
    {
        String^ key = Key(AppState::userEmail);
        if (key->Length == 0) key = L"demo";
        return L"tema_" + key->Replace(L"@", L"_")->Replace(L".", L"_")->Replace(L" ", L"_");
    }

    // Tasarımdaki renkler temaya çevrildiği için karşılaştırma da temaya çevrilmiş renkle yapılır
    static bool SameRgb(Color c, int r, int g, int b)
    {
        return c.A == 255 && UiTheme::Same(c, r, g, b);
    }

    // Tasarımcıdaki renklere bakarak vurgu rengini taşıyan kontrolleri bir kez bulur:
    //   1 = ana düğme zemini (turkuaz), 2 = açık vurgu zemini, 4 = vurgu yazısı, 8 = avatar
    static void CollectThemeRoles(Control^ parent, Dictionary<Control^, int>^ roles)
    {
        for each (Control^ c in parent->Controls)
        {
            int role = 0;
            String^ n = c->Name;
            if (n == nullptr) n = L"";
            if (dynamic_cast<ButtonBase^>(c) != nullptr && SameRgb(c->BackColor, 13, 118, 108)) role |= 1;
            if (SameRgb(c->BackColor, 237, 233, 254)) role |= 2;
            bool cardValue = n->StartsWith(L"lbl") && n->EndsWith(L"Value") && !String::Equals(n, L"lblCheckInPinValue");
            if (SameRgb(c->ForeColor, 92, 78, 200) && !cardValue) role |= 4;
            if (SameRgb(c->ForeColor, 13, 118, 108) && (String::Equals(n, L"lblAppLogo") || String::Equals(n, L"lblRouteResult") ||
                String::Equals(n, L"lblPin") || String::Equals(n, L"lblCheckInPinValue"))) role |= 4;
            if (String::Equals(n, L"picTopAvatar")) role |= 8;
            if (role != 0) roles[c] = role;
            CollectThemeRoles(c, roles);
        }
    }

    // Seçilen renk: düğmeler, vurgu yazıları, menü, tablolar, avatar zemini, bantlar
    void MainScreen::ApplyTheme(System::Drawing::Color accent)
    {
        if (AppState::themeRoles == nullptr)
        {
            AppState::themeRoles = gcnew Dictionary<Control^, int>();
            CollectThemeRoles(this, AppState::themeRoles);
        }
        AppState::accent = accent;
        UiStyle::SetAccent(accent);   // menüler ve pencereler de bu renge döner
        if (AppState::profileMenu != nullptr)
        {
            for each (ToolStripItem^ x in AppState::profileMenu->Items)
                if (Is(x->Tag, L"themes")) x->Image = UiStyle::IconBitmap((wchar_t)0xE790, L"R", accent, AccentTint(accent, 0.86f));
        }
        Color navy = UiTheme::Argb(24, 39, 71);
        Color tint = AccentTint(accent, 0.88f);
        Color text = AccentText(accent);
        for each (KeyValuePair<Control^, int> kv in AppState::themeRoles)
        {
            Control^ c = kv.Key;
            int role = kv.Value;
            if ((role & 1) != 0) c->BackColor = accent;
            if ((role & 2) != 0) c->BackColor = tint;
            if ((role & 8) != 0) c->BackColor = accent;
            if ((role & 4) != 0)
            {
                c->ForeColor = text;
                if (AppState::baseColors->ContainsKey(c)) AppState::baseColors[c] = text;
            }
            ButtonBase^ b = dynamic_cast<ButtonBase^>(c);
            if (b != nullptr && b->FlatStyle == FlatStyle::Flat && (role & 3) != 0)
            {
                b->FlatAppearance->MouseOverBackColor = UiFx::Mix(c->BackColor, navy, 0.07f);
                b->FlatAppearance->MouseDownBackColor = UiFx::Mix(c->BackColor, navy, 0.15f);
            }
            c->Invalidate();
        }
        cli::array<DataGridView^>^ grids = gcnew cli::array<DataGridView^> { dgvListings, dgvMyReservations, dgvBigO };
        for each (DataGridView^ g in grids)
        {
            g->DefaultCellStyle->SelectionBackColor = tint;
            g->GridColor = AccentTint(accent, 0.92f);
            g->Invalidate();
        }
        for (int i = 0; i < navButtons->Count; i++)
        {
            bool active = (i == tabMain->SelectedIndex);
            Button^ nb = navButtons[i];
            nb->BackColor = active ? tint : Color::White;
            nb->ForeColor = active ? text : UiTheme::Argb(90, 98, 130);
            nb->FlatAppearance->MouseOverBackColor = active ? AccentTint(accent, 0.82f) : AccentTint(accent, 0.95f);
        }
        RecolorChips();
        tabHome->Invalidate(true);
        tabReservations->Invalidate(true);
    }

    void MainScreen::ApplyUserTheme()
    {
        int v = 0x0D766C;   // turkuaz (varsayılan)
        int parsed = 0;
        String^ s = AccountRules::GetSetting(ThemeKey(), L"");
        if (s->Length == 6 && Int32::TryParse(s, System::Globalization::NumberStyles::HexNumber, nullptr, parsed)) v = parsed;
        ApplyTheme(FromHex(v));
    }

    // Seçili çip tema renginde, diğerleri beyaz
    void MainScreen::RecolorChips()
    {
        Color a = AppState::accent;
        cli::array<ButtonBase^>^ chips = gcnew cli::array<ButtonBase^> { rdoQuiet, rdoWhisper, rdoGroup, rdoResUpcoming, rdoResPast, chkResOutlet, chkResWindow };
        for each (ButtonBase^ b in chips)
        {
            bool on = false;
            RadioButton^ rb = dynamic_cast<RadioButton^>(b);
            CheckBox^ cb = dynamic_cast<CheckBox^>(b);
            if (rb != nullptr) on = rb->Checked;
            if (cb != nullptr) on = cb->Checked;
            b->BackColor = on ? a : Color::White;
            b->ForeColor = on ? Color::White : AccentText(a);
            b->FlatAppearance->BorderSize = 1;
            b->FlatAppearance->BorderColor = on ? a : AccentTint(a, 0.7f);
            b->FlatAppearance->CheckedBackColor = a;
            b->FlatAppearance->MouseOverBackColor = on ? UiFx::Mix(a, UiTheme::Argb(24, 39, 71), 0.07f) : AccentTint(a, 0.92f);
        }
    }

    void MainScreen::OnChipToggle(Object^ sender, EventArgs^ e)
    {
        RecolorChips();
    }

    void MainScreen::RefreshAvatar()
    {
        AppState::avatar = nullptr;
        try
        {
            String^ p = PhotoPath();
            if (System::IO::File::Exists(p))
            {
                Image^ tmp = Image::FromFile(p);
                AppState::avatar = gcnew Bitmap(tmp);   // dosya kilitlenmesin diye kopya
                delete tmp;
            }
        }
        catch (Exception^) { AppState::avatar = nullptr; }
        picTopAvatar->Image = AppState::avatar;
        picTopAvatar->Invalidate();
    }

    void MainScreen::OnProfileClick(Object^ sender, EventArgs^ e)
    {
        Control^ c = safe_cast<Control^>(sender);
        // Seçili temanın yanında tik
        String^ cur = AccountRules::GetSetting(ThemeKey(), L"");
        if (cur->Length == 0) cur = String::Format(L"{0:X6}", AppState::accent.ToArgb() & 0xFFFFFF);
        for each (ToolStripItem^ x in AppState::profileMenu->Items)
        {
            ToolStripMenuItem^ mi = dynamic_cast<ToolStripMenuItem^>(x);
            if (mi == nullptr || !mi->HasDropDownItems) continue;
            for each (ToolStripItem^ y in mi->DropDownItems)
            {
                ToolStripMenuItem^ t = dynamic_cast<ToolStripMenuItem^>(y);
                if (t == nullptr) continue;
                String^ tag = dynamic_cast<String^>(t->Tag);
                if (tag != nullptr) t->Checked = tag->EndsWith(cur, StringComparison::OrdinalIgnoreCase);
            }
        }
        AppState::profileMenu->Show(c, Point(0, c->Height + 6));
    }

    // Masaüstüne "Kampüs Ağı" kısayolu (Windows Script Host ile)
    static bool CreateDesktopShortcut(String^% error)
    {
        try
        {
            Type^ shellType = Type::GetTypeFromProgID(L"WScript.Shell");
            if (shellType == nullptr) { error = L"Windows Script Host bulunamad\u0131."; return false; }
            Object^ shell = Activator::CreateInstance(shellType);
            String^ desktop = Environment::GetFolderPath(Environment::SpecialFolder::DesktopDirectory);
            String^ link = System::IO::Path::Combine(desktop, L"Kamp\u00fcs A\u011f\u0131.lnk");
            Object^ sc = shellType->InvokeMember(L"CreateShortcut", System::Reflection::BindingFlags::InvokeMethod, nullptr, shell,
                gcnew cli::array<Object^> { link });
            Type^ st = sc->GetType();
            String^ exe = Application::ExecutablePath;
            st->InvokeMember(L"TargetPath", System::Reflection::BindingFlags::SetProperty, nullptr, sc, gcnew cli::array<Object^> { exe });
            st->InvokeMember(L"WorkingDirectory", System::Reflection::BindingFlags::SetProperty, nullptr, sc,
                gcnew cli::array<Object^> { Environment::CurrentDirectory });
            st->InvokeMember(L"IconLocation", System::Reflection::BindingFlags::SetProperty, nullptr, sc, gcnew cli::array<Object^> { exe + L",0" });
            st->InvokeMember(L"Description", System::Reflection::BindingFlags::SetProperty, nullptr, sc,
                gcnew cli::array<Object^> { L"Kamp\u00fcs A\u011f\u0131 - rezervasyon, harita ve takas" });
            st->InvokeMember(L"Save", System::Reflection::BindingFlags::InvokeMethod, nullptr, sc, nullptr);
            return true;
        }
        catch (Exception^ ex)
        {
            error = ex->Message;
            return false;
        }
    }

    void MainScreen::OnProfileMenuItem(Object^ sender, EventArgs^ e)
    {
        ToolStripMenuItem^ it = safe_cast<ToolStripMenuItem^>(sender);
        String^ tag = dynamic_cast<String^>(it->Tag);
        if (tag != nullptr && tag->StartsWith(L"theme:"))
        {
            String^ hex = tag->Substring(6);
            int v = 0;
            if (Int32::TryParse(hex, System::Globalization::NumberStyles::HexNumber, nullptr, v))
            {
                AccountRules::SetSetting(ThemeKey(), hex);
                ApplyTheme(FromHex(v));
                ShowToast(L"Tema: " + it->Text + L". Profil rengin de bu oldu.", false);
            }
            return;
        }
        if (Is(it->Tag, L"shortcut"))
        {
            String^ err = nullptr;
            if (CreateDesktopShortcut(err))
                UiDialogs::Show(this, L"Masa\u00fcst\u00fc k\u0131sayolu", L"Masa\u00fcst\u00fcne \"Kamp\u00fcs A\u011f\u0131\" k\u0131sayolu eklendi. Art\u0131k uygulamay\u0131 Visual Studio "
                    L"a\u00e7madan, k\u0131sayola \u00e7ift t\u0131klayarak a\u00e7abilirsin.", 1);
            else UiDialogs::Show(this, L"Masa\u00fcst\u00fc k\u0131sayolu", L"K\u0131sayol olu\u015fturulamad\u0131: " + err, 3);
            return;
        }
        if (Is(it->Tag, L"photo"))
        {
            OpenFileDialog^ dlg = gcnew OpenFileDialog();
            dlg->Title = L"Profil foto\u011fraf\u0131 se\u00e7";
            dlg->Filter = L"Resimler|*.png;*.jpg;*.jpeg;*.bmp";
            if (dlg->ShowDialog(this) == System::Windows::Forms::DialogResult::OK)
            {
                try
                {
                    Image^ src = Image::FromFile(dlg->FileName);
                    int side = Math::Min(src->Width, src->Height);
                    Bitmap^ bmp = gcnew Bitmap(256, 256);
                    Graphics^ g = Graphics::FromImage(bmp);
                    g->InterpolationMode = InterpolationMode::HighQualityBicubic;
                    g->DrawImage(src, Rectangle(0, 0, 256, 256),
                        Rectangle((src->Width - side) / 2, (src->Height - side) / 2, side, side), GraphicsUnit::Pixel);
                    delete g;
                    delete src;
                    String^ p = PhotoPath();
                    System::IO::Directory::CreateDirectory(System::IO::Path::GetDirectoryName(p));
                    bmp->Save(p, System::Drawing::Imaging::ImageFormat::Png);
                    delete bmp;
                    RefreshAvatar();
                    ShowToast(L"Profil foto\u011fraf\u0131n g\u00fcncellendi.", false);
                }
                catch (Exception^ ex)
                {
                    ShowToast(L"Foto\u011fraf y\u00fcklenemedi: " + ex->Message, false);
                }
            }
            delete dlg;
        }
        else if (Is(it->Tag, L"nophoto"))
        {
            try { if (System::IO::File::Exists(PhotoPath())) System::IO::File::Delete(PhotoPath()); }
            catch (Exception^) {}
            RefreshAvatar();
        }
        else if (Is(it->Tag, L"contrast"))
        {
            AppState::highContrast = it->Checked;
            ApplyAccessibility();
        }
        else if (Is(it->Tag, L"bigtext"))
        {
            AppState::largeText = it->Checked;
            ApplyAccessibility();
        }
        else if (Is(it->Tag, L"logout"))
        {
            this->Close();
        }
    }

    static void ApplyA11y(Control^ parent, bool contrast, bool big)
    {
        for each (Control^ c in parent->Controls)
        {
            if (dynamic_cast<Label^>(c) != nullptr || dynamic_cast<CheckBox^>(c) != nullptr)
            {
                Dictionary<Control^, Color>^ bc = AppState::baseColors;
                if (!bc->ContainsKey(c)) bc->Add(c, c->ForeColor);
                Color orig = bc[c];
                bool grayish = orig.R < 150 && orig.G < 150 && orig.B > 110 && orig.B < 175;
                c->ForeColor = (contrast && grayish) ? UiTheme::Argb(24, 39, 71) : orig;
            }
            if (dynamic_cast<Label^>(c) != nullptr || dynamic_cast<ButtonBase^>(c) != nullptr ||
                dynamic_cast<TextBox^>(c) != nullptr || dynamic_cast<ComboBox^>(c) != nullptr)
            {
                Dictionary<Control^, System::Drawing::Font^>^ bf = AppState::baseFonts;
                if (!bf->ContainsKey(c)) bf->Add(c, c->Font);
                System::Drawing::Font^ f0 = bf[c];
                if (big) c->Font = gcnew System::Drawing::Font(f0->FontFamily, f0->Size + 1.0f, f0->Style);
                else c->Font = f0;
            }
            ApplyA11y(c, contrast, big);
        }
    }

    void MainScreen::ApplyAccessibility()
    {
        this->SuspendLayout();
        ApplyA11y(this, AppState::highContrast, AppState::largeText);
        this->ResumeLayout(true);
        ShowToast(L"G\u00f6r\u00fcn\u00fcm ayarlar\u0131 uyguland\u0131.", false);
    }

    // =================================================================
    //  ANA SAYFA
    // =================================================================
    // Ana sayfa doluluğu GERÇEK veriden:
    //   şu an süren rezervasyonlar (AVL ağacı) + alanların anlık doluluğu (currentOccupancy).
    // Sensör / turnike verisi geldiğinde yalnızca currentOccupancy güncellenir; bu fonksiyon değişmez.
    static void ComputeOccupancy()
    {
        int now = NowMinutes();
        SmartCampus::HashTable<std::string, int> active;   // alan -> şu an süren rezervasyon sayısı
        std::vector<SmartCampus::Reservation> all = g_resTree->getInOrderList();
        for (size_t i = 0; i < all.size(); i++)
        {
            const SmartCampus::Reservation& r = all[i];
            if (!IsOpen(r.status) || r.startTimeMinutes > now || r.endTimeMinutes <= now) continue;
            if (!ResDay(r.reservationId).Equals(DateTime::Today)) continue;
            active[r.facilityId]++;
        }

        for (int c = 0; c < 5; c++) { g_used[c] = 0; g_cap[c] = 0; }
        typedef SmartCampus::FacilityType FT;
        for (size_t i = 0; i < g_spots->size(); i++)
        {
            const SmartCampus::FacilityNode& f = (*g_spots)[i];
            int held = 0;
            SmartCampus::HashTable<std::string, int>::const_iterator it = active.find(f.facilityId);
            if (it != active.end()) held = it->second;
            switch (f.type)
            {
            case FT::BLOCK_CLASSROOM:   // birim: derslik (rezerve ya da %60 üstü doluysa dolu)
                g_cap[0] += 1;
                if (held > 0 || f.currentOccupancy * 10 >= f.capacity * 6) g_used[0] += 1;
                break;
            case FT::LIBRARY_DESK:      // birim: oturma yeri (rezerve masa / oda tamamen dolu)
                g_cap[1] += f.capacity;
                if (held > 0) g_used[1] += f.capacity;
                else g_used[1] += Math::Min(f.capacity, f.currentOccupancy);
                break;
            case FT::CAFETERIA:         // birim: kişi (her yemek rezervasyonu +1)
                g_cap[2] += f.capacity;
                g_used[2] += Math::Min(f.capacity, f.currentOccupancy + held);
                break;
            case FT::SPORTS_FIELD:      // birim: saha
                g_cap[3] += 1;
                if (held > 0) g_used[3] += 1;
                break;
            case FT::PARKING_LOT:       // birim: park yeri
                g_cap[4] += 1;
                if (held > 0 || f.currentOccupancy > 0) g_used[4] += 1;
                break;
            default:
                break;
            }
        }
        for (int c = 0; c < 5; c++) if (g_cap[c] <= 0) g_cap[c] = 1;   // sıfıra bölme olmasın
        g_used[5] = 10 - g_lockers->getAvailableLockerCount();          // akıllı dolaplar
        g_cap[5] = 10;
    }

    void MainScreen::RefreshStats()
    {
        bool exam = AccountRules::GetSettingBool(L"examWeek", false);
        ComputeOccupancy();
        for (int i = 0; i < 6; i++)
        {
            double pct = 100.0 * g_used[i] / g_cap[i];
            int empty = g_cap[i] - g_used[i];
            bool locked = AppState::isGuest && (i == 0 || i == 4 || i == 5 || (i == 1 && exam));
            String^ text;
            switch (i)
            {
            case 0: text = String::Format(L"{0} bo\u015f derslik", empty); break;
            case 1: text = String::Format(L"{0} bo\u015f masa", empty); break;
            case 2: text = String::Format(L"~{0} dk bekleme", (int)Math::Round(pct / 100.0 * 9.0)); break;
            case 3: text = String::Format(L"{0} saha bo\u015f", empty); break;
            case 4: text = String::Format(L"{0} yer bo\u015f", empty); break;
            default: text = String::Format(L"{0} bo\u015f g\u00f6z", empty); break;
            }
            if (locked)
            {
                if (i == 1) text = L"S\u0131nav haftas\u0131: \u00f6\u011frencilere";
                else text = L"\u00d6\u011frencilere \u00f6zel";
            }
            if (!g_hasCat[i])
            {
                text = L"Tan\u0131ml\u0131 de\u011fil";
                pct = 0;
                locked = true;
            }
            AppState::values[i]->Text = text;
            AppState::values[i]->ForeColor = locked ? UiTheme::Argb(140, 146, 170) : LevelText(pct);
            UiFx::SetRing(AppState::rings[i], pct, Level(pct), L"dolu", nullptr, locked);
        }
        lblGreetingSub->Text = String::Format(L"Canl\u0131 \u00b7 son g\u00fcncelleme {0:HH:mm:ss}", DateTime::Now);
    }

    void MainScreen::OnStatCardClick(Object^ sender, EventArgs^ e)
    {
        int idx = -1;
        Control^ c = dynamic_cast<Control^>(sender);
        if (c == nullptr || !AppState::cardOf->TryGetValue(c, idx)) return;
        bool exam = AccountRules::GetSettingBool(L"examWeek", false);
        if (AppState::isGuest && (idx == 0 || idx == 4 || idx == 5 || (idx == 1 && exam)))
        {
            ShowToast(L"Bu alan \u00f6\u011frencilere \u00f6zel.", false);
            return;
        }
        switch (idx)
        {
        case 0: cmbResType->SelectedIndex = 0; SetActiveNav(3); break;
        case 1: cmbResType->SelectedIndex = 1; SetActiveNav(3); break;
        case 2: cmbResType->SelectedIndex = 5; SetActiveNav(3); break;
        case 3: cmbResType->SelectedIndex = 3; SetActiveNav(3); break;
        case 4: cmbNearestType->SelectedIndex = 3; SetActiveNav(1); OnFindNearest(nullptr, nullptr); break;
        default: SetActiveNav(2); break;
        }
    }

    void MainScreen::RefreshActiveCard()
    {
        // En yakın açık rezervasyon (bugün ya da sonrası)
        std::vector<SmartCampus::Reservation> all = g_resTree->getInOrderList();
        int now = NowMinutes();
        long long best = 0;
        int bestId = -1;
        for (size_t i = 0; i < all.size(); i++)
        {
            const SmartCampus::Reservation& r = all[i];
            if (r.userId != *g_userId || !IsOpen(r.status)) continue;
            if (ResKey(r.reservationId, r.endTimeMinutes) < now) continue;
            long long k = ResKey(r.reservationId, r.startTimeMinutes);
            if (bestId < 0 || k < best) { best = k; bestId = r.reservationId; }
        }
        AppState::activeResId = bestId;
        if (bestId < 0)
        {
            lblActiveResInfo->Text = L"Aktif rezervasyonun yok.";
            lblCheckIn->Text = L"Ana sayfadaki \u00f6nerilerden yer ay\u0131rabilirsin.";
            lblCheckIn->ForeColor = UiTheme::Argb(90, 98, 130);
            btnCheckInNow->Enabled = false;
            btnCancelActive->Enabled = false;
            return;
        }
        SmartCampus::Reservation* r = g_resTree->search(bestId);
        DateTime day = ResDay(bestId);
        lblActiveResInfo->Text = String::Format(L"{0} \u00b7 {1} {2}\u2013{3}", NiceName(ToNet(r->facilityId)), DayText(day),
            Clock(r->startTimeMinutes), Clock(r->endTimeMinutes));
        btnCancelActive->Enabled = true;
        if (r->status == SmartCampus::ReservationStatus::ACTIVE)
        {
            lblCheckIn->Text = L"Check-in yap\u0131ld\u0131 \u2713 \u0130yi \u00e7al\u0131\u015fmalar!";
            lblCheckIn->ForeColor = UiTheme::Argb(13, 118, 108);
            btnCheckInNow->Enabled = false;
        }
        else if (!day.Equals(DateTime::Today))
        {
            lblCheckIn->Text = String::Format(L"Check-in {0} {1}'de a\u00e7\u0131l\u0131r.", DayText(day), Clock(r->startTimeMinutes - 15));
            lblCheckIn->ForeColor = UiTheme::Argb(90, 98, 130);
            btnCheckInNow->Enabled = false;
        }
        else
        {
            DateTime deadline = DateTime::Today.AddMinutes(r->startTimeMinutes + AccountRules::GetSettingInt(L"checkinLimit", 15));
            double left = deadline.Subtract(DateTime::Now).TotalSeconds;
            if (r->status == SmartCampus::ReservationStatus::GHOST_REPORTED)
                lblCheckIn->Text = L"Masan ihbar edildi! Hemen check-in yap.";
            else
                lblCheckIn->Text = L"Check-in i\u00e7in " + Countdown(left) + L" kald\u0131";
            lblCheckIn->ForeColor = UiTheme::Argb(201, 79, 42);
            btnCheckInNow->Enabled = true;
        }
    }

    void MainScreen::OnCheckInNow(Object^ sender, EventArgs^ e)
    {
        if (AppState::activeResId > 0) DoCheckIn(AppState::activeResId);
    }

    void MainScreen::OnCancelActive(Object^ sender, EventArgs^ e)
    {
        if (AppState::activeResId > 0) DoCancel(AppState::activeResId);
    }

    void MainScreen::OnShowPins(Object^ sender, EventArgs^ e)
    {
        SetActiveNav(2);
    }

    // =================================================================
    //  REZERVASYON ÇEKİRDEĞİ (AVL + Stack + Queue + Min-Heap)
    // =================================================================
    int MainScreen::CreateReservation(String^ facilityId, DateTime day, int startMin, int endMin, String^ purpose)
    {
        std::string fac = ToStd(facilityId);
        SmartCampus::FacilityNode* spot = FindSpot(fac);
        if (spot == nullptr) return -1;
        SmartCampus::User& u = (*g_users)[*g_userId];

        if (AppState::isGuest && !GuestAllowedType(spot->type))
        {
            ShowToast(L"Misafir hesaplar\u0131 derslik ve otopark ay\u0131ramaz.", false);
            return -1;
        }
        int maxRes = AccountRules::GetSettingInt(L"maxRes", 2);
        if (CountOpen(*g_userId) >= maxRes)
        {
            ShowToast(String::Format(L"En fazla {0} aktif rezervasyonun olabilir. \u00d6nce birini kullan ya da iptal et.", maxRes), false);
            return -1;
        }
        // Yoğun saat kuralı (çekirdek: User::canBookAt): puan 40 altıysa hafta içi 12:00–17:00 kapalı
        if (!u.canBookAt(startMin, endMin, (int)day.DayOfWeek))
        {
            ShowToast(String::Format(L"G\u00fcven puan\u0131n {0}: 40'\u0131n alt\u0131nda oldu\u011fu i\u00e7in hafta i\u00e7i 12:00\u201317:00 aras\u0131 kapal\u0131. "
                L"Sabah ya da ak\u015fam saatlerini dene; her check-in +5 puan.", u.trustScore), false);
            return -1;
        }

        // Çakışma kontrolü (aynı gün)
        std::vector<SmartCampus::Reservation> all = g_resTree->getInOrderList();
        int sameSlot = 0;
        for (size_t i = 0; i < all.size(); i++)
        {
            const SmartCampus::Reservation& r = all[i];
            if (!IsOpen(r.status) || !ResDay(r.reservationId).Date.Equals(day.Date)) continue;
            if (!r.overlapsWith(startMin, endMin)) continue;
            if (r.userId == *g_userId)
            {
                ShowToast(String::Format(L"Bu saatte zaten rezervasyonun var: {0} {1}\u2013{2}",
                    NiceName(ToNet(r.facilityId)), Clock(r.startTimeMinutes), Clock(r.endTimeMinutes)), false);
                return -1;
            }
            if (r.facilityId == fac) sameSlot++;
        }
        int slotCap = spot->type == SmartCampus::FacilityType::CAFETERIA ? spot->capacity : 1;
        if (sameSlot >= slotCap) return -2;

        int id = AddReservation(*g_userId, fac, day, startMin, endMin, SmartCampus::ReservationStatus::PENDING_CHECKIN, purpose, true);
        Measure(L"avl", String::Format(L"ekleme \u00b7 {0} kay\u0131t \u00b7 {1} kar\u015f\u0131la\u015ft\u0131rma \u00b7 y\u00fckseklik {2}",
            g_resTree->size(), g_resTree->getLastOpComparisons(), g_resTree->height()));
        g_undo->push(SmartCampus::UserAction(SmartCampus::ActionType::CREATE_RESERVATION, id, fac, "Rezervasyon")); 
        /*Rezervasyon yapılınca 
        "rezervasyon oluşturdum" kaydı yığına
        push edilir.
         */
        u.activeReservationCount++;

        String^ when = String::Format(L"{0} {1}\u2013{2}", DayText(day), Clock(startMin), Clock(endMin));
        ShowToast(String::Format(L"{0} \u00b7 {1} ayr\u0131ld\u0131. Check-in {2} dk i\u00e7inde.", NiceName(facilityId), when,
            AccountRules::GetSettingInt(L"checkinLimit", 15)), true);
        AddNotification(String::Format(L"{0} \u00b7 {1} rezervasyonun olu\u015fturuldu.", NiceName(facilityId), when));
        AppState::selectedResId = id;
        RefreshActiveCard();
        RefreshMyReservations();
        return id;
    }

    bool MainScreen::DoCheckIn(int id)
    {
        SmartCampus::Reservation* r = g_resTree->search(id);
        if (r == nullptr) return false;
        if (r->status != SmartCampus::ReservationStatus::PENDING_CHECKIN && r->status != SmartCampus::ReservationStatus::GHOST_REPORTED)
        {
            ShowToast(L"Bu rezervasyon i\u00e7in check-in a\u00e7\u0131k de\u011fil.", false);
            return false;
        }
        DateTime day = ResDay(id);
        if (!day.Equals(DateTime::Today))
        {
            ShowToast(L"Check-in yaln\u0131zca rezervasyon g\u00fcn\u00fc yap\u0131labilir.", false);
            return false;
        }
        if (NowMinutes() < r->startTimeMinutes - 15)
        {
            ShowToast(String::Format(L"Check-in {0}'den itibaren a\u00e7\u0131l\u0131r.", Clock(r->startTimeMinutes - 15)), false);
            return false;
        }
        r->performCheckIn(*g_userId);
        if (r->status == SmartCampus::ReservationStatus::ACTIVE)
        {
            (*g_users)[*g_userId].rewardCheckIn();
            ShowToast(L"QR do\u011fruland\u0131, check-in tamam. \u0130yi \u00e7al\u0131\u015fmalar! G\u00fcven +5", false);
            AddNotification(String::Format(L"{0} check-in yap\u0131ld\u0131.", NiceName(ToNet(r->facilityId))));
            if (AppState::ghostActive && AppState::ghostResId == id) AppState::ghostActive = false;
        }
        RefreshActiveCard();
        RefreshMyReservations();
        RefreshTrust();
        RefreshUserUi();
        return true;
    }

    bool MainScreen::DoCancel(int id)
    {
        SmartCampus::Reservation* r = g_resTree->search(id);
        if (r == nullptr) return false;
        if (!IsOpen(r->status))
        {
            ShowToast(L"Bu rezervasyon zaten kapanm\u0131\u015f.", false);
            return false;
        }
        SmartCampus::Reservation copy = *r;
        g_cancelled->push_back(copy);
        g_resTree->remove(id);
        g_undo->push(SmartCampus::UserAction(SmartCampus::ActionType::CANCEL_RESERVATION, id, copy.facilityId, "Iptal"));
        Measure(L"stack", String::Format(L"push \u00b7 {0} i\u015flem geri al\u0131nabilir \u00b7 O(1)", g_undo->size()));
        SmartCampus::User& u = (*g_users)[*g_userId];
        if (u.activeReservationCount > 0) u.activeReservationCount--;

        String^ msg = String::Format(L"{0} rezervasyonun iptal edildi.", NiceName(ToNet(copy.facilityId)));
        // Bekleme listesindeki ilk kişiye devret (FIFO kuyruk)
        auto it = g_waitlists->find(copy.facilityId);
        if (it != g_waitlists->end() && !it->second.isEmpty() && it->second.front().userId != *g_userId)
        {
            SmartCampus::WaitlistEntry next = it->second.dequeue();
            msg = msg + String::Format(L" Yer s\u0131radaki {0} ki\u015fisine ge\u00e7ti.", ToNet(next.userName));
            Measure(L"queue", L"dequeue \u00b7 s\u0131radakine devredildi \u00b7 O(1)");
        }
        ShowToast(msg, true);
        AddNotification(msg);
        RefreshActiveCard();
        RefreshMyReservations();
        RefreshWaitlist();
        return true;
    }

    void MainScreen::OnUndo(Object^ sender, EventArgs^ e)
    {
        if (g_undo->isEmpty())
        {
            ShowToast(L"Geri al\u0131nacak i\u015flem yok.", false);
            return;
        }
        SmartCampus::UserAction a = g_undo->pop();
        String^ place = NiceName(ToNet(a.targetCode));
        String^ text = L"Son i\u015flem geri al\u0131nd\u0131.";
        if (a.type == SmartCampus::ActionType::CREATE_RESERVATION)
        {
            g_resTree->remove(a.targetId);
            text = String::Format(L"{0} rezervasyonu geri al\u0131nd\u0131.", place);
        }
        else if (a.type == SmartCampus::ActionType::CANCEL_RESERVATION)
        {
            for (size_t i = 0; i < g_cancelled->size(); i++)
            {
                if ((*g_cancelled)[i].reservationId == a.targetId)
                {
                    g_resTree->insert(a.targetId, (*g_cancelled)[i]);
                    g_cancelled->erase(g_cancelled->begin() + (std::ptrdiff_t)i);
                    break;
                }
            }
            text = String::Format(L"{0} iptali geri al\u0131nd\u0131; rezervasyonun yeniden aktif.", place);
        }
        else if (a.type == SmartCampus::ActionType::ADD_BARTER_ITEM)
        {
            text = L"Takas ilan\u0131 geri al\u0131namaz; yeni ilanla de\u011fi\u015ftirebilirsin.";
        }
        Measure(L"stack", String::Format(L"pop \u00b7 {0} i\u015flem kald\u0131 \u00b7 O(1)", g_undo->size()));
        ShowToast(text, false);
        RefreshActiveCard();
        RefreshMyReservations();
    }

    // =================================================================
    //  ARAMA (Trie ile anlık öneri)
    // =================================================================
    void MainScreen::HideSuggestions()
    {
        if (AppState::suggestHost != nullptr) AppState::suggestHost->Visible = false;
    }

    static bool SearchAllowed(String^ target)
    {
        if (!AppState::isGuest) return true;
        if (target->StartsWith(L"item:") || String::Equals(target, L"page:2")) return false;
        if (target->StartsWith(L"fac:"))
        {
            SmartCampus::FacilityNode* f = FindSpot(ToStd(target->Substring(4)));
            return f != nullptr && GuestAllowedType(f->type);
        }
        return true;
    }

    void MainScreen::OnSearchTextChanged(Object^ sender, EventArgs^ e)
    {
        String^ q = Key(txtGlobalSearch->Text);
        ListBox^ lb = AppState::suggestions;
        if (q->Length == 0)
        {
            HideSuggestions();
            return;
        }
        std::vector<std::string> words = g_trie->getAutocompleteSuggestions(ToStd(q), 16);
        int steps = g_trie->getLastOpSteps();
        lb->Items->Clear();
        AppState::suggestTargets->Clear();
        for (size_t i = 0; i < words.size() && lb->Items->Count < 7; i++)
        {
            std::vector<std::string> ids = g_trie->getLinkedIds(words[i]);
            for (size_t j = 0; j < ids.size() && lb->Items->Count < 7; j++)
            {
                int idx = std::atoi(ids[j].c_str());
                if (idx < 0 || idx >= AppState::searchTexts->Count) continue;
                String^ text = AppState::searchTexts[idx];
                String^ target = AppState::searchTargets[idx];
                if (lb->Items->Contains(text) || !SearchAllowed(target)) continue;
                lb->Items->Add(text);
                AppState::suggestTargets->Add(target);
            }
        }
        Measure(L"trie", String::Format(L"\"{0}\" \u00b7 L={1} \u00b7 {2} ad\u0131m \u00b7 {3} \u00f6neri", q, q->Length, steps, lb->Items->Count));
        if (lb->Items->Count == 0)
        {
            HideSuggestions();
            return;
        }
        // Kutunun yuvarlak çerçevesinin altında, arama düğmesiyle aynı genişlikte açılır
        Control^ field = UiSkin::FrameOf(txtGlobalSearch);
        if (field == nullptr) field = txtGlobalSearch;
        Point p = this->PointToClient(field->PointToScreen(Point(0, field->Height + 6)));
        int width = Math::Max(340, btnGlobalSearch->Right - field->Left);
        if (p.X + width > this->ClientSize.Width - 8) p.X = this->ClientSize.Width - 8 - width;
        AppState::suggestHost->ShowRows(p, width, lb->Items->Count);
    }

    void MainScreen::OnSearchKeyDown(Object^ sender, KeyEventArgs^ e)
    {
        ListBox^ lb = AppState::suggestions;
        if (e->KeyCode == Keys::Down && lb->Visible && lb->Items->Count > 0)
        {
            lb->Focus();
            lb->SelectedIndex = 0;
            e->Handled = true;
        }
        else if (e->KeyCode == Keys::Enter)
        {
            OnSearchClick(sender, e);
            e->Handled = true;
            e->SuppressKeyPress = true;
        }
    }

    void MainScreen::OnSearchClick(Object^ sender, EventArgs^ e)
    {
        ListBox^ lb = AppState::suggestions;
        if (lb->Items->Count > 0 && AppState::suggestTargets->Count > 0)
        {
            int i = lb->SelectedIndex >= 0 ? lb->SelectedIndex : 0;
            Navigate(AppState::suggestTargets[i]);
        }
        else if (Key(txtGlobalSearch->Text)->Length > 0)
            ShowToast(L"Sonu\u00e7 bulunamad\u0131. Masa kodu, alan ya da e\u015fya ad\u0131 dene.", false);
    }

    void MainScreen::OnSuggestionPicked(Object^ sender, EventArgs^ e)
    {
        ListBox^ lb = AppState::suggestions;
        int i = lb->SelectedIndex;
        if (i >= 0 && i < AppState::suggestTargets->Count) Navigate(AppState::suggestTargets[i]);
    }

    void MainScreen::OnSuggestionKeyDown(Object^ sender, KeyEventArgs^ e)
    {
        if (e->KeyCode == Keys::Enter) { OnSuggestionPicked(sender, e); e->Handled = true; }
        else if (e->KeyCode == Keys::Escape) { HideSuggestions(); txtGlobalSearch->Focus(); }
    }

    void MainScreen::Navigate(String^ target)
    {
        HideSuggestions();
        if (target->StartsWith(L"fac:"))
        {
            SmartCampus::FacilityNode* f = FindSpot(ToStd(target->Substring(4)));
            if (f != nullptr) cmbResType->SelectedIndex = TypeIndexOf(*f);
            AppState::pinnedSpot = target->Substring(4);    // Uygun Yer Bul önce bu yere / bu gruba bakar
            SetActiveNav(3);
            String^ what = NiceName(target->Substring(4));
            if (AppState::spotGroups->ContainsKey(AppState::pinnedSpot) && AppState::spotGroups[AppState::pinnedSpot]->Count > 1)
            {
                int dot = what->IndexOf(L" \u00b7 ");
                if (dot > 0) what = what->Substring(dot + 3);   // "ZBK-0-S001 · Sessiz masa" -> "Sessiz masa"
            }
            ShowToast(String::Format(L"{0} i\u00e7in saat se\u00e7ip Uygun Yer Bul'a bas.", what), false);
        }
        else if (target->StartsWith(L"place:"))
        {
            SetActiveNav(1);
            cmbEndNode->SelectedIndex = Convert::ToInt32(target->Substring(6));
        }
        else if (target->StartsWith(L"item:"))
        {
            SetActiveNav(2);
            txtWantItem->Text = target->Substring(5);
            txtOfferItem->Focus();
        }
        else if (target->StartsWith(L"page:"))
        {
            SetActiveNav(Convert::ToInt32(target->Substring(5)));
        }
        txtGlobalSearch->Text = L"";
    }

    // =================================================================
    //  HARİTA (kampüs grafı + Dijkstra / A*)
    // =================================================================
    // Açılır listedeki yer sırası -> graf düğümü
    static std::string PlaceNode(int index)
    {
        if (index >= 0 && index < AppState::placeIds->Count) return ToStd(AppState::placeIds[index]);
        return "";
    }

    static String^ StationName(const std::string& id)
    {
        CampusPoint^ p = AppState::config->Find(ToNet(id));
        if (p != nullptr && p->Name->Length > 0) return p->Name;
        return L"Ak\u0131ll\u0131 dolap";
    }

    // "En yakın" için aday düğümler: 0 Kütüphane, 1 Yemekhane, 2 Spor, 3 Otopark, 4 Dolap
    static std::vector<std::string> NearestCandidates(int type)
    {
        std::vector<std::string> out;
        cli::array<BuildingKind>^ cats = gcnew cli::array<BuildingKind> {
            BuildingKind::Library, BuildingKind::Cafeteria, BuildingKind::Sports, BuildingKind::Parking, BuildingKind::LockerHall };
        BuildingKind want = cats[Math::Max(0, Math::Min(4, type))];
        for each (CampusPoint^ p in AppState::config->Points)
        {
            bool ok = p->Kind == PointKind::Building && p->Category == want;
            if (type == 4 && p->Kind == PointKind::Locker) ok = true;
            if (ok) out.push_back(ToStd(p->Id));
        }
        return out;
    }

    // Haritadaki düğmeye göre Dijkstra ya da A* çalıştırır, sonucu haritaya çizer
    static SmartCampus::RouteResult DrawRoute(MapCanvas^ canvas, const std::string& from, const std::string& to, bool accessible)
    {
        SmartCampus::RouteResult r;
        if (canvas->UseAStar) r = g_campus->findShortestPathAStar(from, to, accessible);
        else r = g_campus->findShortestPath(from, to, accessible);
        List<String^>^ path = gcnew List<String^>();
        for (size_t i = 0; i < r.path.size(); i++) path->Add(ToNet(r.path[i]));
        List<String^>^ visited = gcnew List<String^>();
        for (size_t i = 0; i < r.visitedOrder.size(); i++) visited->Add(ToNet(r.visitedOrder[i]));
        String^ algo = L"Dijkstra";
        if (canvas->UseAStar) algo = L"A*";
        canvas->ShowRoute(path, visited, algo, r.visitedNodes, r.elapsedMicros, (float)r.totalDistance);
        return r;
    }

    void MainScreen::OnRouteInputChanged(Object^ sender, EventArgs^ e)
    {
        if (mapCanvas == nullptr || lblRouteResult == nullptr || g_campus == nullptr) return;
        MapCanvas^ canvas = safe_cast<MapCanvas^>(mapCanvas);
        int from = cmbStartNode->SelectedIndex;
        int to = cmbEndNode->SelectedIndex;
        if (from < 0 || to < 0) return;
        if (from == to)
        {
            canvas->ClearRoute();
            lblRouteResult->Text = L"Ayn\u0131 yer se\u00e7ili";
            return;
        }
        bool accessible = chkAccessibleRoute->Checked;
        SmartCampus::RouteResult r = DrawRoute(canvas, PlaceNode(from), PlaceNode(to), accessible);
        if (!r.found)
        {
            lblRouteResult->Text = L"Rota bulunamad\u0131";
            return;
        }
        double minutes = r.totalSeconds / 60.0;
        if (accessible) lblRouteResult->Text = String::Format(L"{0:0} m \u00b7 ~{1:0.0} dk \u00b7 engelsiz", r.totalDistance, minutes);
        else lblRouteResult->Text = String::Format(L"{0:0} m \u00b7 ~{1:0.0} dk", r.totalDistance, minutes);
        String^ key = L"dijkstra";
        if (canvas->UseAStar) key = L"astar";
        Measure(key, String::Format(L"harita \u00b7 {0} d\u00fc\u011f\u00fcm gezildi \u00b7 {1:0.0} \u00b5s", r.visitedNodes, r.elapsedMicros));
    }

    void MainScreen::OnStartRoute(Object^ sender, EventArgs^ e)
    {
        if (mapCanvas == nullptr) return;
        safe_cast<MapCanvas^>(mapCanvas)->StartWalk();
    }

    void MainScreen::OnFindNearest(Object^ sender, EventArgs^ e)
    {
        int t = Math::Max(0, cmbNearestType->SelectedIndex);   // 0 Kütüphane, 1 Yemekhane, 2 Spor, 3 Otopark, 4 Dolap
        int card = t + 1;                                       // ana sayfa kart numarası
        std::string from = PlaceNode(Math::Max(0, cmbStartNode->SelectedIndex));
        bool accessible = chkAccessibleRoute->Checked;

        // Adaylar (dolap için tüm istasyonlar). Tek Dijkstra (distancesFrom) ile en yakını seçilir.
        std::vector<std::string> cands = NearestCandidates(t);
        if (cands.empty())
        {
            lblNearestResult->Text = String::Format(L"Bu okulda {0} tan\u0131ml\u0131 de\u011fil.", cmbNearestType->Text);
            return;
        }
        SmartCampus::HashTable<std::string, double> dist = g_campus->distancesFrom(from, accessible);
        std::string best;
        double bestD = 1e18;
        for (size_t i = 0; i < cands.size(); i++)
        {
            SmartCampus::HashTable<std::string, double>::const_iterator f = dist.find(cands[i]);
            if (f != dist.end() && f->second < bestD) { bestD = f->second; best = cands[i]; }
        }
        if (best.empty() || best == from)
        {
            lblNearestResult->Text = L"Zaten buradas\u0131n. Ba\u015fka bir ba\u015flang\u0131\u00e7 noktas\u0131 se\u00e7.";
            return;
        }

        // Varış listesinde varsa onu seç (haritayı OnRouteInputChanged çizer), yoksa doğrudan çiz
        SmartCampus::RouteResult r;
        int endIdx = AppState::placeIds->IndexOf(ToNet(best));
        if (endIdx >= 0)
        {
            if (cmbEndNode->SelectedIndex != endIdx) cmbEndNode->SelectedIndex = endIdx;
            else OnRouteInputChanged(nullptr, nullptr);
            r = g_campus->findShortestPath(from, best, accessible);
        }
        else
        {
            r = DrawRoute(safe_cast<MapCanvas^>(mapCanvas), from, best, accessible);
            lblRouteResult->Text = String::Format(L"{0:0} m \u00b7 ~{1:0.0} dk", r.totalDistance, r.totalSeconds / 60.0);
        }
        String^ where = StationName(best);
        int empty = g_cap[card] - g_used[card];
        lblNearestResult->Text = String::Format(L"{0} \u00b7 {1:0} m \u00b7 ~{2:0.0} dk y\u00fcr\u00fcme\r\n\u015eu an {3} bo\u015f yer var.",
            where, r.totalDistance, r.totalSeconds / 60.0, empty);
        Measure(L"dijkstra", String::Format(L"en yak\u0131n {0} \u00b7 tek Dijkstra ile {1} aday kar\u015f\u0131la\u015ft\u0131r\u0131ld\u0131", cmbNearestType->Text, (int)cands.size()));
    }

    // =================================================================
    //  TAKAS (Hash tablosu + yönlü graf zinciri + akıllı dolap)
    // =================================================================
    void MainScreen::OnPublishListing(Object^ sender, EventArgs^ e)
    {
        if (AppState::isGuest)
        {
            ShowToast(L"Ak\u0131ll\u0131 dolap takas\u0131 \u00f6\u011frencilere \u00f6zel.", false);
            return;
        }
        String^ gives = Cap(txtOfferItem->Text);
        String^ wants = Cap(txtWantItem->Text);
        // Kayıt dosyasını bozabilecek karakterler ayıklanır
        gives = gives->Replace(L"\"", L"")->Replace(L"\\", L"")->Replace(L",", L" ")->Trim();
        wants = wants->Replace(L"\"", L"")->Replace(L"\\", L"")->Replace(L",", L" ")->Trim();
        if (gives->Length < 2 || wants->Length < 2)
        {
            ShowToast(L"Verdi\u011fin ve istedi\u011fin e\u015fyay\u0131 yaz.", false);
            return;
        }
        if (String::Equals(Key(gives), Key(wants)))
        {
            ShowToast(L"Ayn\u0131 e\u015fyay\u0131 takas edemezsin.", false);
            return;
        }
        if (!chkBarterRules->Checked)
        {
            ShowToast(L"\u00d6nce g\u00fcvenli takas kurallar\u0131n\u0131 onayla.", false);
            return;
        }
        if (AppState::barterStep >= 1 && AppState::barterStep <= 3)
        {
            ShowToast(L"Devam eden bir takas zincirin var; \u00f6nce onu tamamla.", false);
            return;
        }
        String^ k = Key(gives);
        cli::array<String^>^ banned = gcnew cli::array<String^> { L"ilac", L"gida", L"yemek", L"kimlik", L"altin", L"pirlanta", L"para", L"sigara", L"alkol" };
        for each (String^ b in banned)
        {
            if (k->Contains(b))
            {
                ShowToast(L"Bu e\u015fya g\u00fcvenli takas kurallar\u0131na uymuyor.", false);
                return;
            }
        }

        if (AppState::myItemId < 0 || AppState::barterStep == 4)
        {
            AppState::myItemId = g_nextItemId++;
            AppState::barterStep = 0;
            AppState::cycleItems->Clear();
        }
        AddListing(AppState::myItemId, *g_userId, AccountRules::MaskedName(AppState::userName), gives, wants);
        Measure(L"hash", String::Format(L"ilan eklendi \u00b7 {0} ilan \u00b7 O(1)", g_barter->getListingCount()));
        g_undo->push(SmartCampus::UserAction(SmartCampus::ActionType::ADD_BARTER_ITEM, AppState::myItemId, ToStd(gives), "Ilan"));
        AddSearch(gives + L" (takas)", L"item:" + gives);
        RunBarterSearch(true);
    }

    void MainScreen::OnFindCycles(Object^ sender, EventArgs^ e)
    {
        RunBarterSearch(true);
    }

    // Kişinin kampüste en çok bulunduğu bina: bölüm adı bina adıyla eşleşir
    // ("Bilgisayar Mühendisliği" -> "Mühendislik Fakültesi"); yoksa ilk fakülte / giriş.
    static std::string HomeNode(const std::string& userId)
    {
        CampusConfig^ cfg = AppState::config;
        String^ gate = nullptr;
        String^ faculty = nullptr;
        for each (CampusPoint^ p in cfg->Points)
        {
            if (gate == nullptr && p->Kind == PointKind::Gate) gate = p->Id;
            if (faculty == nullptr && p->Kind == PointKind::Building && p->Category == BuildingKind::Faculty) faculty = p->Id;
        }
        String^ fallback = faculty;
        if (fallback == nullptr) fallback = gate;
        if (fallback == nullptr && cfg->Points->Count > 0) fallback = cfg->Points[0]->Id;
        if (fallback == nullptr) return "";
        if (userId.compare(0, 2, "M-") == 0)
        {
            if (gate != nullptr) return ToStd(gate);
            return ToStd(fallback);
        }
        SmartCampus::HashTable<std::string, SmartCampus::User>::const_iterator it = g_users->find(userId);
        if (it == g_users->end()) return ToStd(fallback);
        cli::array<String^>^ words = Key(ToNet(it->second.department))->Split(
            gcnew cli::array<wchar_t> { L' ', L'-' }, StringSplitOptions::RemoveEmptyEntries);
        for each (CampusPoint^ p in cfg->Points)
        {
            if (p->Kind != PointKind::Building) continue;
            String^ name = Key(p->Name);
            for each (String^ w in words)
                if (w->Length >= 5 && name->Contains(w->Substring(0, 5))) return ToStd(p->Id);
        }
        return ToStd(fallback);
    }

    // Zincirdeki herkesin toplam yürüme mesafesi en az olan dolap istasyonu.
    // Her katılımcı için tek bir Dijkstra (distancesFrom): O(k · (V+E) log V)
    static void ChooseLockerStation(const SmartCampus::BarterCycle& cyc)
    {
        std::vector<std::string> ids = NearestCandidates(4);   // dolap binaları + takas dolapları
        if (ids.empty())
        {
            AppState::lockerStation = L"Ak\u0131ll\u0131 dolap";
            AppState::lockerStationId = nullptr;
            AppState::lockerMeters = 0;
            return;
        }
        std::vector<double> total(ids.size(), 0.0);
        std::vector<double> mine(ids.size(), 0.0);
        for (size_t p = 0; p < cyc.participants.size(); p++)
        {
            SmartCampus::HashTable<std::string, double> d = g_campus->distancesFrom(HomeNode(cyc.participants[p].ownerUserId));
            for (size_t s = 0; s < ids.size(); s++)
            {
                double v = 100000.0;
                SmartCampus::HashTable<std::string, double>::const_iterator f = d.find(ids[s]);
                if (f != d.end() && f->second < 100000.0) v = f->second;
                total[s] += v;
                if (p == 0) mine[s] = v;
            }
        }
        size_t best = 0;
        for (size_t s = 1; s < ids.size(); s++) if (total[s] < total[best]) best = s;
        AppState::lockerStation = StationName(ids[best]);
        AppState::lockerStationId = ToNet(ids[best]);
        AppState::lockerMeters = (int)(mine[best] + 0.5);
    }

    // Dolabın katı: istasyon binasında tanımlı alanların katından; açık hava dolabı zemindedir
    static String^ LockerFloor()
    {
        String^ id = AppState::lockerStationId;
        if (String::IsNullOrEmpty(id) || AppState::config == nullptr) return L"Zemin kat";
        CampusPoint^ p = AppState::config->Find(id);
        if (p != nullptr && p->Kind == PointKind::Locker) return L"Zemin kat \u00b7 a\u00e7\u0131k alan";
        for each (CampusSpace^ s in AppState::config->Spaces)
        {
            if (s->Building != nullptr && String::Equals(s->Building, id) && !String::IsNullOrWhiteSpace(s->Floor))
            {
                String^ f = CampusConfig::FloorText(s->Floor);
                if (f->Length > 0 && Char::IsDigit(f[0])) return f;
                return f + L" kat";
            }
        }
        return L"Zemin kat \u00b7 giri\u015f hol\u00fc";
    }

    // "Merkez Kütüphane · Zemin kat" + yeni satır "Dolap L-07 · 120 m yürüme"
    static String^ LockerWhere(String^ lockerId)
    {
        String^ place = AppState::lockerStation;
        if (String::IsNullOrEmpty(place)) place = L"Ak\u0131ll\u0131 dolap";
        String^ line2 = L"Dolap " + lockerId;
        if (AppState::lockerMeters > 0) line2 = line2 + String::Format(L" \u00b7 {0} m y\u00fcr\u00fcme", AppState::lockerMeters);
        return place + L" \u00b7 " + LockerFloor() + L"\r\n" + line2;
    }

    static String^ LockerPlace()
    {
        if (String::IsNullOrEmpty(AppState::lockerStation)) return L"Ak\u0131ll\u0131 dolap";
        if (AppState::lockerMeters > 0) return String::Format(L"{0} \u00b7 {1} m", AppState::lockerStation, AppState::lockerMeters);
        return AppState::lockerStation;
    }

    void MainScreen::RunBarterSearch(bool userAction)
    {
        if (AppState::myItemId < 0)
        {
            if (userAction) ShowToast(L"\u00d6nce bir takas ilan\u0131 ver.", false);
            RefreshBarter();
            return;
        }
        if (AppState::barterStep != 0)
        {
            if (userAction) ShowToast(L"Zincirin zaten bulundu; dolap ad\u0131mlar\u0131n\u0131 tamamla.", false);
            return;
        }
        int limit = AccountRules::GetSettingInt(L"cycleLimit", 4);
        std::vector<SmartCampus::BarterCycle> cycles = g_barter->detectAllBarterCycles(limit);
        Measure(L"barter", String::Format(L"{0} ilan \u00b7 {1} ad\u0131m \u00b7 {2:0.0} \u00b5s \u00b7 {3} zincir",
            g_barter->getListingCount(), g_barter->getLastOpSteps(), g_barter->getLastSearchMicroseconds(), (int)cycles.size()));

        // Benim ilanımı içeren zinciri bul
        int found = -1;
        int pos = 0;
        for (size_t i = 0; i < cycles.size() && found < 0; i++)
            for (size_t j = 0; j < cycles[i].participants.size(); j++)
                if (cycles[i].participants[j].itemId == AppState::myItemId) { found = (int)i; pos = (int)j; }

        if (found < 0)
        {
            RefreshBarter();
            RefreshMarket();
            if (userAction) ShowToast(L"\u0130lan\u0131n yay\u0131nda. Uygun bir zincir olu\u015funca bildirim gelecek.", false);
            return;
        }

        SmartCampus::BarterCycle cyc = cycles[found];
        // Benim ilanım başa gelsin (sıra korunur: her kişi bir sonrakinin eşyasını ister)
        std::rotate(cyc.participants.begin(), cyc.participants.begin() + pos, cyc.participants.end());
        if (!g_lockers->initiateCycleEscrow(cyc, *g_barter))
        {
            ShowToast(L"Zincir bulundu ama \u015fu an bo\u015f dolap yok. Biraz sonra tekrar dene.", false);
            return;
        }
        ChooseLockerStation(cyc);
        Measure(L"dijkstra", String::Format(L"dolap se\u00e7imi \u00b7 {0} ki\u015fi \u00d7 Dijkstra \u00b7 {1}", (int)cyc.participants.size(), AppState::lockerStation));
        AppState::cycleId = cyc.cycleId;
        AppState::cycleItems->Clear();
        for (size_t i = 0; i < cyc.participants.size(); i++) AppState::cycleItems->Add(cyc.participants[i].itemId);
        List<int>^ ids = AppState::cycleItems;
        AppState::receiveItemId = ids->Count > 1 ? ids[1] : -1;   // istediğim eşyayı veren kişi
        AppState::barterStep = 1;
        AppState::barterDeadline = DateTime::Now.AddHours(24);

        int n = ids->Count;
        ShowToast(String::Format(L"{0} takas zinciri bulundu! Dolap: {1} (herkese en yak\u0131n).", Lu(n), AppState::lockerStation), false);
        AddNotification(String::Format(L"{0} takas zinciri: e\u015fyan\u0131 24 saat i\u00e7inde {1} dolab\u0131na b\u0131rak.", Lu(n), AppState::lockerStation));
        RefreshBarter();
        RefreshMarket();
        RefreshStats();
    }

    void MainScreen::RefreshBarter()
    {
        int step = AppState::barterStep;
        int n = AppState::cycleItems->Count;
        SmartCampus::BarterItem* mine = AppState::myItemId >= 0 ? g_barter->getListing(AppState::myItemId) : nullptr;
        SmartCampus::BarterItem* rec = AppState::receiveItemId >= 0 ? g_barter->getListing(AppState::receiveItemId) : nullptr;

        // ---- takas sayfası ----
        String^ cap = L"B\u0131rakma PIN kodu";
        String^ pin = L"";
        String^ locker = L"Zincir bulununca dolap atan\u0131r.";
        String^ status;
        Color statusColor = UiTheme::Argb(201, 79, 42);
        if (mine == nullptr) status = L"Hen\u00fcz ilan\u0131n yok. Soldan ilan ver.";
        else if (step == 0) status = L"Hen\u00fcz zincir yok. \u0130lan\u0131n havuzda bekliyor.";
        else if (step == 1)
        {
            status = String::Format(L"{0} zincir bulundu! E\u015fyan\u0131 dolaba b\u0131rak.", Lu(n));
            pin = ToNet(mine->dropOffPin);
            locker = LockerWhere(ToNet(mine->assignedLockerId));
        }
        else if (step == 2)
        {
            status = L"E\u015fyan kilitlendi. Di\u011fer kat\u0131l\u0131mc\u0131lar bekleniyor\u2026";
            cap = L"Bekleniyor";
            locker = LockerWhere(ToNet(mine->assignedLockerId)) + L" \u00b7 kilitli";
        }
        else if (step == 3)
        {
            status = L"Herkes b\u0131rakt\u0131! Yeni e\u015fyan\u0131 teslim al.";
            cap = L"Teslim alma PIN kodu";
            if (rec != nullptr)
            {
                pin = ToNet(rec->pickUpPin);
                locker = LockerWhere(ToNet(rec->assignedLockerId));
            }
            statusColor = UiTheme::Argb(13, 118, 108);
        }
        else
        {
            status = L"Takas tamamland\u0131. Te\u015fekk\u00fcrler!";
            cap = L"Tamamland\u0131";
            pin = L"\u2713";
            locker = L"Dolap bo\u015falt\u0131ld\u0131.";
            statusColor = UiTheme::Argb(13, 118, 108);
        }
        lblCycleStatus->Text = status;
        lblCycleStatus->ForeColor = statusColor;
        lblPinCaption->Text = cap;
        lblPin->Text = String::Equals(pin, L"\u2713") ? pin : Spaced(pin);
        lblLockerName->Text = locker;
        if (step == 3) lblDeadline->Text = L"Teslim i\u00e7in 48 saatin var.";
        else if (step != 1) lblDeadline->Text = L"";
        btnConfirmDrop->Enabled = (step == 1);
        btnConfirmPickup->Enabled = (step == 3);
        cardLocker->Invalidate();
        panelCycleViz->Invalidate();
        panelSteps->Invalidate();
    }

    void MainScreen::RefreshMarket()
    {
        std::vector<SmartCampus::BarterItem> all = g_barter->getAllListings();
        SmartCampus::AlgorithmMetrics m = SmartCampus::SortSearchEngine::quickSort(all, ItemIdLess());
        String^ myWant = nullptr;
        if (AppState::myItemId >= 0)
        {
            SmartCampus::BarterItem* mine = g_barter->getListing(AppState::myItemId);
            if (mine != nullptr) myWant = ToNet(mine->requestedItem);
        }
        System::Drawing::Font^ bold = gcnew System::Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
        dgvListings->Rows->Clear();
        for (size_t i = 0; i < all.size(); i++)
        {
            const SmartCampus::BarterItem& b = all[i];
            if (b.itemId == AppState::myItemId) continue;
            if (b.state != SmartCampus::EscrowState::WAITING_FOR_CYCLE) continue;
            cli::array<String^>^ v = ListingOf(b.itemId);
            int row = dgvListings->Rows->Add(v[0], v[1], v[2]);
            dgvListings->Rows[row]->Tag = b.itemId;
            if (myWant != nullptr && String::Equals(ToNet(b.offeredItem), myWant))
                dgvListings->Rows[row]->DefaultCellStyle->Font = bold;
        }
        Measure(L"quick", String::Format(L"{0} ilan s\u0131raland\u0131 \u00b7 {1} kar\u015f\u0131la\u015ft\u0131rma", (int)all.size(), m.comparisons));
    }

    void MainScreen::OnConfirmDrop(Object^ sender, EventArgs^ e)
    {
        if (AppState::barterStep != 1) { ShowToast(L"\u015eu an b\u0131rak\u0131lacak bir e\u015fyan yok.", false); return; }
        SmartCampus::BarterItem* mine = g_barter->getListing(AppState::myItemId);
        if (mine == nullptr) return;
        std::string pin = mine->dropOffPin;
        g_lockers->confirmDropOff(AppState::cycleId, AppState::myItemId, pin, *g_barter);
        AppState::barterStep = 2;
        ShowToast(L"E\u015fyan dolaba kilitlendi. Di\u011fer kat\u0131l\u0131mc\u0131lar bekleniyor\u2026", false);
        RefreshBarter();
        // Demo: diğer katılımcılar birkaç saniye içinde bırakır
        if (AppState::barterTimer == nullptr)
        {
            AppState::barterTimer = gcnew System::Windows::Forms::Timer();
            AppState::barterTimer->Interval = 2500;
            AppState::barterTimer->Tick += gcnew EventHandler(this, &MainScreen::OnOthersDropped);
        }
        AppState::barterTimer->Start();
    }

    void MainScreen::OnOthersDropped(Object^ sender, EventArgs^ e)
    {
        AppState::barterTimer->Stop();
        for each (int id in AppState::cycleItems)
        {
            if (id == AppState::myItemId) continue;
            SmartCampus::BarterItem* item = g_barter->getListing(id);
            if (item != nullptr && item->state == SmartCampus::EscrowState::CYCLE_FOUND_PENDING)
            {
                std::string p = item->dropOffPin;
                g_lockers->confirmDropOff(AppState::cycleId, id, p, *g_barter);
            }
        }
        SmartCampus::BarterItem* rec = g_barter->getListing(AppState::receiveItemId);
        if (rec != nullptr && rec->state == SmartCampus::EscrowState::READY_FOR_PICKUP)
        {
            AppState::barterStep = 3;
            ShowToast(L"Herkes e\u015fyas\u0131n\u0131 b\u0131rakt\u0131! Teslim alma PIN'in haz\u0131r.", false);
            AddNotification(String::Format(L"Takas haz\u0131r: {0}, PIN {1}", ToNet(rec->assignedLockerId), ToNet(rec->pickUpPin)));
        }
        RefreshBarter();
    }

    void MainScreen::OnConfirmPickup(Object^ sender, EventArgs^ e)
    {
        if (AppState::barterStep != 3) { ShowToast(L"Teslim al\u0131nacak e\u015fya hen\u00fcz haz\u0131r de\u011fil.", false); return; }
        SmartCampus::BarterItem* rec = g_barter->getListing(AppState::receiveItemId);
        if (rec == nullptr) return;
        std::string pin = rec->pickUpPin;
        g_lockers->confirmPickUp(AppState::receiveItemId, pin, *g_barter);
        // Demo: diğerleri de teslim alır, dolaplar boşalır
        for each (int id in AppState::cycleItems)
        {
            if (id == AppState::receiveItemId) continue;
            SmartCampus::BarterItem* item = g_barter->getListing(id);
            if (item != nullptr && item->state == SmartCampus::EscrowState::READY_FOR_PICKUP)
            {
                std::string p = item->pickUpPin;
                g_lockers->confirmPickUp(id, p, *g_barter);
            }
        }
        AppState::barterStep = 4;
        (*g_users)[*g_userId].rewardCheckIn();
        ShowToast(L"Takas tamamland\u0131! G\u00fcven puan\u0131n +5 artt\u0131.", false);
        AddNotification(L"Takas zincirin tamamland\u0131.");
        RefreshBarter();
        RefreshMarket();
        RefreshTrust();
        RefreshStats();
        RefreshUserUi();
    }

    void MainScreen::OnReportListing(Object^ sender, EventArgs^ e)
    {
        if (dgvListings->SelectedRows->Count == 0 || dgvListings->SelectedRows[0]->Tag == nullptr)
        {
            ShowToast(L"\u00d6nce listeden bir ilan se\u00e7.", false);
            return;
        }
        cli::array<String^>^ v = ListingOf(safe_cast<int>(dgvListings->SelectedRows[0]->Tag));
        ShowToast(String::Format(L"{0} \u00b7 {1} ilan\u0131 incelemeye g\u00f6nderildi. Te\u015fekk\u00fcrler!", v[0], v[1]), false);
        AddNotification(String::Format(L"{0} ilan\u0131 i\u00e7in bildirimin al\u0131nd\u0131.", v[1]));
    }

    // =================================================================
    //  REZERVASYONLARIM
    // =================================================================
    void MainScreen::OnFindSlots(Object^ sender, EventArgs^ e)
    {
        int typeIdx = Math::Max(0, cmbResType->SelectedIndex);
        bool exam = AccountRules::GetSettingBool(L"examWeek", false);
        if (AppState::isGuest && (typeIdx == 0 || typeIdx == 4))
        {
            ShowToast(L"Misafir hesaplar\u0131 derslik ve otopark ay\u0131ramaz.", false);
            return;
        }
        if (AppState::isGuest && exam && (typeIdx == 1 || typeIdx == 2))
        {
            ShowToast(L"S\u0131nav haftas\u0131nda k\u00fct\u00fcphane yaln\u0131zca \u00f6\u011frencilere a\u00e7\u0131k.", false);
            return;
        }
        DateTime day = dtpResDate->Value.Date;
        int start = 8 * 60 + Math::Max(0, cmbResStart->SelectedIndex) * 60;
        int end = Math::Min(start + (Math::Max(0, cmbResDuration->SelectedIndex) + 1) * 60, 23 * 60 + 59);
        if (day.Equals(DateTime::Today) && start + 30 < NowMinutes())
        {
            ShowToast(L"Ge\u00e7mi\u015f bir saat se\u00e7tin. Daha ileri bir saat se\u00e7.", false);
            return;
        }

        SmartCampus::SensoryPreferences pref;
        pref.maxNoiseDb = rdoQuiet->Checked ? 30 : (rdoWhisper->Checked ? 45 : 80);
        pref.needPowerOutlet = chkResOutlet->Checked;
        pref.preferWindow = chkResWindow->Checked;
        if (typeIdx != 1)
        {
            // Ortam tercihleri yalnızca kütüphane masasında geçerli (diğer alanlarda gizli)
            pref.maxNoiseDb = 80;
            pref.needPowerOutlet = false;
            pref.preferWindow = false;
        }

        std::vector<SmartCampus::FacilityNode> cands;
        for (size_t i = 0; i < g_spots->size(); i++)
            if (MatchesType((*g_spots)[i], typeIdx)) cands.push_back((*g_spots)[i]);

        // Aramadan bir yer seçildiyse ("Halı saha", "KUT-G04") yalnızca orası denenir
        bool pinned = false;
        if (AppState::pinnedSpot != nullptr)
        {
            List<String^>^ group = nullptr;
            if (!AppState::spotGroups->TryGetValue(AppState::pinnedSpot, group))
            {
                group = gcnew List<String^>();
                group->Add(AppState::pinnedSpot);
            }
            std::vector<SmartCampus::FacilityNode> only;
            for (size_t i = 0; i < cands.size(); i++)
                if (group->Contains(ToNet(cands[i].facilityId))) only.push_back(cands[i]);
            if (!only.empty())
            {
                cands = only;
                pinned = true;
            }
            else AppState::pinnedSpot = nullptr;   // tür değişti: seçim bırakılır
        }
        if (cands.empty())
        {
            ShowToast(L"Bu t\u00fcrde alan bulunamad\u0131.", false);
            return;
        }
        SmartCampus::AlgorithmMetrics m;
        std::vector<SmartCampus::ScoredFacility> ranked = SmartCampus::SensoryFilter::filterAndRank(cands, pref, false, m);
        Measure(L"filter", String::Format(L"{0} aday puanland\u0131 \u00b7 {1:0.0} \u00b5s", (int)ranked.size(), m.elapsedMicroseconds));

        cli::array<String^>^ purposes = gcnew cli::array<String^> { L"Ders / toplant\u0131", L"Ders \u00e7al\u0131\u015fma", L"Proje / grup \u00e7al\u0131\u015fmas\u0131",
            L"Spor", L"Otopark", L"Yemek" };
        String^ purpose = purposes[Math::Max(0, Math::Min(5, typeIdx))];
        for (size_t i = 0; i < ranked.size(); i++)
        {
            int res = CreateReservation(ToNet(ranked[i].facility.facilityId), day, start, end, purpose);
            if (res >= 0)
            {
                if (pinned) AppState::pinnedSpot = nullptr;
                rdoResUpcoming->Checked = true;
                RefreshMyReservations();
                return;
            }
            if (res == -1) return;   // kural ihlali (mesaj gösterildi)
        }

        // Hepsi dolu: bekleme listesine eklenir (FIFO kuyruk). İstemezse "Sıradan Çık" der.
        {
            std::string fac = ranked[0].facility.facilityId;
            SmartCampus::WaitlistQueue<SmartCampus::WaitlistEntry>& q = (*g_waitlists)[fac];
            std::vector<SmartCampus::WaitlistEntry> v = q.toVector();
            bool already = false;
            for (size_t j = 0; j < v.size(); j++) if (v[j].userId == *g_userId) already = true;
            if (!already)
                q.enqueue(SmartCampus::WaitlistEntry(*g_userId, ToStd(AccountRules::MaskedName(AppState::userName)), fac, start,
                    (*g_users)[*g_userId].trustScore, !AppState::isGuest));
            Measure(L"queue", String::Format(L"enqueue \u00b7 {0} ki\u015fi s\u0131rada \u00b7 O(1)", q.size()));
            if (exam)
            {
                // Sınav haftası: öğrenci > misafir, sonra güven puanı (Max-Heap ile yeniden dizilir)
                SmartCampus::PriorityWaitlist::reorder(q);
                Measure(L"pq", String::Format(L"s\u0131nav haftas\u0131 \u00b7 {0} ki\u015fi \u00f6ncelik s\u0131ras\u0131na dizildi", q.size()));
            }
            int place = 0;
            std::vector<SmartCampus::WaitlistEntry> order = q.toVector();
            for (size_t j = 0; j < order.size(); j++) if (order[j].userId == *g_userId) place = (int)j + 1;
            ShowToast(String::Format(L"{0} i\u00e7in uygun yer yok. {1} bekleme listesine eklendin (s\u0131ra {2}).",
                cmbResType->Text, NiceName(ToNet(fac)), place), false);
            AddNotification(String::Format(L"{0} bekleme listesindesin; yer bo\u015fal\u0131nca haber verece\u011fiz.", NiceName(ToNet(fac))));
            RefreshWaitlist();
        }
    }

    void MainScreen::OnResFilterChanged(Object^ sender, EventArgs^ e)
    {
        RefreshMyReservations();
    }

    void MainScreen::RefreshMyReservations()
    {
        std::vector<SmartCampus::Reservation> all = g_resTree->getInOrderList();
        std::vector<std::pair<long long, int>> keys;
        bool upcoming = rdoResUpcoming->Checked;
        int now = NowMinutes();
        for (size_t i = 0; i < all.size(); i++)
        {
            const SmartCampus::Reservation& r = all[i];
            if (r.userId != *g_userId) continue;
            bool future = IsOpen(r.status) && ResKey(r.reservationId, r.endTimeMinutes) >= now;
            long long k = ResKey(r.reservationId, r.startTimeMinutes);
            if (future == upcoming) keys.push_back(std::make_pair(upcoming ? k : -k, r.reservationId));
        }
        // Kronolojik sıralama: MergeSort (O(n log n) garanti)
        SmartCampus::AlgorithmMetrics m = SmartCampus::SortSearchEngine::mergeSort(keys, KeyLess());
        Measure(L"merge", String::Format(L"{0} rezervasyon kronolojik s\u0131raland\u0131 \u00b7 {1} kar\u015f\u0131la\u015ft\u0131rma", (int)keys.size(), m.comparisons));

        AppState::filling = true;
        dgvMyReservations->Rows->Clear();
        int selectRow = -1;
        for (size_t i = 0; i < keys.size(); i++)
        {
            SmartCampus::Reservation* r = g_resTree->search(keys[i].second);
            if (r == nullptr) continue;
            int row = dgvMyReservations->Rows->Add(NiceName(ToNet(r->facilityId)), DayText(ResDay(r->reservationId)),
                Clock(r->startTimeMinutes) + L"\u2013" + Clock(r->endTimeMinutes), StatusText(r->status));
            dgvMyReservations->Rows[row]->Tag = r->reservationId;
            if (r->reservationId == AppState::selectedResId) selectRow = row;
        }
        dgvMyReservations->ClearSelection();
        if (dgvMyReservations->Rows->Count > 0)
        {
            if (selectRow < 0) selectRow = 0;
            dgvMyReservations->Rows[selectRow]->Selected = true;
            AppState::selectedResId = safe_cast<int>(dgvMyReservations->Rows[selectRow]->Tag);
        }
        else AppState::selectedResId = -1;
        AppState::filling = false;
        RefreshCheckInCard();
        RefreshUpcoming();
        dgvMyReservations->Invalidate();
    }

    // =================================================================
    //  RENKLİ KARTLAR: Rezervasyonlarım satırları ve ana sayfadaki yaklaşanlar
    // =================================================================
    static String^ SpanText(long long minutes)
    {
        if (minutes < 1) return L"az";
        if (minutes < 60) return String::Format(L"{0} dk", minutes);
        if (minutes < 1440)
        {
            long long h = minutes / 60;
            long long m = minutes % 60;
            if (m == 0) return String::Format(L"{0} sa", h);
            return String::Format(L"{0} sa {1} dk", h, m);
        }
        return String::Format(L"{0} g\u00fcn", minutes / 1440);
    }

    // "2 sa 15 dk sonra" ya da "Şimdi · 40 dk kaldı"
    static String^ UntilText(int reservationId, int startMin, int endMin)
    {
        long long now = NowMinutes();
        long long s = ResKey(reservationId, startMin);
        long long e = ResKey(reservationId, endMin);
        if (now >= s) return L"\u015eimdi \u00b7 " + SpanText(e - now) + L" kald\u0131";
        return SpanText(s - now) + L" sonra ba\u015fl\u0131yor";
    }

    static String^ StatusShort(SmartCampus::ReservationStatus s)
    {
        switch (s)
        {
        case SmartCampus::ReservationStatus::PENDING_CHECKIN: return L"Check-in bekliyor";
        case SmartCampus::ReservationStatus::ACTIVE: return L"Aktif";
        case SmartCampus::ReservationStatus::GHOST_REPORTED: return L"\u0130hbar edildi";
        case SmartCampus::ReservationStatus::COMPLETED: return L"Tamamland\u0131";
        default: return L"Gelinmedi";
        }
    }

    static Color StatusColorOf(SmartCampus::ReservationStatus s)
    {
        switch (s)
        {
        case SmartCampus::ReservationStatus::PENDING_CHECKIN: return UiTheme::Argb(201, 128, 10);
        case SmartCampus::ReservationStatus::ACTIVE: return UiTheme::Argb(22, 140, 74);
        case SmartCampus::ReservationStatus::GHOST_REPORTED: return UiTheme::Argb(201, 79, 42);
        case SmartCampus::ReservationStatus::COMPLETED: return UiTheme::Argb(90, 98, 130);
        default: return UiTheme::Argb(201, 79, 42);
        }
    }

    static int TypeOfReservation(const SmartCampus::Reservation& r)
    {
        SmartCampus::FacilityNode* f = FindSpot(r.facilityId);
        if (f == nullptr) return 1;
        return TypeIndexOf(*f);
    }

    // Yerin adı: kod dışındaki kısım ("KUT-S014 · Sessiz masa · 1. Kullanıcı Salonu" -> "Sessiz masa · 1. Kullanıcı Salonu")
    static String^ PlaceTitle(String^ id)
    {
        String^ name = NiceName(id);
        int dot = name->IndexOf(L" \u00b7 ");
        if (dot > 0) return name->Substring(dot + 3);
        return name;
    }

    static StringFormat^ OneLine()
    {
        StringFormat^ f = gcnew StringFormat();
        f->Trimming = StringTrimming::EllipsisCharacter;
        f->FormatFlags = StringFormatFlags::NoWrap;
        return f;
    }

    static StringFormat^ Centered()
    {
        StringFormat^ f = gcnew StringFormat();
        f->Alignment = StringAlignment::Center;
        f->LineAlignment = StringAlignment::Center;
        return f;
    }

    // Ana sayfa: kullanıcının en yakın 3 açık rezervasyonu (MergeSort ile kronolojik)
    void MainScreen::RefreshUpcoming()
    {
        if (!AppState::userReady || g_resTree == nullptr || g_userId == nullptr) return;
        std::vector<SmartCampus::Reservation> all = g_resTree->getInOrderList();
        std::vector<std::pair<long long, int>> keys;
        int now = NowMinutes();
        for (size_t i = 0; i < all.size(); i++)
        {
            const SmartCampus::Reservation& r = all[i];
            if (r.userId != *g_userId || !IsOpen(r.status)) continue;
            if (ResKey(r.reservationId, r.endTimeMinutes) < now) continue;
            keys.push_back(std::make_pair(ResKey(r.reservationId, r.startTimeMinutes), r.reservationId));
        }
        SmartCampus::SortSearchEngine::mergeSort(keys, KeyLess());
        AppState::upcomingIds->Clear();
        for (size_t i = 0; i < keys.size() && i < 3; i++) AppState::upcomingIds->Add(keys[i].second);
        AppState::upcomingTotal = (int)keys.size();
        panelUpcoming->Invalidate();
    }

    void MainScreen::PaintUpcoming(Object^ sender, PaintEventArgs^ e)
    {
        Control^ host = safe_cast<Control^>(sender);
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::ClearTypeGridFit;
        AppState::upHits->Clear();
        AppState::upActs->Clear();
        Color a = AppState::accent;
        Color navy = UiTheme::Argb(24, 39, 71);
        float W = (float)host->Width;

        System::Drawing::Font^ fHead = gcnew System::Drawing::Font(L"Segoe UI", 13.0f, FontStyle::Bold);
        System::Drawing::Font^ fLink = gcnew System::Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
        System::Drawing::Font^ fTitle = gcnew System::Drawing::Font(L"Segoe UI", 11.5f, FontStyle::Bold);
        System::Drawing::Font^ fSub = gcnew System::Drawing::Font(L"Segoe UI", 9.0f);
        System::Drawing::Font^ fWhen = gcnew System::Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
        System::Drawing::Font^ fGlyph = gcnew System::Drawing::Font(L"Segoe UI", 15.0f, FontStyle::Bold);
        StringFormat^ one = OneLine();
        StringFormat^ mid = Centered();
        SolidBrush^ navyB = gcnew SolidBrush(navy);
        SolidBrush^ accB = gcnew SolidBrush(AccentText(a));
        SolidBrush^ white = gcnew SolidBrush(Color::White);
        SolidBrush^ soft = gcnew SolidBrush(UiTheme::Argb(225, 255, 255, 255));

        g->DrawString(L"Yakla\u015fan rezervasyonlar\u0131n", fHead, navyB, 0.0f, 2.0f);
        if (AppState::upcomingTotal > 0)
        {
            String^ link = String::Format(L"T\u00fcm\u00fcn\u00fc g\u00f6r ({0}) \u2192", AppState::upcomingTotal);
            SizeF ls = g->MeasureString(link, fLink);
            RectangleF lr(W - ls.Width - 4.0f, 8.0f, ls.Width, ls.Height);
            g->DrawString(link, fLink, accB, lr.X, lr.Y);
            AppState::upHits->Add(lr);
            AppState::upActs->Add(L"all");
        }

        float top = 44.0f;
        float tileH = 160.0f;
        if (AppState::upcomingIds->Count == 0)
        {
            // Boş durum: tema renginde davet
            RectangleF t(0.0f, top, W, tileH);
            LinearGradientBrush^ br = gcnew LinearGradientBrush(t, a, UiFx::Mix(a, Color::White, 0.35f), 0.0f);
            GraphicsPath^ p = UiFx::RoundPath(t, 20.0f);
            g->FillPath(br, p);
            g->SetClip(p);
            SolidBrush^ bub = gcnew SolidBrush(UiTheme::Argb(40, 255, 255, 255));
            g->FillEllipse(bub, t.Right - 210.0f, t.Top - 60.0f, 220.0f, 220.0f);
            g->FillEllipse(bub, t.Right - 330.0f, t.Bottom - 70.0f, 140.0f, 140.0f);
            g->ResetClip();
            System::Drawing::Font^ fBig = gcnew System::Drawing::Font(L"Segoe UI", 15.0f, FontStyle::Bold);
            g->DrawString(L"Hen\u00fcz yakla\u015fan rezervasyonun yok", fBig, white, t.X + 28.0f, t.Y + 26.0f);
            g->DrawString(L"K\u00fct\u00fcphane masas\u0131, derslik, saha, otopark\u2026 Birka\u00e7 t\u0131kla yer ay\u0131rabilirsin.", fSub, soft,
                RectangleF(t.X + 30.0f, t.Y + 64.0f, t.Width - 360.0f, 40.0f));
            RectangleF btn(t.X + 30.0f, t.Bottom - 54.0f, 150.0f, 36.0f);
            GraphicsPath^ bp = UiFx::RoundPath(btn, 18.0f);
            g->FillPath(white, bp);
            g->DrawString(L"+ Yer ay\u0131r", fWhen, accB, btn, mid);
            AppState::upHits->Add(btn);
            AppState::upActs->Add(L"nav:3");
            delete br; delete p; delete bub; delete fBig; delete bp;
        }
        else
        {
            float gap = 16.0f;
            float tileW = (W - gap * 2.0f) / 3.0f;
            for (int i = 0; i < AppState::upcomingIds->Count; i++)
            {
                int id = AppState::upcomingIds[i];
                SmartCampus::Reservation* r = g_resTree->search(id);
                if (r == nullptr) continue;
                int type = TypeOfReservation(*r);
                Color tc = TypeColorOf(type);
                RectangleF t((tileW + gap) * i, top, tileW, tileH);
                bool hover = (AppState::upHover == AppState::upHits->Count);
                if (hover) t.Inflate(2.0f, 2.0f);
                LinearGradientBrush^ br = gcnew LinearGradientBrush(t, tc, UiFx::Mix(tc, Color::White, 0.3f), 35.0f);
                GraphicsPath^ p = UiFx::RoundPath(t, 18.0f);
                g->FillPath(br, p);
                g->SetClip(p);
                SolidBrush^ bub = gcnew SolidBrush(UiTheme::Argb(34, 255, 255, 255));
                g->FillEllipse(bub, t.Right - 90.0f, t.Top - 40.0f, 130.0f, 130.0f);
                g->ResetClip();
                // simge
                RectangleF ic(t.X + 18.0f, t.Y + 18.0f, 42.0f, 42.0f);
                SolidBrush^ icb = gcnew SolidBrush(UiTheme::Argb(60, 255, 255, 255));
                g->FillEllipse(icb, ic);
                g->DrawString(GlyphOf(type), fGlyph, white, ic, mid);
                // durum hapı
                String^ st = StatusShort(r->status);
                SizeF ps = g->MeasureString(st, fSub);
                RectangleF pill(t.Right - ps.Width - 34.0f, t.Y + 26.0f, ps.Width + 18.0f, 24.0f);
                GraphicsPath^ pp = UiFx::RoundPath(pill, 12.0f);
                g->FillPath(white, pp);
                SolidBrush^ stb = gcnew SolidBrush(StatusColorOf(r->status));
                g->DrawString(st, fSub, stb, pill, mid);
                // metinler
                String^ code = ToNet(r->facilityId);
                g->DrawString(PlaceTitle(code), fTitle, white, RectangleF(t.X + 18.0f, t.Y + 72.0f, t.Width - 36.0f, 24.0f), one);
                g->DrawString(DayText(ResDay(id)) + L" \u00b7 " + Clock(r->startTimeMinutes) + L"\u2013" + Clock(r->endTimeMinutes) + L" \u00b7 " + code,
                    fSub, soft, RectangleF(t.X + 18.0f, t.Y + 98.0f, t.Width - 36.0f, 20.0f), one);
                g->DrawString(UntilText(id, r->startTimeMinutes, r->endTimeMinutes), fWhen, white,
                    RectangleF(t.X + 18.0f, t.Y + 124.0f, t.Width - 36.0f, 22.0f), one);
                AppState::upHits->Add(t);
                AppState::upActs->Add(L"res:" + Convert::ToString(id));
                delete br; delete p; delete bub; delete icb; delete pp; delete stb;
            }
        }

        // Hızlı işler: renkli hap düğmeler
        float py = top + tileH + 22.0f;
        cli::array<String^>^ labels = gcnew cli::array<String^> { L"+ Yer ay\u0131r", L"Haritada yol bul", L"E\u015fya takas\u0131" };
        cli::array<String^>^ acts = gcnew cli::array<String^> { L"nav:3", L"nav:1", L"nav:2" };
        cli::array<Color>^ cols = gcnew cli::array<Color> { a, UiTheme::Argb(13, 118, 108), UiTheme::Argb(108, 92, 196) };
        float px = 0.0f;
        for (int i = 0; i < 3; i++)
        {
            if (i == 2 && AppState::isGuest) break;
            SizeF ls = g->MeasureString(labels[i], fWhen);
            RectangleF pr(px, py, ls.Width + 40.0f, 44.0f);
            bool hover = (AppState::upHover == AppState::upHits->Count);
            Color c = cols[i];
            if (hover) c = UiFx::Mix(c, navy, 0.1f);
            SolidBrush^ pb = gcnew SolidBrush(c);
            GraphicsPath^ pp = UiFx::RoundPath(pr, 22.0f);
            g->FillPath(pb, pp);
            g->DrawString(labels[i], fWhen, white, pr, mid);
            AppState::upHits->Add(pr);
            AppState::upActs->Add(acts[i]);
            px = pr.Right + 12.0f;
            delete pb; delete pp;
        }

        delete fHead; delete fLink; delete fTitle; delete fSub; delete fWhen; delete fGlyph;
        delete one; delete mid; delete navyB; delete accB; delete white; delete soft;
    }

    static int UpcomingHit(Point p)
    {
        for (int i = AppState::upHits->Count - 1; i >= 0; i--)
        {
            RectangleF r = AppState::upHits[i];
            if (r.Contains((float)p.X, (float)p.Y)) return i;
        }
        return -1;
    }

    void MainScreen::OnUpcomingMove(Object^ sender, MouseEventArgs^ e)
    {
        int hit = UpcomingHit(e->Location);
        panelUpcoming->Cursor = hit >= 0 ? Cursors::Hand : Cursors::Default;
        if (hit != AppState::upHover)
        {
            AppState::upHover = hit;
            panelUpcoming->Invalidate();
        }
    }

    void MainScreen::OnUpcomingClick(Object^ sender, MouseEventArgs^ e)
    {
        int hit = UpcomingHit(e->Location);
        if (hit < 0) return;
        String^ act = AppState::upActs[hit];
        if (act->StartsWith(L"res:"))
        {
            AppState::selectedResId = Int32::Parse(act->Substring(4));
            rdoResUpcoming->Checked = true;
            SetActiveNav(3);
            RefreshMyReservations();
        }
        else if (String::Equals(act, L"all"))
        {
            rdoResUpcoming->Checked = true;
            SetActiveNav(3);
        }
        else if (act->StartsWith(L"nav:"))
        {
            SetActiveNav(Int32::Parse(act->Substring(4)));
        }
    }

    // Sayfa başlığının arkasında tema renginde yumuşak bant (Ana Sayfa ve Rezervasyonlarım)
    void MainScreen::PaintPageBand(Object^ sender, PaintEventArgs^ e)
    {
        ScrollableControl^ host = safe_cast<ScrollableControl^>(sender);
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        Point off = host->AutoScrollPosition;
        float width = (host == tabHome) ? 1040.0f : 1426.0f;
        RectangleF band((float)(24 + off.X), (float)(10 + off.Y), width, 94.0f);
        Color a = AppState::accent;
        LinearGradientBrush^ br = gcnew LinearGradientBrush(band, UiFx::Mix(a, Color::White, 0.78f), UiFx::Mix(a, Color::White, 0.94f), 0.0f);
        GraphicsPath^ p = UiFx::RoundPath(band, 22.0f);
        g->FillPath(br, p);
        g->SetClip(p);
        SolidBrush^ d1 = gcnew SolidBrush(Color::FromArgb(46, a));
        SolidBrush^ d2 = gcnew SolidBrush(Color::FromArgb(28, a));
        g->FillEllipse(d1, band.Right - 160.0f, band.Top - 50.0f, 140.0f, 140.0f);
        g->FillEllipse(d2, band.Right - 280.0f, band.Top + 38.0f, 110.0f, 110.0f);
        g->FillEllipse(d2, band.Right - 70.0f, band.Bottom - 28.0f, 60.0f, 60.0f);
        g->ResetClip();
        delete br; delete p; delete d1; delete d2;
    }

    // Kartın üstünde ince renk şeridi
    void MainScreen::PaintCardTop(Object^ sender, PaintEventArgs^ e)
    {
        Control^ c = safe_cast<Control^>(sender);
        int code = 0;
        if (!AppState::cardStripes->TryGetValue(c, code)) return;
        Color col = AppState::accent;
        if (code != 0) col = Color::FromArgb(code);
        SolidBrush^ b = gcnew SolidBrush(col);
        e->Graphics->FillRectangle(b, 0, 0, c->Width, 6);
        delete b;
    }

    // Rezervasyonlarım: hücreleri tablo çizmesin, satırı biz kart olarak çizeriz
    void MainScreen::OnResRowPrePaint(Object^ sender, DataGridViewRowPrePaintEventArgs^ e)
    {
        e->PaintParts = DataGridViewPaintParts::None;
    }

    void MainScreen::PaintResRow(Object^ sender, DataGridViewRowPostPaintEventArgs^ e)
    {
        DataGridView^ grid = safe_cast<DataGridView^>(sender);
        if (e->RowIndex < 0 || e->RowIndex >= grid->Rows->Count) return;
        DataGridViewRow^ row = grid->Rows[e->RowIndex];
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::ClearTypeGridFit;
        Rectangle rb = e->RowBounds;
        int width = grid->ClientSize.Width;
        for each (Control^ sc in grid->Controls)
        {
            VScrollBar^ vs = dynamic_cast<VScrollBar^>(sc);
            if (vs != nullptr && vs->Visible) width -= vs->Width;
        }
        SolidBrush^ bg = gcnew SolidBrush(grid->BackgroundColor);
        g->FillRectangle(bg, 0, rb.Y, width, rb.Height);
        delete bg;
        if (row->Tag == nullptr) return;
        int id = safe_cast<int>(row->Tag);
        SmartCampus::Reservation* r = g_resTree->search(id);
        if (r == nullptr) return;

        int type = TypeOfReservation(*r);
        Color tc = TypeColorOf(type);
        bool sel = row->Selected;
        bool hover = (e->RowIndex == AppState::hoverResRow);
        RectangleF card(6.0f, (float)rb.Y + 5.0f, (float)width - 12.0f, (float)rb.Height - 10.0f);
        GraphicsPath^ path = UiFx::RoundPath(card, 14.0f);
        Color fill = Color::White;
        if (sel) fill = UiFx::Mix(tc, Color::White, 0.88f);
        else if (hover) fill = UiFx::Mix(tc, Color::White, 0.95f);
        SolidBrush^ fb = gcnew SolidBrush(fill);
        g->FillPath(fb, path);
        Pen^ border = gcnew Pen(sel ? tc : UiFx::Mix(tc, Color::White, 0.72f), sel ? 2.0f : 1.2f);
        g->DrawPath(border, path);
        SolidBrush^ tb = gcnew SolidBrush(tc);
        g->SetClip(path);
        g->FillRectangle(tb, card.X, card.Y, 7.0f, card.Height);
        g->ResetClip();

        StringFormat^ mid = Centered();
        StringFormat^ one = OneLine();
        RectangleF icon(card.X + 20.0f, card.Y + (card.Height - 42.0f) / 2.0f, 42.0f, 42.0f);
        g->FillEllipse(tb, icon);
        System::Drawing::Font^ fGlyph = gcnew System::Drawing::Font(L"Segoe UI", 14.0f, FontStyle::Bold);
        g->DrawString(GlyphOf(type), fGlyph, Brushes::White, icon, mid);

        String^ st = StatusShort(r->status);
        Color sc = StatusColorOf(r->status);
        System::Drawing::Font^ fPill = gcnew System::Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Bold);
        SizeF ps = g->MeasureString(st, fPill);
        RectangleF pill(card.Right - ps.Width - 34.0f, card.Y + 12.0f, ps.Width + 20.0f, 24.0f);
        GraphicsPath^ pp = UiFx::RoundPath(pill, 12.0f);
        SolidBrush^ pb = gcnew SolidBrush(UiFx::Mix(sc, Color::White, 0.86f));
        g->FillPath(pb, pp);
        SolidBrush^ psb = gcnew SolidBrush(sc);
        g->DrawString(st, fPill, psb, pill, mid);

        String^ code = ToNet(r->facilityId);
        float tx = icon.Right + 16.0f;
        float tw = pill.Left - tx - 12.0f;
        System::Drawing::Font^ fTitle = gcnew System::Drawing::Font(L"Segoe UI", 10.5f, FontStyle::Bold);
        System::Drawing::Font^ fSub = gcnew System::Drawing::Font(L"Segoe UI", 9.0f);
        System::Drawing::Font^ fWhen = gcnew System::Drawing::Font(L"Segoe UI", 9.0f, FontStyle::Bold);
        SolidBrush^ navy = gcnew SolidBrush(UiTheme::Argb(24, 39, 71));
        SolidBrush^ gray = gcnew SolidBrush(UiTheme::Argb(90, 98, 130));
        g->DrawString(PlaceTitle(code), fTitle, navy, RectangleF(tx, card.Y + 10.0f, tw, 22.0f), one);
        g->DrawString(DayText(ResDay(id)) + L" \u00b7 " + Clock(r->startTimeMinutes) + L"\u2013" + Clock(r->endTimeMinutes) + L" \u00b7 " + code,
            fSub, gray, RectangleF(tx, card.Y + 32.0f, card.Right - tx - 16.0f, 20.0f), one);
        if (IsOpen(r->status))
        {
            SolidBrush^ wb = gcnew SolidBrush(UiFx::Mix(tc, UiTheme::Argb(24, 39, 71), 0.2f));
            g->DrawString(UntilText(id, r->startTimeMinutes, r->endTimeMinutes), fWhen, wb,
                RectangleF(tx, card.Y + 51.0f, card.Right - tx - 16.0f, 20.0f), one);
            delete wb;
        }
        delete path; delete fb; delete border; delete tb; delete mid; delete one; delete fGlyph; delete fPill;
        delete pp; delete pb; delete psb; delete fTitle; delete fSub; delete fWhen; delete navy; delete gray;
    }

    // Liste boşsa ortada renkli bir ipucu
    void MainScreen::PaintResEmpty(Object^ sender, PaintEventArgs^ e)
    {
        DataGridView^ grid = safe_cast<DataGridView^>(sender);
        if (grid->Rows->Count > 0) return;
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::ClearTypeGridFit;
        Color a = AppState::accent;
        float cx = grid->Width / 2.0f;
        float cy = grid->Height / 2.0f - 20.0f;
        SolidBrush^ ring = gcnew SolidBrush(AccentTint(a, 0.86f));
        g->FillEllipse(ring, cx - 30.0f, cy - 30.0f, 60.0f, 60.0f);
        SolidBrush^ ab = gcnew SolidBrush(a);
        System::Drawing::Font^ fPlus = gcnew System::Drawing::Font(L"Segoe UI", 20.0f, FontStyle::Bold);
        StringFormat^ mid = Centered();
        g->DrawString(L"+", fPlus, ab, RectangleF(cx - 30.0f, cy - 30.0f, 60.0f, 60.0f), mid);
        String^ t1;
        String^ t2;
        if (rdoResUpcoming->Checked)
        {
            t1 = L"Yakla\u015fan rezervasyonun yok";
            t2 = L"Soldaki \u201cYeni rezervasyon\u201d kart\u0131ndan birka\u00e7 t\u0131kla yer ay\u0131r.";
        }
        else
        {
            t1 = L"Ge\u00e7mi\u015f rezervasyonun yok";
            t2 = L"Tamamlanan rezervasyonlar\u0131n burada g\u00f6r\u00fcn\u00fcr.";
        }
        System::Drawing::Font^ f1 = gcnew System::Drawing::Font(L"Segoe UI", 11.0f, FontStyle::Bold);
        System::Drawing::Font^ f2 = gcnew System::Drawing::Font(L"Segoe UI", 9.0f);
        SolidBrush^ navy = gcnew SolidBrush(UiTheme::Argb(24, 39, 71));
        SolidBrush^ gray = gcnew SolidBrush(UiTheme::Argb(90, 98, 130));
        g->DrawString(t1, f1, navy, RectangleF(0.0f, cy + 38.0f, (float)grid->Width, 24.0f), mid);
        g->DrawString(t2, f2, gray, RectangleF(0.0f, cy + 62.0f, (float)grid->Width, 22.0f), mid);
        delete ring; delete ab; delete fPlus; delete mid; delete f1; delete f2; delete navy; delete gray;
    }

    void MainScreen::OnResCellEnter(Object^ sender, DataGridViewCellEventArgs^ e)
    {
        if (e->RowIndex == AppState::hoverResRow) return;
        AppState::hoverResRow = e->RowIndex;
        dgvMyReservations->Invalidate();
    }

    void MainScreen::OnResMouseLeave(Object^ sender, EventArgs^ e)
    {
        AppState::hoverResRow = -1;
        dgvMyReservations->Invalidate();
    }

    void MainScreen::OnMyResSelectionChanged(Object^ sender, EventArgs^ e)
    {
        if (AppState::filling || dgvMyReservations->SelectedRows->Count == 0) return;
        Object^ t = dgvMyReservations->SelectedRows[0]->Tag;
        if (t == nullptr) return;
        AppState::selectedResId = safe_cast<int>(t);
        RefreshCheckInCard();
        dgvMyReservations->Invalidate();
    }

    void MainScreen::RefreshCheckInCard()
    {
        int id = AppState::selectedResId;
        SmartCampus::Reservation* r = id > 0 ? g_resTree->search(id) : nullptr;
        if (r == nullptr || r->userId != *g_userId)
        {
            AppState::qrId = -1;
            lblCheckInPlace->Text = L"Listeden bir rezervasyon se\u00e7.";
            lblCheckInPinValue->Text = L"\u2013 \u2013 \u2013 \u2013";
            lblCheckInCountdown->Text = L"";
            btnDoCheckIn->Enabled = false;
            btnExtendRes->Enabled = false;
            btnCancelSelected->Enabled = false;
            panelQr->Invalidate();
            return;
        }
        // Binary Search: AVL'nin sıralı (in-order) listesinde rezervasyonu bul
        std::vector<SmartCampus::Reservation> sorted = g_resTree->getInOrderList();
        SmartCampus::AlgorithmMetrics m;
        int pos = SmartCampus::SortSearchEngine::binarySearch(sorted, r->reservationId, ResIdKey(), m);
        Measure(L"binary", String::Format(L"{0} kay\u0131t i\u00e7inde {1}. s\u0131rada \u00b7 {2} ad\u0131m", (int)sorted.size(), pos + 1, m.comparisons));

        AppState::qrId = id;
        DateTime day = ResDay(id);
        lblCheckInPlace->Text = String::Format(L"{0} \u00b7 {1} {2}\u2013{3}", NiceName(ToNet(r->facilityId)), DayText(day),
            Clock(r->startTimeMinutes), Clock(r->endTimeMinutes));
        lblCheckInPinValue->Text = Spaced(PinFor(id));
        bool open = IsOpen(r->status);
        bool pending = r->status == SmartCampus::ReservationStatus::PENDING_CHECKIN || r->status == SmartCampus::ReservationStatus::GHOST_REPORTED;
        btnDoCheckIn->Enabled = pending && day.Equals(DateTime::Today);
        btnExtendRes->Enabled = open && DateTime::Compare(day, DateTime::Today) >= 0;
        btnCancelSelected->Enabled = open;
        if (r->status == SmartCampus::ReservationStatus::ACTIVE) lblCheckInCountdown->Text = L"Check-in yap\u0131ld\u0131 \u2713";
        else if (!open) lblCheckInCountdown->Text = StatusText(r->status);
        else if (!day.Equals(DateTime::Today)) lblCheckInCountdown->Text = String::Format(L"Check-in\r\n{0} a\u00e7\u0131l\u0131r", DayText(day));
        panelQr->Invalidate();
    }

    void MainScreen::OnDoCheckIn(Object^ sender, EventArgs^ e)
    {
        if (AppState::selectedResId > 0) DoCheckIn(AppState::selectedResId);
    }

    void MainScreen::OnCancelSelected(Object^ sender, EventArgs^ e)
    {
        if (AppState::selectedResId > 0) DoCancel(AppState::selectedResId);
    }

    void MainScreen::OnExtendRes(Object^ sender, EventArgs^ e)
    {
        int selId = AppState::selectedResId;
        SmartCampus::Reservation* r = selId > 0 ? g_resTree->search(selId) : nullptr;
        if (r == nullptr) return;
        if (!IsOpen(r->status))
        {
            UiDialogs::Show(this, L"Uzat\u0131lamaz", L"Bu rezervasyon kapanm\u0131\u015f; yaln\u0131zca s\u00fcren ya da bekleyen rezervasyonlar uzat\u0131labilir.", 2);
            return;
        }
        auto it = g_waitlists->find(r->facilityId);
        if (it != g_waitlists->end() && !it->second.isEmpty())
        {
            UiDialogs::Show(this, L"Uzat\u0131lamaz", L"Daha fazla uzatamazs\u0131n\u0131z: bu alan i\u00e7in s\u0131rada bekleyen \u00f6\u011frenciler var.", 2);
            return;
        }
        int newEnd = r->endTimeMinutes + 30;
        if (newEnd > 23 * 60 + 59)
        {
            UiDialogs::Show(this, L"Uzat\u0131lamaz", L"Daha fazla uzatamazs\u0131n\u0131z: rezervasyon g\u00fcn sonunu ge\u00e7emez.", 2);
            return;
        }
        // Yoğun saat kuralı uzatmada da geçerli (eklenen 30 dk kontrol edilir)
        int oldEnd = r->endTimeMinutes;
        if (!(*g_users)[*g_userId].canBookAt(oldEnd, newEnd, (int)ResDay(r->reservationId).DayOfWeek))
        {
            UiDialogs::Show(this, L"Uzat\u0131lamaz", L"G\u00fcven puan\u0131n 40'\u0131n alt\u0131nda: hafta i\u00e7i 12:00\u201317:00 aras\u0131na uzat\u0131lamaz.", 2);
            return;
        }
        std::vector<SmartCampus::Reservation> all = g_resTree->getInOrderList();
        for (size_t i = 0; i < all.size(); i++)
        {
            const SmartCampus::Reservation& o = all[i];
            if (o.reservationId == r->reservationId || o.facilityId != r->facilityId || !IsOpen(o.status)) continue;
            if (!ResDay(o.reservationId).Equals(ResDay(r->reservationId))) continue;
            if (o.overlapsWith(r->endTimeMinutes, newEnd))
            {
                UiDialogs::Show(this, L"Uzat\u0131lamaz",
                    String::Format(L"Daha fazla uzatamazs\u0131n\u0131z: bu alan saat {0} itibar\u0131yla ba\u015fka bir \u00f6\u011frenci taraf\u0131ndan ayr\u0131lm\u0131\u015f.",
                        Clock(Math::Max(r->endTimeMinutes, o.startTimeMinutes))), 2);
                return;
            }
        }
        r->endTimeMinutes = newEnd;
        ShowToast(String::Format(L"Rezervasyonun {0}'e uzat\u0131ld\u0131.", Clock(newEnd)), false);
        RefreshMyReservations();
        RefreshActiveCard();
    }

    void MainScreen::RefreshWaitlist()
    {
        String^ item = nullptr;
        int pos = 0;
        for (auto it = g_waitlists->begin(); it != g_waitlists->end() && item == nullptr; ++it)
        {
            std::vector<SmartCampus::WaitlistEntry> v = it->second.toVector();
            for (size_t i = 0; i < v.size(); i++)
            {
                if (v[i].userId == *g_userId)
                {
                    item = NiceName(ToNet(it->first)) + L" \u00b7 istek " + Clock(v[i].requestTimeMinutes);
                    pos = (int)i + 1;
                    break;
                }
            }
        }
        if (item == nullptr)
        {
            lblWaitlistItem->Text = L"Bekleme listen bo\u015f.";
            lblWaitlistPos->Text = L"Dolu alanlarda s\u0131raya girebilirsin.";
            btnLeaveWaitlist->Enabled = false;
            return;
        }
        lblWaitlistItem->Text = item;
        if (pos == 1) lblWaitlistPos->Text = L"S\u0131radaki sensin! Yer bo\u015fal\u0131nca atan\u0131rs\u0131n.";
        else lblWaitlistPos->Text = String::Format(L"S\u0131rada {0}. ki\u015fisin", pos);
        btnLeaveWaitlist->Enabled = true;
    }

    void MainScreen::OnLeaveWaitlist(Object^ sender, EventArgs^ e)
    {
        bool removed = false;
        for (auto it = g_waitlists->begin(); it != g_waitlists->end(); ++it)
        {
            std::vector<SmartCampus::WaitlistEntry> v = it->second.toVector();
            it->second.clear();
            for (size_t i = 0; i < v.size(); i++)
            {
                if (v[i].userId == *g_userId) removed = true;
                else it->second.enqueue(v[i]);
            }
        }
        if (removed) ShowToast(L"Bekleme listesinden \u00e7\u0131kt\u0131n.", false);
        RefreshWaitlist();
    }

    void MainScreen::RefreshTrust()
    {
        int t = (*g_users)[*g_userId].trustScore;
        Color c = t >= 70 ? UiTheme::Argb(13, 118, 108) : (t >= 40 ? UiTheme::Argb(230, 160, 40) : UiTheme::Argb(240, 110, 70));
        UiFx::SetRing(ringTrust, t, c, L"puan", Convert::ToString(t), false);
        lblTrustRules->Text = TrustRulesText();
        tabReservations->Invalidate(false);   // sayfa başındaki "güven puanını yüksek tut" notu
        if (AppState::isAdmin) lblUserTrust->Text = L"Kurum y\u00f6neticisi";
        else if (AppState::isGuest) lblUserTrust->Text = String::Format(L"Misafir \u00b7 G\u00fcven {0}", t);
        else lblUserTrust->Text = String::Format(L"\u00d6\u011frenci \u00b7 G\u00fcven {0}", t);
    }

    void MainScreen::OnReportGhost(Object^ sender, EventArgs^ e)
    {
        String^ code = txtGhostCode->Text->Trim()->ToUpperInvariant();
        if (code->Length == 0)
        {
            UiDialogs::Show(this, L"Hayalet masa bildir", L"Masa veya alan kodunu yaz (\u00f6rnek: KUT-D01). Kod, masan\u0131n \u00fcst\u00fcndeki etikette yazar.", 2);
            return;
        }
        if (AppState::ghostActive && DateTime::Compare(AppState::ghostDeadline, DateTime::Now) > 0)
        {
            int left = Math::Max(1, (int)Math::Ceiling(AppState::ghostDeadline.Subtract(DateTime::Now).TotalMinutes));
            UiDialogs::Show(this, L"Bildirim yap\u0131lamaz",
                String::Format(L"Daha fazla bildirim yapamazs\u0131n\u0131z: {0} i\u00e7in verdi\u011fin bildirim s\u00fcr\u00fcyor (yakla\u015f\u0131k {1} dk kald\u0131).", AppState::ghostCode, left), 2);
            return;
        }
        std::string fac = ToStd(code);
        if (FindSpot(fac) == nullptr)
        {
            UiDialogs::Show(this, L"Hayalet masa bildir", String::Format(L"{0} diye bir masa ya da alan yok. Kodu masan\u0131n etiketinden kontrol et.", code), 2);
            return;
        }
        std::vector<SmartCampus::Reservation> all = g_resTree->getInOrderList();
        int target = -1;
        for (size_t i = 0; i < all.size(); i++)
        {
            if (all[i].facilityId == fac && IsOpen(all[i].status) && ResDay(all[i].reservationId).Equals(DateTime::Today) &&
                all[i].startTimeMinutes <= NowMinutes())
            {
                target = all[i].reservationId;
                break;
            }
        }
        if (target < 0)
        {
            UiDialogs::Show(this, L"Hayalet masa bildir",
                String::Format(L"{0} i\u00e7in \u015fu an s\u00fcren bir rezervasyon yok; yer zaten bo\u015f. Bildirime gerek yok, istersen hemen ay\u0131rabilirsin.", code), 0);
            return;
        }
        SmartCampus::Reservation* r = g_resTree->search(target);
        if (r->userId == *g_userId)
        {
            UiDialogs::Show(this, L"Hayalet masa bildir", L"Kendi rezervasyonunu bildiremezsin.", 2);
            return;
        }
        if (r->status == SmartCampus::ReservationStatus::ACTIVE)
        {
            UiDialogs::Show(this, L"Hayalet masa bildir",
                String::Format(L"{0} i\u00e7in check-in yap\u0131lm\u0131\u015f; yer \u015fu an kullan\u0131l\u0131yor. Ama\u00e7 d\u0131\u015f\u0131 kullan\u0131m varsa k\u00fct\u00fcphane g\u00f6revlisine haber ver.", code), 0);
            return;
        }
        if (!g_ghost->reportGhostDesk(target, NowMinutes(), *g_resTree))
        {
            UiDialogs::Show(this, L"Bildirim yap\u0131lamaz", L"Daha fazla bildirim yapamazs\u0131n\u0131z: bu yer i\u00e7in zaten bir bildirim var.", 2);
            return;
        }
        AppState::ghostActive = true;
        AppState::ghostResId = target;
        AppState::ghostCode = code;
        AppState::ghostDeadline = DateTime::Now.AddMinutes(10);
        Measure(L"heap", String::Format(L"ihbar sayac\u0131 eklendi \u00b7 {0} saya\u00e7 izleniyor \u00b7 O(log n)", g_ghost->getWatchedCount()));
        ShowToast(L"Bildirim al\u0131nd\u0131. Sahibi 10 dk i\u00e7inde check-in yapmazsa yer bo\u015fa \u00e7\u0131kar.", false);
        AddNotification(String::Format(L"{0} i\u00e7in hayalet masa bildirimin al\u0131nd\u0131.", code));
        txtGhostCode->Text = L"";
    }

    // =================================================================
    //  GELİŞTİRİCİ VE YÖNETİM PANELİ (müşteri görmez)
    // =================================================================
    static cli::array<cli::array<String^>^>^ BigOTable()
    {
        return gcnew cli::array<cli::array<String^>^> {
            gcnew cli::array<String^> { L"avl", L"Rezervasyon ekle / ara", L"AVL a\u011fac\u0131", L"O(log n)", L"O(log n)", L"O(n)" },
            gcnew cli::array<String^> { L"trie", L"Arama \u00f6nerisi", L"Trie", L"O(L)", L"O(L + K)", L"O(128\u00b7L\u00b7n)" },
            gcnew cli::array<String^> { L"dijkstra", L"En k\u0131sa y\u00fcr\u00fcme rotas\u0131", L"Graf + Dijkstra", L"O((V+E) log V)", L"O((V+E) log V)", L"O(V+E)" },
            gcnew cli::array<String^> { L"astar", L"Hedefe y\u00f6nelik rota", L"A* (ku\u015f u\u00e7u\u015fu sezgisi)", L"O((V+E) log V)", L"O((V+E) log V)", L"O(V)" },
            gcnew cli::array<String^> { L"quick", L"\u0130lan / kapasite s\u0131ralama", L"QuickSort", L"O(n log n)", L"O(n\u00b2)", L"O(log n)" },
            gcnew cli::array<String^> { L"merge", L"Kronolojik s\u0131ralama", L"MergeSort", L"O(n log n)", L"O(n log n)", L"O(n)" },
            gcnew cli::array<String^> { L"heapsort", L"S\u0131ralama yar\u0131\u015f\u0131", L"HeapSort", L"O(n log n)", L"O(n log n)", L"O(1)" },
            gcnew cli::array<String^> { L"binary", L"S\u0131ral\u0131 listede arama", L"Binary Search", L"O(log n)", L"O(log n)", L"O(1)" },
            gcnew cli::array<String^> { L"stack", L"Geri al (Undo)", L"Y\u0131\u011f\u0131n (Stack)", L"O(1)", L"O(1)", L"O(n)" },
            gcnew cli::array<String^> { L"queue", L"Bekleme listesi", L"Kuyruk (Queue)", L"O(1)", L"O(1)", L"O(n)" },
            gcnew cli::array<String^> { L"pq", L"S\u0131nav haftas\u0131 \u00f6nceli\u011fi", L"Max-Heap", L"O(log n)", L"O(log n)", L"O(n)" },
            gcnew cli::array<String^> { L"heap", L"Hayalet masa sayac\u0131", L"Min-Heap", L"O(log n)", L"O(log n)", L"O(n)" },
            gcnew cli::array<String^> { L"barter", L"Takas zinciri arama", L"Y\u00f6nl\u00fc graf + DFS", L"O(V+E)", L"O(V\u00b7E)", L"O(V+E)" },
            gcnew cli::array<String^> { L"hash", L"Kullan\u0131c\u0131 / ilan / nokta bulma", L"Hash tablosu (zincirleme)", L"O(1)", L"O(n)", L"O(n)" },
            gcnew cli::array<String^> { L"filter", L"Uyum puan\u0131 + s\u0131ralama", L"SensoryFilter", L"O(n log n)", L"O(n\u00b2)", L"O(n)" }
        };
    }

    void MainScreen::RefreshDevTable()
    {
        cli::array<cli::array<String^>^>^ t = BigOTable();
        dgvBigO->Rows->Clear();
        for (int i = 0; i < t->Length; i++)
        {
            String^ measured = L"\u2014";
            String^ v = nullptr;
            if (AppState::measured->TryGetValue(t[i][0], v)) measured = v;
            dgvBigO->Rows->Add(t[i][1], t[i][2], t[i][3], t[i][4], t[i][5], measured);
        }
    }

    void MainScreen::OnRunRace(Object^ sender, EventArgs^ e)
    {
        int sizes[3] = { 1000, 10000, 100000 };
        int n = sizes[Math::Max(0, Math::Min(2, cmbRaceSize->SelectedIndex))];
        int kind = Math::Max(0, cmbRaceData->SelectedIndex);   // 0 rastgele, 1 sıralı, 2 hepsi aynı

        std::vector<int> data(n);
        Random^ rnd = gcnew Random(42);
        for (int i = 0; i < n; i++)
            data[i] = (kind == 0) ? rnd->Next(0, 1000000) : (kind == 1 ? i : 7);

        this->Cursor = Cursors::WaitCursor;
        // 3 yollu QuickSort: hepsi aynı veride bile O(n); küçük taraf özyinelenir -> yığın taşmaz
        int qsN = n;
        std::vector<int> a(data.begin(), data.begin() + qsN);
        SmartCampus::AlgorithmMetrics mq = SmartCampus::SortSearchEngine::quickSort(a, IntLess());

        std::vector<int> b = data;
        SmartCampus::AlgorithmMetrics mm = SmartCampus::SortSearchEngine::mergeSort(b, IntLess());

        std::vector<int> c = data;
        SmartCampus::AlgorithmMetrics mh = SmartCampus::SortSearchEngine::heapSort(c, IntLess());
        this->Cursor = Cursors::Default;

        AppState::raceDone = true;
        AppState::raceN = n;
        AppState::raceQsN = qsN;
        AppState::raceQs = mq.elapsedMicroseconds;
        AppState::raceMs = mm.elapsedMicroseconds;
        AppState::raceHs = mh.elapsedMicroseconds;
        AppState::raceHsCmp = mh.comparisons;
        AppState::raceQsCmp = mq.comparisons;
        AppState::raceMsCmp = mm.comparisons;

        Measure(L"quick", String::Format(L"n={0} \u00b7 {1:0.0} ms \u00b7 {2:N0} kar\u015f\u0131la\u015ft\u0131rma", qsN, mq.elapsedMicroseconds / 1000.0, mq.comparisons));
        Measure(L"merge", String::Format(L"n={0} \u00b7 {1:0.0} ms \u00b7 {2:N0} kar\u015f\u0131la\u015ft\u0131rma", n, mm.elapsedMicroseconds / 1000.0, mm.comparisons));
        Measure(L"heapsort", String::Format(L"n={0} \u00b7 {1:0.0} ms \u00b7 {2:N0} kar\u015f\u0131la\u015ft\u0131rma", n, mh.elapsedMicroseconds / 1000.0, mh.comparisons));
        panelRaceChart->Invalidate();
    }

    void MainScreen::OnAvlTest(Object^ sender, EventArgs^ e)
    {
        SmartCampus::AVLTree<int, int> tree;
        System::Diagnostics::Stopwatch^ sw = System::Diagnostics::Stopwatch::StartNew();
        for (int i = 0; i < 10000; i++) tree.insert(i, i);   // sıralı ekleme: dengesiz BST için en kötü durum
        sw->Stop();
        tree.search(7777);
        lblDsDemoResult->Text = String::Format(
            L"AVL \u00b7 10.000 s\u0131ral\u0131 anahtar \u00b7 y\u00fckseklik {0} (log2 n \u2248 13,3) \u00b7 {1:N0} d\u00f6n\u00fc\u015f \u00b7 {2:0.0} ms\r\n"
            L"Arama(7777): {3} kar\u015f\u0131la\u015ft\u0131rma. Dengesiz bir BST'de y\u00fckseklik 10.000 olurdu.",
            tree.height(), tree.getTotalRotations(), sw->Elapsed.TotalMilliseconds, tree.getLastOpComparisons());
        Measure(L"avl", String::Format(L"10.000 ekleme \u00b7 y\u00fckseklik {0} \u00b7 {1} kar\u015f\u0131la\u015ft\u0131rmada arama", tree.height(), tree.getLastOpComparisons()));
    }

    void MainScreen::OnTrieTest(Object^ sender, EventArgs^ e)
    {
        std::vector<std::string> s = g_trie->getAutocompleteSuggestions("ku", 8);
        int steps = g_trie->getLastOpSteps();
        System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();
        for (size_t i = 0; i < s.size(); i++)
        {
            if (i > 0) sb->Append(L", ");
            sb->Append(ToNet(s[i]));
        }
        lblDsDemoResult->Text = String::Format(L"Trie \u00b7 \"ku\" \u00f6neki \u00b7 {0} d\u00fc\u011f\u00fcm gezildi \u00b7 {1} kelime dizinde\r\n{2}",
            steps, g_trie->getWordCount(), sb->ToString());
        Measure(L"trie", String::Format(L"\"ku\" \u00b7 {0} ad\u0131m \u00b7 {1} \u00f6neri", steps, (int)s.size()));
    }

    void MainScreen::OnDijkstraTest(Object^ sender, EventArgs^ e)
    {
        SmartCampus::RouteResult r = g_campus->findShortestPath("ANA-GIRIS", "KUTUPHANE");
        SmartCampus::RouteResult acc = g_campus->findShortestPath("ANA-GIRIS", "KUTUPHANE", true);
        SmartCampus::RouteResult star = g_campus->findShortestPathAStar("ANA-GIRIS", "KUTUPHANE");
        System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();
        for (size_t i = 0; i < r.path.size(); i++)
        {
            if (i > 0) sb->Append(L" \u2192 ");
            sb->Append(ToNet(r.path[i]));
        }
        lblDsDemoResult->Text = String::Format(
            L"Dijkstra \u00b7 {0}\r\n{1:0} m \u00b7 {2} sn y\u00fcr\u00fcme \u00b7 {3} d\u00fc\u011f\u00fcm \u00b7 {4:0.0} \u00b5s \u00b7 engelsiz rota: {5:0} m\r\n"
            L"A* \u00b7 {6:0} m \u00b7 {7} d\u00fc\u011f\u00fcm \u00b7 {8:0.0} \u00b5s \u00b7 sezgi: ku\u015f u\u00e7u\u015fu \u00d7 {9:0.00} (asla fazla tahmin etmez)",
            sb->ToString(), r.totalDistance, r.totalSeconds, r.visitedNodes, r.elapsedMicros, acc.totalDistance,
            star.totalDistance, star.visitedNodes, star.elapsedMicros, g_campus->getHeuristicScale());
        Measure(L"dijkstra", String::Format(L"{0} d\u00fc\u011f\u00fcm \u00b7 {1:0.0} \u00b5s", r.visitedNodes, r.elapsedMicros));
        Measure(L"astar", String::Format(L"{0} d\u00fc\u011f\u00fcm \u00b7 {1:0.0} \u00b5s (Dijkstra: {2} d\u00fc\u011f\u00fcm)", star.visitedNodes, star.elapsedMicros, r.visitedNodes));
    }

    void MainScreen::OnSaveAdmin(Object^ sender, EventArgs^ e)
    {
        String^ domain = txtDomain->Text->Trim()->ToLowerInvariant()->TrimStart(gcnew cli::array<wchar_t> { L'@' });
        if (domain->Length < 4 || !domain->Contains(L".") || domain->Contains(L" "))
        {
            ShowToast(L"Ge\u00e7erli bir alan ad\u0131 yaz (\u00f6rnek: ismu.edu.tr).", false);
            return;
        }
        AccountRules::SetSetting(L"domain", domain);
        AccountRules::SetSetting(L"checkinLimit", Convert::ToString(Decimal::ToInt32(numCheckinLimit->Value)));
        AccountRules::SetSetting(L"penalty", Convert::ToString(Decimal::ToInt32(numPenalty->Value)));
        g_ghost->setPenaltyPoints(Decimal::ToInt32(numPenalty->Value));
        g_ghost->setCheckInLimit(Decimal::ToInt32(numCheckinLimit->Value));
        AccountRules::SetSetting(L"maxRes", Convert::ToString(Decimal::ToInt32(numMaxRes->Value)));
        AccountRules::SetSetting(L"cycleLimit", Convert::ToString(Decimal::ToInt32(numCycleLimit->Value)));
        AccountRules::SetSetting(L"examWeek", Convert::ToString(chkExamWeek->Checked ? 1 : 0));
        AccountRules::SetSetting(L"guestAccess", Convert::ToString(chkGuestAccess->Checked ? 1 : 0));
        AccountRules::SetSetting(L"statusBar", Convert::ToString(chkShowStatusBar->Checked ? 1 : 0));
        txtDomain->Text = domain;
        lblAdminSaved->Text = String::Format(L"Kaydedildi \u00b7 {0:HH:mm}", DateTime::Now);
        lblTrustRules->Text = TrustRulesText();
        int reordered = ApplyExamPriority();
        if (chkExamWeek->Checked) Measure(L"pq", String::Format(L"{0} bekleme listesi \u00f6ncelik s\u0131ras\u0131na dizildi", reordered));
        RefreshWaitlist();
        panelStatus->Visible = AppState::devMode && chkShowStatusBar->Checked;
        RefreshStats();
        RefreshUpcoming();
        ShowToast(L"Kurum ayarlar\u0131 kaydedildi.", false);
    }

    // Okul kendi kampüsünü kurar: plan resmi, binalar, yollar, masa / oda sayıları
    void MainScreen::OnCampusSetup(Object^ sender, EventArgs^ e)
    {
        CampusSetupForm^ f = gcnew CampusSetupForm();
        f->ShowDialog(this);
        if (!f->Saved) return;
        ModernDialog^ d = gcnew ModernDialog(L"Kamp\u00fcs Kurulumu", L"Harita kaydedildi", (wchar_t)0xE707, UiStyle::Accent(), 440, 70);
        d->AddText(L"Yeni harita ve alanlar uygulama yeniden a\u00e7\u0131l\u0131nca herkes i\u00e7in g\u00f6r\u00fcn\u00fcr. \u015eimdi yeniden ba\u015flat\u0131ls\u0131n m\u0131?",
            28, d->BodyTop - 4, 384, 60, 10.0f, false, UiStyle::Navy());
        PillButton^ yes = d->AddButton(L"Yeniden ba\u015flat", true, System::Windows::Forms::DialogResult::OK);
        PillButton^ later = d->AddButton(L"Sonra", false, System::Windows::Forms::DialogResult::Cancel);
        d->AcceptButton = yes;
        d->CancelButton = later;
        bool restart = d->ShowDialog(this) == System::Windows::Forms::DialogResult::OK;
        delete d;
        if (!restart) return;
        SaveAllData();
        System::Diagnostics::Process::Start(Application::ExecutablePath, L"--gui");
        Application::Exit();
    }

    // =================================================================
    //  SORUNLAR LİSTESİ (9 Aralık): ana sayfa kartları, rezervasyon
    //  düzeni, takas kartları, güven notu, yönetici duyuru / saatler
    // =================================================================

    // Ana sayfa sağ sütun kartlarındaki tıklamalar
    void MainScreen::OnHomeCardAction(Object^ sender, String^ action)
    {
        if (String::Equals(action, L"post") || String::Equals(action, L"all"))
        {
            OnAdminAnnounce(sender, EventArgs::Empty);   // Duyurular sayfasını açar
            return;
        }
        if (action->StartsWith(L"del:"))
        {
            if (!AppState::isAdmin) return;
            int index = 0;
            if (!Int32::TryParse(action->Substring(4), index)) return;
            List<String^>^ list = CampusNotes::LoadAnnouncements();
            if (index < 0 || index >= list->Count) return;
            ModernDialog^ d = gcnew ModernDialog(L"Duyuruyu kald\u0131r", L"\u00d6\u011frenciler art\u0131k bu duyuruyu g\u00f6rmeyecek",
                (wchar_t)0xE74D, UiTheme::Coral(), 440, 70);
            d->AddText(L"\u201c" + CampusNotes::TextOf(list[index]) + L"\u201d", 28, d->BodyTop - 4, 384, 60, 10.0f, false, UiStyle::Navy());
            PillButton^ yes = d->AddButton(L"Kald\u0131r", true, System::Windows::Forms::DialogResult::OK);
            PillButton^ no = d->AddButton(L"Vazge\u00e7", false, System::Windows::Forms::DialogResult::Cancel);
            d->AcceptButton = yes;
            d->CancelButton = no;
            bool ok = d->ShowDialog(this) == System::Windows::Forms::DialogResult::OK;
            delete d;
            if (!ok) return;
            CampusNotes::RemoveAnnouncement(index);
            if (AppState::announceCard != nullptr) AppState::announceCard->Reload();
            ShowToast(L"Duyuru kald\u0131r\u0131ld\u0131.", false);
            return;
        }
        if (String::Equals(action, L"book-group"))
        {
            if (AppState::isGuest)
            {
                ShowToast(L"Misafir hesaplar\u0131 grup odas\u0131 ay\u0131ramaz; k\u00fct\u00fcphane masas\u0131 se\u00e7ebilirsin.", false);
                cmbResType->SelectedIndex = 1;
            }
            else cmbResType->SelectedIndex = 2;   // Grup odası
            SetActiveNav(3);
            ShowToast(L"G\u00fcn ve saati se\u00e7ip Uygun Yer Bul'a bas.", false);
        }
    }

    // Duyurular: yönetici araçlarından ya da ana sayfa kartından sayfaya geçiş
    void MainScreen::OnAdminAnnounce(Object^ sender, EventArgs^ e)
    {
        SetActiveNav(5);
        if (AppState::isAdmin && AppState::annBox != nullptr) AppState::annBox->Focus();
    }

    // Üst menüdeki "Duyurular" sayfası (sekme 5): başlık, yöneticiye yazma kutusu, bütün duyurular
    void MainScreen::BuildAnnouncementsPage()
    {
        float k = AppState::uiScale;
        TabPage^ page = gcnew TabPage(L"Duyurular");
        page->UseVisualStyleBackColor = false;
        page->BackColor = tabReservations->BackColor;
        page->AutoScroll = true;
        tabMain->TabPages->Add(page);
        UiFx::SetDoubleBuffered(page);
        page->Paint += gcnew PaintEventHandler(this, &MainScreen::PaintPageBand);
        AppState::annPage = page;

        Label^ title = gcnew Label();
        title->AutoSize = true;
        title->Font = lblResPageTitle->Font;
        title->ForeColor = lblResPageTitle->ForeColor;
        title->BackColor = Color::Transparent;
        title->Text = L"Duyurular";
        title->Location = lblResPageTitle->Location;
        page->Controls->Add(title);

        Label^ info = gcnew Label();
        info->AutoSize = true;
        info->Font = lblResPageInfo->Font;
        info->ForeColor = lblResPageInfo->ForeColor;
        info->BackColor = Color::Transparent;
        info->Text = L"Okul y\u00f6netiminin duyurular\u0131. Yeni duyuruyu yaln\u0131zca kurum y\u00f6neticisi yazabilir.";
        info->Location = lblResPageInfo->Location;
        page->Controls->Add(info);

        int left = cardNewRes->Left;
        int width = cardCheckIn->Right - cardNewRes->Left;

        // Yönetici: yeni duyuru kutusu (öğrencide gizli)
        Panel^ comp = gcnew Panel();
        comp->BackColor = Color::White;
        comp->Tag = L"panel";
        comp->Bounds = Rectangle(left, cardNewRes->Top, width, (int)(150 * k));
        page->Controls->Add(comp);

        Label^ ct = gcnew Label();
        ct->AutoSize = true;
        ct->Font = lblNewResTitle->Font;
        ct->ForeColor = lblNewResTitle->ForeColor;
        ct->Text = L"Yeni duyuru yaz";
        ct->Location = lblNewResTitle->Location;
        comp->Controls->Add(ct);

        TextBox^ box = gcnew TextBox();
        box->Font = txtGhostCode->Font;
        box->ForeColor = txtGhostCode->ForeColor;
        box->BackColor = txtGhostCode->BackColor;
        box->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
        box->MaxLength = 160;
        int pad = lblNewResTitle->Left;
        int btnW = (int)(160 * k);
        box->Bounds = Rectangle(pad, (int)(64 * k), width - 2 * pad - btnW - (int)(14 * k), txtGhostCode->Height);
        box->TextChanged += gcnew EventHandler(this, &MainScreen::OnAnnounceTyped);
        box->KeyDown += gcnew KeyEventHandler(this, &MainScreen::OnAnnounceKeyDown);
        comp->Controls->Add(box);

        Button^ post = gcnew Button();
        post->Text = L"Yay\u0131nla";
        post->Font = btnFindSlots->Font;
        post->FlatStyle = FlatStyle::Flat;
        post->FlatAppearance->BorderSize = 0;
        post->UseVisualStyleBackColor = false;
        post->BackColor = UiTheme::Argb(13, 118, 108);   // tema rengi (tema değişince o da değişir)
        post->ForeColor = Color::White;
        int bh = (int)(42 * k);
        post->Bounds = Rectangle(box->Right + (int)(14 * k), box->Top + (box->Height - bh) / 2, btnW, bh);
        post->Click += gcnew EventHandler(this, &MainScreen::OnAnnouncePost);
        comp->Controls->Add(post);

        Label^ cnt = gcnew Label();
        cnt->AutoSize = true;
        cnt->Font = lblResDate->Font;
        cnt->ForeColor = UiTheme::Argb(107, 114, 128);
        cnt->Text = L"0/160 \u00b7 \u00d6\u011frenciler bu duyuruyu ana sayfada en \u00fcstte ve bu sayfada g\u00f6r\u00fcr. Enter'a bas\u0131nca da yay\u0131nlan\u0131r.";
        cnt->Location = Point(pad, box->Bottom + (int)(16 * k));
        comp->Controls->Add(cnt);
        comp->Visible = false;
        AppState::annComposer = comp;
        AppState::annBox = box;
        AppState::annCount = cnt;

        // Bütün duyurular (en yenisi üstte)
        AnnounceBoard^ board = gcnew AnnounceBoard();
        board->K = k;
        board->Bounds = Rectangle(left, cardNewRes->Top, width, (int)(200 * k));
        board->CardClicked += gcnew CardActionHandler(this, &MainScreen::OnHomeCardAction);
        page->Controls->Add(board);
        AppState::annBoard = board;
    }

    // Ana sayfa kartını ve Duyurular sayfasını yeniler
    void MainScreen::RefreshAnnouncements()
    {
        if (AppState::announceCard != nullptr)
        {
            AppState::announceCard->CanPost = AppState::isAdmin;
            AppState::announceCard->Reload();
        }
        AnnounceBoard^ b = AppState::annBoard;
        Panel^ comp = AppState::annComposer;
        if (b == nullptr || comp == nullptr) return;
        comp->Visible = AppState::isAdmin;
        b->CanDelete = AppState::isAdmin;
        b->Reload();
        int top = comp->Top;
        if (comp->Visible) top = comp->Bottom + (int)(16 * AppState::uiScale);
        b->Top = top;
        b->Height = b->NeededHeight();
        b->Invalidate();
    }

    void MainScreen::OnAnnouncePost(Object^ sender, EventArgs^ e)
    {
        if (!AppState::isAdmin || AppState::annBox == nullptr) return;
        String^ v = AppState::annBox->Text->Trim();
        if (v->Length < 5)
        {
            UiDialogs::Show(this, L"Duyuru", L"Biraz daha a\u00e7\u0131k yaz (en az 5 karakter).", 2);
            AppState::annBox->Focus();
            return;
        }
        CampusNotes::AddAnnouncement(v);
        AppState::annBox->Text = L"";
        RefreshAnnouncements();
        AddNotification(L"Duyuru yay\u0131nland\u0131: " + v);
        ShowToast(L"Duyuru yay\u0131nland\u0131; \u00f6\u011frenciler ana sayfada ve Duyurular sayfas\u0131nda g\u00f6recek.", false);
    }

    void MainScreen::OnAnnounceTyped(Object^ sender, EventArgs^ e)
    {
        if (AppState::annCount == nullptr || AppState::annBox == nullptr) return;
        AppState::annCount->Text = String::Format(L"{0}/160 \u00b7 \u00d6\u011frenciler bu duyuruyu ana sayfada en \u00fcstte ve bu sayfada g\u00f6r\u00fcr. Enter'a bas\u0131nca da yay\u0131nlan\u0131r.",
            AppState::annBox->Text->Length);
    }

    void MainScreen::OnAnnounceKeyDown(Object^ sender, KeyEventArgs^ e)
    {
        if (e->KeyCode == Keys::Enter)
        {
            e->Handled = true;
            e->SuppressKeyPress = true;
            OnAnnouncePost(sender, e);
        }
    }

    // Yönetici: tek hesapla takas zinciri denemek için öğrenci listesindeki deneme öğrencileri
    // (2026002–2026005) adına örnek ilanlar. Kendi hesabınla "Kitap ver, Suluk iste" yazınca
    // Ahmet ve Zeynep ile 3'lü zincir; "Kulaklık ver, Suluk iste" yazınca Ahmet ile 2'li zincir kapanır.
    void MainScreen::OnAdminSeedListings(Object^ sender, EventArgs^ e)
    {
        cli::array<String^>^ owners = gcnew cli::array<String^> { L"2026002", L"2026003", L"2026004", L"2026005" };
        cli::array<String^>^ names = gcnew cli::array<String^> { L"Ahmet Y.", L"Zeynep K.", L"Mert D.", L"Selin A." };
        cli::array<String^>^ gives = gcnew cli::array<String^> { L"Suluk", L"Kulakl\u0131k", L"Hesap makinesi", L"Powerbank" };
        cli::array<String^>^ wants = gcnew cli::array<String^> { L"Kulakl\u0131k", L"Kitap", L"Powerbank", L"Ders notu" };
        std::vector<SmartCampus::BarterItem> all = g_barter->getAllListings();
        int added = 0;
        for (int i = 0; i < owners->Length; i++)
        {
            std::string owner = ToStd(owners[i]);
            bool has = false;
            for (size_t j = 0; j < all.size(); j++)
                if (all[j].ownerUserId == owner && all[j].state == SmartCampus::EscrowState::WAITING_FOR_CYCLE) has = true;
            if (has) continue;
            AddListing(g_nextItemId++, owner, names[i], gives[i], wants[i]);
            AddSearch(gives[i] + L" (takas)", L"item:" + gives[i]);
            added++;
        }
        SaveAllData();
        RefreshMarket();
        RefreshStats();
        String^ msg;
        if (added == 0) msg = L"Deneme ilanlar\u0131 zaten havuzda (A\u00e7\u0131k ilanlar listesinde g\u00f6r\u00fcn\u00fcr).";
        else msg = String::Format(L"{0} deneme ilan\u0131 havuza eklendi (Ahmet, Zeynep, Mert, Selin ad\u0131na).", added);
        UiDialogs::Show(this, L"Deneme ilanlar\u0131", msg + L"\r\n\r\n\u015eimdi kendi hesab\u0131nla gir ve Takas sayfas\u0131nda dene:\r\n"
            L"\u2022 Kitap ver, Suluk iste \u2192 3'l\u00fc zincir (Ahmet ve Zeynep ile)\r\n"
            L"\u2022 Kulakl\u0131k ver, Suluk iste \u2192 2'li zincir (Ahmet ile)\r\n"
            L"\u2022 Ders notu ver, Hesap makinesi iste \u2192 3'l\u00fc zincir (Mert ve Selin ile)", 1);
    }

    // Yönetici: kütüphane ve yemekhane saatleri (hafta içi / hafta sonu)
    void MainScreen::OnAdminHours(Object^ sender, EventArgs^ e)
    {
        GridDialog^ d = gcnew GridDialog(L"A\u00e7\u0131l\u0131\u015f saatleri",
            L"Ana sayfadaki saat kart\u0131nda g\u00f6r\u00fcn\u00fcr \u00b7 \u00f6rnek: 08:00-23:00 ya da 11:30-14:00, 16:30-19:00 ya da Kapal\u0131",
            (wchar_t)0xE823, 680, 140, gcnew cli::array<String^> { L"Yer", L"Hafta i\u00e7i", L"Hafta sonu" }, true);
        d->Grid->AllowUserToAddRows = false;
        d->Grid->AllowUserToDeleteRows = false;
        d->AddRow(gcnew cli::array<String^> { L"K\u00fct\u00fcphane", CampusNotes::Hours(L"kutuphane", false), CampusNotes::Hours(L"kutuphane", true) });
        d->AddRow(gcnew cli::array<String^> { L"Yemekhane", CampusNotes::Hours(L"yemekhane", false), CampusNotes::Hours(L"yemekhane", true) });
        d->Grid->Columns[0]->ReadOnly = true;
        d->Grid->Columns[0]->FillWeight = 60;
        d->AddButton(L"Kaydet", true, System::Windows::Forms::DialogResult::OK);
        d->AddButton(L"Vazge\u00e7", false, System::Windows::Forms::DialogResult::Cancel);
        d->AcceptButton = nullptr;
        if (d->ShowDialog(this) == System::Windows::Forms::DialogResult::OK)
        {
            List<cli::array<String^>^>^ rows = d->Rows();
            cli::array<String^>^ keys = gcnew cli::array<String^> { L"kutuphane", L"yemekhane" };
            String^ bad = nullptr;
            for (int i = 0; i < rows->Count && i < 2; i++)
            {
                if (!CampusNotes::ValidHours(rows[i][1]) || !CampusNotes::ValidHours(rows[i][2]))
                {
                    bad = rows[i][0];
                    continue;
                }
                CampusNotes::SetHours(keys[i], false, rows[i][1]);
                CampusNotes::SetHours(keys[i], true, rows[i][2]);
            }
            if (bad != nullptr)
                UiDialogs::Show(this, L"A\u00e7\u0131l\u0131\u015f saatleri", bad + L" i\u00e7in saat bi\u00e7imi anla\u015f\u0131lmad\u0131. \u00d6rnek: 08:00-23:00 ya da Kapal\u0131.", 2);
            else ShowToast(L"A\u00e7\u0131l\u0131\u015f saatleri kaydedildi.", false);
            if (AppState::hoursCard != nullptr) AppState::hoursCard->Invalidate();
        }
        delete d;
    }

    // Ortak çalışma odası: şu an kütüphanede / grup odalarında oturanlar (kendin hariç)
    void MainScreen::RefreshStudyRoom()
    {
        if (AppState::studyCard == nullptr || g_resTree == nullptr || g_userId == nullptr) return;
        List<cli::array<String^>^>^ rows = gcnew List<cli::array<String^>^>();
        int now = NowMinutes();
        std::vector<SmartCampus::Reservation> all = g_resTree->getInOrderList();
        for (size_t i = 0; i < all.size(); i++)
        {
            const SmartCampus::Reservation& r = all[i];
            if (r.userId == *g_userId) continue;
            if (!ResDay(r.reservationId).Equals(DateTime::Today)) continue;
            if (r.startTimeMinutes > now || r.endTimeMinutes <= now) continue;
            if (r.status != SmartCampus::ReservationStatus::ACTIVE && r.status != SmartCampus::ReservationStatus::PENDING_CHECKIN) continue;
            SmartCampus::FacilityNode* f = FindSpot(r.facilityId);
            if (f == nullptr || f->type != SmartCampus::FacilityType::LIBRARY_DESK) continue;
            String^ name = L"Bir \u00f6\u011frenci";
            SmartCampus::HashTable<std::string, SmartCampus::User>::const_iterator it = g_users->find(r.userId);
            if (it != g_users->end()) name = AccountRules::MaskedName(ToNet(it->second.fullName));
            String^ where = NiceName(ToNet(r.facilityId));
            String^ until = L"biti\u015f " + Clock(r.endTimeMinutes);
            rows->Add(gcnew cli::array<String^> { name, where, until });
        }
        AppState::studyCard->SetPeople(rows);
    }

    // Takas zinciri ve boş çalışma odası çizimi için yumuşak animasyon (25 kare/sn)
    void MainScreen::OnChainTick(Object^ sender, EventArgs^ e)
    {
        AppState::chainPhase += 0.06f;
        if (AppState::chainPhase > 628.3185f) AppState::chainPhase -= 628.3185f;
        if (!this->Visible || this->WindowState == FormWindowState::Minimized) return;
        if (tabMain->SelectedTab == tabBarter)
        {
            if (panelCycleViz->Visible) panelCycleViz->Invalidate();
        }
        else if (tabMain->SelectedTab == tabHome && AppState::studyCard != nullptr && AppState::studyCard->IsEmpty())
        {
            AppState::studyCard->phase = AppState::chainPhase;
            AppState::studyCard->Invalidate();
        }
    }

    // Alan türü değişince: Ortam (Sessiz / Fısıltı / Grup / Priz) yalnızca kütüphane masasında
    void MainScreen::OnResTypeChanged(Object^ sender, EventArgs^ e)
    {
        LayoutNewRes();
    }

    void MainScreen::LayoutNewRes()
    {
        bool library = (cmbResType->SelectedIndex == 1);   // "Kütüphane masası"
        for each (Control^ c in AppState::ortamControls) c->Visible = library;
        chkResWindow->Visible = false;
        if (!library) chkResOutlet->Checked = false;
        int top = library ? rdoQuiet->Bottom + 17 : lblNoise->Top;
        btnFindSlots->Top = top;
        int newH = btnFindSlots->Bottom + 13;
        if (cardNewRes->Height != newH)
        {
            int bottom = cardMyRes->Bottom;
            cardNewRes->Height = newH;
            cardMyRes->Top = cardNewRes->Bottom + 15;
            cardMyRes->Height = bottom - cardMyRes->Top;
            dgvMyReservations->Height = cardMyRes->Height - dgvMyReservations->Top - 15;
            cardNewRes->Invalidate();
            cardMyRes->Invalidate();
        }
    }

    void MainScreen::OnBarterTextChanged(Object^ sender, EventArgs^ e)
    {
        cardNewListing->Invalidate();
    }

    // Takas ilanı kartı: "verdiğim" (yukarı ok) ve "istediğim" (aşağı ok) simgeleri,
    // yazılan eşyanın küçük çizimi (canlı önizleme)
    void MainScreen::PaintListingCard(Object^ sender, PaintEventArgs^ e)
    {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        Color give = UiTheme::Argb(255, 134, 94);
        Color want = AppState::accent;
        RectangleF r1 = RectangleF(lblOffer->Left - 30.0f, lblOffer->Top - 2.0f, 24.0f, 24.0f);
        UiStyle::FillRound(g, UiTheme::Mix(give, Color::White, 0.82f), r1, 12.0f);
        UiStyle::DrawIcon(g, (wchar_t)0xE74A, L"^", r1, give, 8.5f);
        RectangleF r2 = RectangleF(lblWant->Left - 30.0f, lblWant->Top - 2.0f, 24.0f, 24.0f);
        UiStyle::FillRound(g, UiTheme::Mix(want, Color::White, 0.82f), r2, 12.0f);
        UiStyle::DrawIcon(g, (wchar_t)0xE74B, L"v", r2, want, 8.5f);
        String^ a = txtOfferItem->Text->Trim();
        String^ b = txtWantItem->Text->Trim();
        float cx = cardNewListing->Width - 36.0f;
        if (a->Length >= 2) ItemArt::DrawBadge(g, a, PointF(cx, lblOffer->Top + 9.0f), 13.0f, give);
        if (b->Length >= 2) ItemArt::DrawBadge(g, b, PointF(cx, lblWant->Top + 9.0f), 13.0f, want);
    }

    // Dolap kartı: konum simgesi ve PIN kutucukları
    void MainScreen::PaintLockerCard(Object^ sender, PaintEventArgs^ e)
    {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        Color a = AppState::accent;
        RectangleF ic = RectangleF((float)lblLockerTitle->Left, lblLockerName->Top + 2.0f, 28.0f, 28.0f);
        UiStyle::FillRound(g, UiTheme::Mix(a, Color::White, 0.85f), ic, 14.0f);
        UiStyle::DrawIcon(g, (wchar_t)0xE707, L"o", ic, UiTheme::Mix(a, UiTheme::Ink(), 0.2f), 10.0f);
        RectangleF pr = RectangleF((float)lblPinCaption->Left, lblPinCaption->Bottom + 6.0f, 264.0f, 50.0f);
        PinArt::Draw(g, lblPin->Text, pr, a);
    }

    // Rezervasyonlarım: sayfa başlığının sağında önemli not
    void MainScreen::PaintTrustNote(Object^ sender, PaintEventArgs^ e)
    {
        ScrollableControl^ host = safe_cast<ScrollableControl^>(sender);
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        Point off = host->AutoScrollPosition;
        int t = 100;
        if (g_users != nullptr && g_userId != nullptr && g_users->count(*g_userId) > 0) t = (*g_users)[*g_userId].trustScore;
        int penalty = AccountRules::GetSettingInt(L"penalty", 15);
        float x = (float)(cardCheckIn->Left + off.X);
        float right = (float)(cardGhost->Right + off.X) - 14.0f;
        if (right - x < 300.0f) return;
        RectangleF box = RectangleF(x, 26.0f + off.Y, right - x, 64.0f);
        Color warn = (t >= 70) ? UiTheme::Argb(217, 106, 18) : UiTheme::Coral();
        UiStyle::FillRound(g, Color::FromArgb(240, 255, 255, 255), box, 18.0f);
        UiStyle::DrawRound(g, UiTheme::Mix(warn, Color::White, 0.55f), 1.2f, box, 18.0f);
        RectangleF ic = RectangleF(box.X + 14.0f, box.Y + 14.0f, 36.0f, 36.0f);
        UiStyle::FillRound(g, UiTheme::Mix(warn, Color::White, 0.82f), ic, 18.0f);
        UiStyle::DrawIcon(g, (wchar_t)0xE7BA, L"!", ic, warn, 12.0f);
        System::Drawing::Font^ fb = gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.5f);
        System::Drawing::Font^ fs = gcnew System::Drawing::Font(L"Segoe UI", 9.0f);
        TextRenderer::DrawText(g, String::Format(L"\u00d6nemli: g\u00fcven puan\u0131n\u0131 y\u00fcksek tut \u00b7 \u015fu an {0}", t), fb,
            Point((int)box.X + 62, (int)box.Y + 11), UiTheme::Ink(), TextFormatFlags::NoPrefix);
        TextRenderer::DrawText(g, String::Format(L"Gelmedi\u011fin her rezervasyon \u2212{0} puan; 40'\u0131n alt\u0131nda hafta i\u00e7i 12:00\u201317:00 aras\u0131 yer ay\u0131ramazs\u0131n.", penalty),
            fs, Rectangle((int)box.X + 62, (int)box.Y + 35, (int)box.Width - 76, 20), UiStyle::Gray(),
            TextFormatFlags::EndEllipsis | TextFormatFlags::NoPrefix);
        delete fb;
        delete fs;
    }

    // =================================================================
    //  TABLO SATIRI ÜZERİNE GELİNCE YUMUŞAK VURGU
    // =================================================================
    void MainScreen::OnGridCellEnter(Object^ sender, DataGridViewCellEventArgs^ e)
    {
        DataGridView^ g = dynamic_cast<DataGridView^>(sender);
        if (g == nullptr || e->RowIndex < 0 || e->RowIndex >= g->Rows->Count) return;
        g->Rows[e->RowIndex]->DefaultCellStyle->BackColor = AccentTint(AppState::accent, 0.95f);
    }

    void MainScreen::OnGridCellLeave(Object^ sender, DataGridViewCellEventArgs^ e)
    {
        DataGridView^ g = dynamic_cast<DataGridView^>(sender);
        if (g == nullptr || e->RowIndex < 0 || e->RowIndex >= g->Rows->Count) return;
        g->Rows[e->RowIndex]->DefaultCellStyle->BackColor = Color::White;
    }

    // =================================================================
    //  ÇİZİMLER
    // =================================================================
    void MainScreen::PaintBell(Object^ sender, PaintEventArgs^ e)
    {
        Control^ c = safe_cast<Control^>(sender);
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        float cx = c->Width / 2.0f;
        float cy = c->Height / 2.0f + 1.0f;
        Pen^ pen = gcnew Pen(UiTheme::Argb(24, 39, 71), 1.8f);
        pen->LineJoin = LineJoin::Round;
        GraphicsPath^ bell = gcnew GraphicsPath();
        bell->AddArc(cx - 7.0f, cy - 10.0f, 14.0f, 14.0f, 180.0f, 180.0f);
        bell->AddLine(cx + 7.0f, cy - 3.0f, cx + 8.5f, cy + 4.0f);
        bell->AddLine(cx + 8.5f, cy + 4.0f, cx - 8.5f, cy + 4.0f);
        bell->CloseFigure();
        g->DrawPath(pen, bell);
        g->DrawArc(pen, cx - 2.5f, cy + 3.5f, 5.0f, 5.0f, 0.0f, 180.0f);
        delete bell;
        delete pen;

        if (AppState::unread > 0)
        {
            SolidBrush^ badge = gcnew SolidBrush(UiTheme::Argb(255, 134, 94));
            g->FillEllipse(badge, cx + 2.0f, cy - 15.0f, 14.0f, 14.0f);
            System::Drawing::Font^ f = gcnew System::Drawing::Font(L"Segoe UI", 7.0f, FontStyle::Bold);
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;
            String^ count = Convert::ToString(AppState::unread);
            if (AppState::unread > 9) count = L"9+";
            g->DrawString(count, f, Brushes::White, RectangleF(cx + 2.0f, cy - 15.0f, 14.0f, 14.0f), sf);
            delete badge;
            delete f;
            delete sf;
        }
    }

    void MainScreen::PaintLiveDot(Object^ sender, PaintEventArgs^ e)
    {
        Control^ c = safe_cast<Control^>(sender);
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        float k = (float)((Math::Sin(UiFx::PulsePhase()) + 1.0) / 2.0);
        Color green = UiTheme::Argb(46, 170, 110);
        float cx = c->Width / 2.0f;
        float cy = c->Height / 2.0f;
        float r = 3.0f + 3.0f * k;
        SolidBrush^ halo = gcnew SolidBrush(Color::FromArgb((int)(40 + 90 * (1.0f - k)), green));
        g->FillEllipse(halo, cx - r, cy - r, 2.0f * r, 2.0f * r);
        SolidBrush^ core = gcnew SolidBrush(green);
        g->FillEllipse(core, cx - 3.0f, cy - 3.0f, 6.0f, 6.0f);
        delete halo;
        delete core;
    }

    void MainScreen::PaintAvatar(Object^ sender, PaintEventArgs^ e)
    {
        PictureBox^ pb = dynamic_cast<PictureBox^>(sender);
        if (pb == nullptr || pb->Image != nullptr) return;
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::AntiAliasGridFit;
        System::Drawing::Font^ f = gcnew System::Drawing::Font(L"Segoe UI", pb->Height * 0.36f, FontStyle::Bold, GraphicsUnit::Pixel);
        StringFormat^ sf = gcnew StringFormat();
        sf->Alignment = StringAlignment::Center;
        sf->LineAlignment = StringAlignment::Center;
        g->DrawString(AccountRules::Initials(AppState::userName), f, Brushes::White,
            RectangleF(0.0f, 0.0f, (float)pb->Width, (float)pb->Height), sf);
        delete f;
        delete sf;
    }

    // p'den q'ya doğru d piksel ilerlemiş nokta
    static PointF Toward(PointF p, PointF q, float d)
    {
        float dx = q.X - p.X;
        float dy = q.Y - p.Y;
        float len = (float)Math::Sqrt(dx * dx + dy * dy);
        if (len < 0.01f) return p;
        return PointF(p.X + dx / len * d, p.Y + dy / len * d);
    }

    // Dalganın ucunda küçük ok başı
    static void ArrowHead(Graphics^ g, PointF from, PointF to, Color c, float size)
    {
        float dx = to.X - from.X;
        float dy = to.Y - from.Y;
        float len = (float)Math::Sqrt(dx * dx + dy * dy);
        if (len < 0.01f) return;
        float ux = dx / len;
        float uy = dy / len;
        float h = size * 0.6f;
        PointF tip = PointF(to.X + ux * h, to.Y + uy * h);
        PointF l = PointF(to.X - ux * h - uy * h, to.Y - uy * h + ux * h);
        PointF r = PointF(to.X - ux * h + uy * h, to.Y - uy * h - ux * h);
        SolidBrush^ b = gcnew SolidBrush(c);
        g->FillPolygon(b, gcnew cli::array<PointF> { tip, l, r });
        delete b;
    }

    // Zincirdeki kişinin rengi: sen mercan, diğerleri canlı renkler
    static Color ChainColor(int index, bool me)
    {
        if (me) return UiTheme::Argb(255, 134, 94);
        cli::array<Color>^ tones = gcnew cli::array<Color> { UiTheme::Argb(13, 118, 108), UiTheme::Argb(108, 92, 196), UiTheme::Argb(37, 99, 235) };
        return tones[index % tones->Length];
    }

    static String^ OwnerIdOf(int itemId)
    {
        SmartCampus::BarterItem* b = g_barter->getListing(itemId);
        if (b == nullptr) return L"";
        return ToNet(b->ownerUserId);
    }

    // Takas zinciri: dalgalı, akan çizgiler; eşyalar çizgi üzerinde sahibinden alıcıya kayar,
    // her kişinin altında adı ve kimlik numarası (gizlilik için kısaltılmış) yazar.
    void MainScreen::PaintCycle(Object^ sender, PaintEventArgs^ e)
    {
        Control^ c = safe_cast<Control^>(sender);
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::ClearTypeGridFit;
        System::Drawing::Font^ fName = gcnew System::Drawing::Font(L"Segoe UI Semibold", 9.5f);
        System::Drawing::Font^ fSmall = gcnew System::Drawing::Font(L"Segoe UI", 8.5f);
        System::Drawing::Font^ fItem = gcnew System::Drawing::Font(L"Segoe UI Semibold", 8.5f);
        System::Drawing::Font^ fBig = gcnew System::Drawing::Font(L"Segoe UI Semibold", 11.0f);
        Color navy = UiTheme::Argb(24, 39, 71);
        Color gray = UiTheme::Argb(107, 114, 128);
        Color coral = UiTheme::Argb(255, 134, 94);
        Color coralText = UiTheme::Argb(201, 79, 42);
        Color accent = AppState::accent;
        float ph = AppState::chainPhase;
        TextFormatFlags centerFlags = TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter | TextFormatFlags::NoPrefix;
        int n = AppState::cycleItems->Count;

        if (AppState::barterStep == 0 || n < 2)
        {
            // ---- Bekleme: "Sen" ortada, etrafında dalgalanan halka ve dönen noktalar ----
            PointF me = PointF(c->Width / 2.0f, 118.0f);
            int seg = 90;
            cli::array<PointF>^ ring = gcnew cli::array<PointF>(seg + 1);
            for (int i = 0; i <= seg; i++)
            {
                double a = 2.0 * Math::PI * i / seg;
                float rr = 66.0f + 5.0f * (float)Math::Sin(6.0 * a + ph * 1.5);
                ring[i] = PointF(me.X + rr * (float)Math::Cos(a), me.Y + rr * (float)Math::Sin(a));
            }
            Pen^ rp = gcnew Pen(UiTheme::Mix(accent, Color::White, 0.5f), 2.0f);
            rp->DashPattern = gcnew cli::array<float> { 3.0f, 3.0f };
            rp->DashOffset = -ph * 3.0f;
            g->DrawLines(rp, ring);
            delete rp;
            for (int i = 0; i < 3; i++)
            {
                double a = ph * 0.6 + 2.0 * Math::PI * i / 3.0;
                float x = me.X + 66.0f * (float)Math::Cos(a);
                float y = me.Y + 66.0f * (float)Math::Sin(a);
                SolidBrush^ b = gcnew SolidBrush(UiTheme::Mix(accent, Color::White, 0.25f + 0.2f * i));
                g->FillEllipse(b, x - 7.0f, y - 7.0f, 14.0f, 14.0f);
                delete b;
            }

            String^ centerText = L"?";
            Color nodeColor = UiTheme::Argb(200, 204, 220);
            String^ msg;
            if (AppState::isGuest) msg = L"Takas \u00f6\u011frencilere \u00f6zel.";
            else if (AppState::myItemId < 0) msg = L"\u0130lan ver; sistem 2\u20134 ki\u015filik takas zincirini senin i\u00e7in bulsun.";
            else
            {
                cli::array<String^>^ v = ListingOf(AppState::myItemId);
                centerText = L"Sen";
                nodeColor = coral;
                msg = String::Format(L"\u0130lan\u0131n havuzda: {0} veriyorsun, {1} istiyorsun.\r\nZincir tamamlan\u0131nca burada dalga gibi akacak.", v[1], v[2]);
                // verdiğin (solda) ve istediğin (sağda) eşya
                ItemArt::DrawBadge(g, v[1], PointF(me.X - 46.0f, me.Y + 46.0f), 18.0f, coral);
                ItemArt::DrawBadge(g, v[2], PointF(me.X + 46.0f, me.Y + 46.0f), 18.0f, accent);
                TextRenderer::DrawText(g, L"veriyorsun", fSmall, Rectangle((int)me.X - 96, (int)me.Y + 66, 100, 18), gray, centerFlags);
                TextRenderer::DrawText(g, L"istiyorsun", fSmall, Rectangle((int)me.X - 4, (int)me.Y + 66, 100, 18), gray, centerFlags);
            }
            float pulse = 3.0f + 2.0f * (float)Math::Sin(ph * 1.3);
            SolidBrush^ halo = gcnew SolidBrush(Color::FromArgb(45, nodeColor));
            g->FillEllipse(halo, me.X - 30.0f - pulse, me.Y - 30.0f - pulse, 60.0f + 2.0f * pulse, 60.0f + 2.0f * pulse);
            delete halo;
            SolidBrush^ nb = gcnew SolidBrush(nodeColor);
            g->FillEllipse(nb, me.X - 30.0f, me.Y - 30.0f, 60.0f, 60.0f);
            delete nb;
            TextRenderer::DrawText(g, centerText, fBig, Rectangle((int)me.X - 30, (int)me.Y - 30, 60, 60), Color::White, centerFlags);
            TextRenderer::DrawText(g, msg, fSmall, Rectangle(10, 214, c->Width - 20, 48), gray,
                TextFormatFlags::HorizontalCenter | TextFormatFlags::WordBreak | TextFormatFlags::NoPrefix);
        }
        else
        {
            // ---- Zincir: kişiler bir halka üzerinde, aralarında dalgalı akan çizgiler ----
            PointF center = PointF(c->Width / 2.0f, c->Height / 2.0f - 8.0f);
            float rx = Math::Min(c->Width / 2.0f - 74.0f, 150.0f);
            float ry = Math::Min(c->Height / 2.0f - 74.0f, 128.0f);
            double start = (n == 2) ? Math::PI : -Math::PI / 2.0;
            cli::array<PointF>^ pts = gcnew cli::array<PointF>(n);
            for (int i = 0; i < n; i++)
            {
                double a = start + 2.0 * Math::PI * i / n;
                pts[i] = PointF(center.X + (float)(rx * Math::Cos(a)), center.Y + (float)(ry * Math::Sin(a)));
            }

            // Ortada: zincir türü ve dolap
            TextRenderer::DrawText(g, String::Format(L"{0} takas zinciri", Lu(n)), fName,
                Rectangle((int)center.X - 90, (int)center.Y - 20, 180, 20), navy, centerFlags);
            String^ station = AppState::lockerStation;
            if (String::IsNullOrEmpty(station)) station = L"Ak\u0131ll\u0131 dolap";
            TextRenderer::DrawText(g, L"Dolap: " + station, fSmall, Rectangle((int)center.X - 110, (int)center.Y + 2, 220, 18), gray, centerFlags);

            // Kenarlar: eşya, veren kişiden (i+1) isteyen kişiye (i) akar
            cli::array<PointF>^ aPts = gcnew cli::array<PointF>(n);
            cli::array<PointF>^ bPts = gcnew cli::array<PointF>(n);
            cli::array<float>^ bulges = gcnew cli::array<float>(n);
            for (int i = 0; i < n; i++)
            {
                PointF from = pts[(i + 1) % n];
                PointF to = pts[i];
                float sgn = (n == 2) ? 1.0f : ChainArt::OutwardSign(from, to, center);
                float bulge = ((n == 2) ? 40.0f : 20.0f) * sgn;
                PointF a = Toward(from, to, 36.0f);
                PointF b = Toward(to, from, 40.0f);
                aPts[i] = a;
                bPts[i] = b;
                bulges[i] = bulge;
                cli::array<PointF>^ wave = ChainArt::WavePath(a, b, 7.0f, 2.0f, ph * 2.0f, bulge, 48);
                Pen^ glow = gcnew Pen(Color::FromArgb(38, coral), 10.0f);
                glow->LineJoin = LineJoin::Round;
                g->DrawLines(glow, wave);
                delete glow;
                Pen^ line = gcnew Pen(coral, 2.6f);
                line->LineJoin = LineJoin::Round;
                line->DashPattern = gcnew cli::array<float> { 4.0f, 2.2f };
                line->DashOffset = -ph * 4.0f;
                g->DrawLines(line, wave);
                delete line;
                ArrowHead(g, wave[wave->Length - 4], wave[wave->Length - 1], coral, 11.0f);

                // eşyanın adı: dalganın ortasında, biraz dışarıda
                String^ item = ListingOf(AppState::cycleItems[(i + 1) % n])[1];
                PointF lp = ChainArt::WaveAt(a, b, 0.5f, 0.0f, 2.0f, 0.0f, bulge + 26.0f * ((bulge >= 0.0f) ? 1.0f : -1.0f));
                System::Drawing::Size ls = TextRenderer::MeasureText(item, fItem);
                RectangleF lr = RectangleF(lp.X - ls.Width / 2.0f - 9.0f, lp.Y - 11.0f, ls.Width + 18.0f, 22.0f);
                UiStyle::FillRound(g, Color::White, lr, 11.0f);
                UiStyle::DrawRound(g, UiTheme::Mix(coral, Color::White, 0.5f), 1.0f, lr, 11.0f);
                TextRenderer::DrawText(g, item, fItem, Rectangle((int)lr.X, (int)lr.Y, (int)lr.Width, (int)lr.Height), coralText, centerFlags);
            }

            // Kişiler
            for (int i = 0; i < n; i++)
            {
                int id = AppState::cycleItems[i];
                bool mine = (id == AppState::myItemId);
                Color fill = ChainColor(i, mine);
                PointF p = pts[i];
                float pulse = 3.0f + 3.0f * (float)Math::Sin(ph * 1.2 + i);
                SolidBrush^ halo = gcnew SolidBrush(Color::FromArgb(40, fill));
                g->FillEllipse(halo, p.X - 30.0f - pulse, p.Y - 30.0f - pulse, 60.0f + 2.0f * pulse, 60.0f + 2.0f * pulse);
                delete halo;
                SolidBrush^ nb = gcnew SolidBrush(fill);
                g->FillEllipse(nb, p.X - 30.0f, p.Y - 30.0f, 60.0f, 60.0f);
                delete nb;
                String^ who = L"Sen";
                if (!mine) who = AccountRules::Initials(ListingOf(id)[0]);
                TextRenderer::DrawText(g, who, fBig, Rectangle((int)p.X - 30, (int)p.Y - 30, 60, 60), Color::White, centerFlags);
                // verdiği eşya rozeti (sağ üstte)
                ItemArt::DrawBadge(g, ListingOf(id)[1], PointF(p.X + 26.0f, p.Y - 22.0f), 14.0f, fill);
                // adı ve kimliği
                String^ name = L"Sen";
                if (!mine) name = ListingOf(id)[0];
                String^ uid = OwnerIdOf(id);
                String^ idText = L"ID " + (mine ? uid : ChainArt::MaskId(uid));
                TextRenderer::DrawText(g, name, fName, Rectangle((int)p.X - 80, (int)p.Y + 34, 160, 18), navy, centerFlags);
                TextRenderer::DrawText(g, idText, fSmall, Rectangle((int)p.X - 80, (int)p.Y + 52, 160, 16), gray, centerFlags);
            }

            // Akan eşyalar: her eşya dalga boyunca sahibinden alıcıya kayar
            for (int i = 0; i < n; i++)
            {
                float t = ph * 0.10f + 0.37f * i;
                t = t - (float)Math::Floor(t);
                PointF tok = ChainArt::WaveAt(aPts[i], bPts[i], t, 7.0f, 2.0f, ph * 2.0f, bulges[i]);
                int giver = (i + 1) % n;
                ItemArt::DrawBadge(g, ListingOf(AppState::cycleItems[giver])[1], tok, 15.0f,
                    ChainColor(giver, AppState::cycleItems[giver] == AppState::myItemId));
            }
        }
        delete fName;
        delete fSmall;
        delete fItem;
        delete fBig;
    }

    void MainScreen::PaintSteps(Object^ sender, PaintEventArgs^ e)
    {
        Control^ c = safe_cast<Control^>(sender);
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::ClearTypeGridFit;
        cli::array<String^>^ names = gcnew cli::array<String^> { L"E\u015fle\u015fti", L"B\u0131rak", L"Bekle", L"Teslim al", L"Bitti" };
        int step = AppState::barterStep;
        int done = (step == 0) ? 0 : (step == 4 ? 5 : step);
        int current = (step >= 1 && step <= 3) ? step : -1;

        float gap = (c->Width - 40.0f) / 4.0f;
        float y = 16.0f;
        Pen^ line = gcnew Pen(UiTheme::Argb(226, 222, 240), 3.0f);
        Pen^ lineDone = gcnew Pen(UiTheme::Argb(13, 118, 108), 3.0f);
        for (int i = 0; i < 4; i++)
            g->DrawLine(i < done - 1 || (i < current && i < done) ? lineDone : line, 20.0f + gap * i, y, 20.0f + gap * (i + 1), y);

        System::Drawing::Font^ f = gcnew System::Drawing::Font(L"Segoe UI", 8.5f);
        StringFormat^ sf = gcnew StringFormat();
        sf->Alignment = StringAlignment::Center;
        SolidBrush^ emerald = gcnew SolidBrush(UiTheme::Argb(13, 118, 108));
        SolidBrush^ coral = gcnew SolidBrush(UiTheme::Argb(255, 134, 94));
        SolidBrush^ light = gcnew SolidBrush(UiTheme::Argb(226, 222, 240));
        SolidBrush^ navy = gcnew SolidBrush(UiTheme::Argb(24, 39, 71));
        SolidBrush^ gray = gcnew SolidBrush(UiTheme::Argb(120, 126, 150));
        Pen^ check = gcnew Pen(Color::White, 2.0f);
        for (int i = 0; i < 5; i++)
        {
            float x = 20.0f + gap * i;
            if (i < done && i != current)
            {
                g->FillEllipse(emerald, x - 10.0f, y - 10.0f, 20.0f, 20.0f);
                g->DrawLine(check, x - 4.5f, y, x - 1.0f, y + 3.5f);
                g->DrawLine(check, x - 1.0f, y + 3.5f, x + 5.0f, y - 3.5f);
            }
            else if (i == current)
            {
                g->FillEllipse(coral, x - 11.0f, y - 11.0f, 22.0f, 22.0f);
                g->FillEllipse(Brushes::White, x - 5.0f, y - 5.0f, 10.0f, 10.0f);
            }
            else g->FillEllipse(light, x - 9.0f, y - 9.0f, 18.0f, 18.0f);
            g->DrawString(names[i], f, (i <= done || i == current) ? navy : gray, RectangleF(x - 40.0f, y + 14.0f, 80.0f, 18.0f), sf);
        }
        delete line;
        delete lineDone;
        delete f;
        delete sf;
        delete emerald;
        delete coral;
        delete light;
        delete navy;
        delete gray;
        delete check;
    }

    void MainScreen::PaintQr(Object^ sender, PaintEventArgs^ e)
    {
        Control^ c = safe_cast<Control^>(sender);
        Graphics^ g = e->Graphics;
        int n = 21;
        float cell = Math::Min(c->Width, c->Height) / (float)(n + 2);
        float ox = (c->Width - cell * n) / 2.0f;
        float oy = (c->Height - cell * n) / 2.0f;
        bool has = AppState::qrId > 0;
        SolidBrush^ ink = gcnew SolidBrush(has ? UiTheme::Argb(24, 39, 71) : UiTheme::Argb(226, 222, 240));
        Random^ rnd = gcnew Random(has ? AppState::qrId * 7919 : 1);
        for (int y = 0; y < n; y++)
        {
            for (int x = 0; x < n; x++)
            {
                bool finder = (x < 7 && y < 7) || (x >= n - 7 && y < 7) || (x < 7 && y >= n - 7);
                bool on;
                if (finder)
                {
                    int fx = x < 7 ? x : x - (n - 7);
                    int fy = y < 7 ? y : y - (n - 7);
                    on = (fx == 0 || fx == 6 || fy == 0 || fy == 6) || (fx >= 2 && fx <= 4 && fy >= 2 && fy <= 4);
                }
                else on = rnd->Next(0, 100) < 46;
                if (on) g->FillRectangle(ink, ox + x * cell, oy + y * cell, cell, cell);
            }
        }
        delete ink;
    }

    void MainScreen::PaintRace(Object^ sender, PaintEventArgs^ e)
    {
        Control^ c = safe_cast<Control^>(sender);
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::ClearTypeGridFit;
        System::Drawing::Font^ f = gcnew System::Drawing::Font(L"Segoe UI", 9.0f);
        System::Drawing::Font^ fb = gcnew System::Drawing::Font(L"Segoe UI", 9.0f, FontStyle::Bold);
        SolidBrush^ navy = gcnew SolidBrush(UiTheme::Argb(24, 39, 71));
        SolidBrush^ gray = gcnew SolidBrush(UiTheme::Argb(90, 98, 130));
        if (!AppState::raceDone)
        {
            g->DrawString(L"Boyut ve veri t\u00fcr\u00fcn\u00fc se\u00e7, \"Yar\u0131\u015f\u0131 Ba\u015flat\"a bas. QuickSort, MergeSort ve HeapSort ayn\u0131 veriyi s\u0131ralar.",
                f, gray, RectangleF(0.0f, 20.0f, (float)c->Width, 50.0f));
        }
        else
        {
            cli::array<String^>^ names = gcnew cli::array<String^> { L"QuickSort", L"MergeSort", L"HeapSort" };
            if (AppState::raceQsN < AppState::raceN) names[0] = String::Format(L"QuickSort ({0:N0})", AppState::raceQsN);
            cli::array<double>^ us = gcnew cli::array<double> { AppState::raceQs, AppState::raceMs, AppState::raceHs };
            cli::array<String^>^ notes = gcnew cli::array<String^> {
                String::Format(L"{0:N0} kar\u015f.", AppState::raceQsCmp), String::Format(L"{0:N0} kar\u015f.", AppState::raceMsCmp), String::Format(L"{0:N0} kar\u015f.", AppState::raceHsCmp) };
            cli::array<Color>^ colors = gcnew cli::array<Color> { UiTheme::Argb(255, 134, 94), UiTheme::Argb(124, 107, 232), UiTheme::Argb(13, 118, 108) };
            double maxV = Math::Max(1.0, Math::Max(us[0], Math::Max(us[1], us[2])));
            float barX = 112.0f;
            float barW = c->Width - barX - 170.0f;
            for (int i = 0; i < 3; i++)
            {
                float y = 4.0f + i * 29.0f;
                g->DrawString(names[i], fb, navy, RectangleF(0.0f, y + 2.0f, barX - 6.0f, 20.0f));
                float w = Math::Max(3.0f, (float)(barW * us[i] / maxV));
                SolidBrush^ b = gcnew SolidBrush(colors[i]);
                g->FillPath(b, UiFx::RoundPath(RectangleF(barX, y + 3.0f, w, 16.0f), 6.0f));
                delete b;
                g->DrawString(String::Format(L"{0:0.00} ms \u00b7 {1}", us[i] / 1000.0, notes[i]), f, gray,
                    RectangleF(barX + w + 8.0f, y + 2.0f, 170.0f, 20.0f));
            }
        }
        delete f;
        delete fb;
        delete navy;
        delete gray;
    }
}
