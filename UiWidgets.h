#pragma once
// =====================================================================
//  UiWidgets.h  -  Kampüs Ağı ekran parçaları (SORUNLAR listesi)
//
//   CampusNotes : duyurular (yalnızca yönetici yazar) ve açılış saatleri
//   ItemArt     : takas eşyalarının küçük çizimleri (kitap, suluk, kulaklık…)
//   ChainArt    : dalgalı, hareketli takas zinciri için yardımcılar
//   PinArt      : PIN kodunu yuvarlak kutucuklarda çizer
//   SuggestHost : arama kutusunun altında "Bunu mu arıyorsunuz?" listesi
//   NotifView   : zil düğmesinin yuvarlak bildirim kutusu
//   HomeCard    : ana sayfa sağ sütun kartları
//      AnnounceCard : Duyurular (en üstte, yalnızca yönetici yazabilir)
//      StudyCard    : Ortak çalışma odası · şu an kimler var
//      HoursCard    : Kütüphane ve yemekhane saatleri (hafta içi / sonu)
// =====================================================================

#include "UiTheme.h"
#include "UiDialogs.h"
#include "UiSkin.h"
#include "AccountRules.h"

namespace CampusReservationNetwork {

    using namespace System;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Windows::Forms;
    using namespace System::Collections::Generic;

    // Kartlardaki tıklanabilir alanlar için olay: action = "post", "del:0", "book-group" …
    public delegate void CardActionHandler(Object^ sender, String^ action);

    // ------------------------------------------------------------------
    //  Duyurular ve açılış saatleri (data/ klasöründe saklanır)
    // ------------------------------------------------------------------
    public ref class CampusNotes abstract sealed
    {
    public:
        static String^ AnnouncePath() { return System::IO::Path::Combine(AccountRules::DataDir(), L"duyurular.txt"); }

        // Her satır: "yyyy-MM-dd HH:mm|metin"  (en yenisi en üstte)
        static List<String^>^ LoadAnnouncements()
        {
            List<String^>^ list = gcnew List<String^>();
            try
            {
                String^ p = AnnouncePath();
                if (System::IO::File::Exists(p))
                {
                    for each (String^ line in System::IO::File::ReadAllLines(p, System::Text::Encoding::UTF8))
                        if (line->IndexOf(L'|') > 0) list->Add(line);
                }
            }
            catch (Exception^) {}
            return list;
        }

        static void SaveAnnouncements(List<String^>^ list)
        {
            try { System::IO::File::WriteAllLines(AnnouncePath(), list->ToArray(), System::Text::Encoding::UTF8); }
            catch (Exception^) {}
        }

        static void AddAnnouncement(String^ text)
        {
            if (String::IsNullOrWhiteSpace(text)) return;
            String^ clean = text->Replace(L"\r", L" ")->Replace(L"\n", L" ")->Replace(L"|", L"/")->Trim();
            List<String^>^ list = LoadAnnouncements();
            list->Insert(0, DateTime::Now.ToString(L"yyyy-MM-dd HH:mm") + L"|" + clean);
            while (list->Count > 30) list->RemoveAt(list->Count - 1);
            SaveAnnouncements(list);
        }

        static void RemoveAnnouncement(int index)
        {
            List<String^>^ list = LoadAnnouncements();
            if (index >= 0 && index < list->Count) list->RemoveAt(index);
            SaveAnnouncements(list);
        }

        static String^ TextOf(String^ line)
        {
            int bar = line->IndexOf(L'|');
            if (bar < 0) return line;
            return line->Substring(bar + 1);
        }

        static String^ WhenOf(String^ line)
        {
            int bar = line->IndexOf(L'|');
            if (bar <= 0) return L"";
            DateTime d;
            if (!DateTime::TryParseExact(line->Substring(0, bar), L"yyyy-MM-dd HH:mm",
                System::Globalization::CultureInfo::InvariantCulture, System::Globalization::DateTimeStyles::None, d))
                return line->Substring(0, bar);
            if (d.Date == DateTime::Today) return L"Bugün " + d.ToString(L"HH:mm");
            if (d.Date == DateTime::Today.AddDays(-1)) return L"Dün " + d.ToString(L"HH:mm");
            return d.ToString(L"d MMM HH:mm", AccountRules::Turkish());
        }

        // ---------------- Açılış saatleri ----------------
        // Ayar anahtarları: saat_kutuphane_hi / _hs, saat_yemekhane_hi / _hs
        // Değer: "08:00-23:00" ya da "11:30-14:00, 16:30-19:00" ya da "Kapalı"
        static String^ Hours(String^ place, bool weekend)
        {
            String^ key = L"saat_" + place + L"_hi";
            if (weekend) key = L"saat_" + place + L"_hs";
            String^ def = L"08:00-23:00";
            if (String::Equals(place, L"kutuphane"))
            {
                if (weekend) def = L"10:00-20:00";
                else def = L"08:00-23:00";
            }
            else if (String::Equals(place, L"yemekhane"))
            {
                if (weekend) def = L"12:00-14:00";
                else def = L"11:30-14:00, 16:30-19:00";
            }
            return AccountRules::GetSetting(key, def);
        }

        static void SetHours(String^ place, bool weekend, String^ value)
        {
            String^ key = L"saat_" + place + L"_hi";
            if (weekend) key = L"saat_" + place + L"_hs";
            AccountRules::SetSetting(key, value->Replace(L"=", L"")->Trim());
        }

        static bool ParseClock(String^ s, int% minutes)
        {
            s = s->Trim()->Replace(L'.', L':');
            cli::array<String^>^ p = s->Split(gcnew cli::array<wchar_t> { L':' });
            int h = 0, m = 0;
            if (p->Length < 1 || !Int32::TryParse(p[0], h)) return false;
            if (p->Length > 1 && !Int32::TryParse(p[1], m)) return false;
            if (h < 0 || h > 24 || m < 0 || m > 59) return false;
            minutes = h * 60 + m;
            return true;
        }

        // Saat metni geçerli mi? ("Kapalı" da geçerli)
        static bool ValidHours(String^ spec)
        {
            if (String::IsNullOrWhiteSpace(spec)) return false;
            if (UiStyle::Fold(spec)->Contains(L"kapali")) return true;
            for each (String^ part in spec->Split(gcnew cli::array<wchar_t> { L',', L';' }, StringSplitOptions::RemoveEmptyEntries))
            {
                cli::array<String^>^ ab = part->Split(gcnew cli::array<wchar_t> { L'-', L'–' }, StringSplitOptions::RemoveEmptyEntries);
                int a = 0, b = 0;
                if (ab->Length != 2 || !ParseClock(ab[0], a) || !ParseClock(ab[1], b) || b <= a) return false;
            }
            return true;
        }

        // Saatin okunuşuna göre Türkçe ek (19:00'a, 23:00'e, 13:00'te ...)
        // Son okunan kelime: dakika varsa dakika, yoksa saat (on dokuz -> dokuz)
        static int LastWord(int minutes)
        {
            int n = (minutes % 60 != 0) ? minutes % 60 : (minutes / 60) % 24;
            if (n == 0) return 0;                 // sıfır
            if (n % 10 != 0) return n % 10;        // 1..9: bir, iki, üç ...
            return 10 + n / 10;                    // 11: on, 12: yirmi, 13: otuz, 14: kırk, 15: elli
        }

        // -e hâli: 23:00'e, 19:00'a, 18:00'e, 16:30'a
        static String^ Dative(int minutes)
        {
            //                                       sıfır bir  iki   üç   dört beş  altı  yedi  sekiz dokuz
            cli::array<String^>^ units = gcnew cli::array<String^> { L"a", L"e", L"ye", L"e", L"e", L"e", L"ya", L"ye", L"e", L"a" };
            //                                       on   yirmi otuz kırk elli
            cli::array<String^>^ tens = gcnew cli::array<String^> { L"a", L"ye", L"a", L"a", L"ye" };
            int w = LastWord(minutes);
            if (w >= 11) return tens[w - 11];
            return units[w];
        }

        // -de hâli: 08:00'de, 10:00'da, 13:00'te, 09:30'da
        static String^ Locative(int minutes)
        {
            cli::array<String^>^ units = gcnew cli::array<String^> { L"da", L"de", L"de", L"te", L"te", L"te", L"da", L"de", L"de", L"da" };
            cli::array<String^>^ tens = gcnew cli::array<String^> { L"da", L"de", L"da", L"ta", L"de" };
            int w = LastWord(minutes);
            if (w >= 11) return tens[w - 11];
            return units[w];
        }

        static String^ ClockText(int minutes)
        {
            return String::Format(L"{0:00}:{1:00}", (minutes / 60) % 24, minutes % 60);
        }

        // Şu an açık mı? info: "23:00'e kadar", "08:00'de açılır", "bugün kapandı", "bugün kapalı"
        static bool OpenNow(String^ spec, int now, String^% info)
        {
            info = L"bugün kapalı";
            if (String::IsNullOrWhiteSpace(spec) || UiStyle::Fold(spec)->Contains(L"kapali")) return false;
            int nextOpen = -1;
            for each (String^ part in spec->Split(gcnew cli::array<wchar_t> { L',', L';' }, StringSplitOptions::RemoveEmptyEntries))
            {
                cli::array<String^>^ ab = part->Split(gcnew cli::array<wchar_t> { L'-', L'–' }, StringSplitOptions::RemoveEmptyEntries);
                int a = 0, b = 0;
                if (ab->Length != 2 || !ParseClock(ab[0], a) || !ParseClock(ab[1], b)) continue;
                if (now >= a && now < b)
                {
                    info = ClockText(b) + L"'" + Dative(b) + L" kadar";
                    return true;
                }
                if (a > now && (nextOpen < 0 || a < nextOpen)) nextOpen = a;
            }
            if (nextOpen >= 0) info = ClockText(nextOpen) + L"'" + Locative(nextOpen) + L" açılır";
            else info = L"bugün kapandı";
            return false;
        }
    };

    // ------------------------------------------------------------------
    //  Takas eşyalarının küçük çizimleri
    // ------------------------------------------------------------------
    public ref class ItemArt abstract sealed
    {
    private:
        static PointF P(RectangleF r, float x, float y) { return PointF(r.X + x * r.Width, r.Y + y * r.Height); }

        static RectangleF B(RectangleF r, float x1, float y1, float x2, float y2)
        {
            return RectangleF(r.X + x1 * r.Width, r.Y + y1 * r.Height, (x2 - x1) * r.Width, (y2 - y1) * r.Height);
        }

    public:
        // 0 hediye kutusu, 1 kitap, 2 suluk, 3 kulaklık, 4 hesap makinesi, 5 powerbank,
        // 6 çanta, 7 şemsiye, 8 mouse, 9 klavye, 10 kalem, 11 laptop, 12 defter / not
        static int KindOf(String^ name)
        {
            String^ k = UiStyle::Fold(name);
            if (k->Contains(L"kitap") || k->Contains(L"roman")) return 1;
            if (k->Contains(L"suluk") || k->Contains(L"termos") || k->Contains(L"sise") || k->Contains(L"matara") || k->Contains(L"bardak")) return 2;
            if (k->Contains(L"kulak")) return 3;
            if (k->Contains(L"hesap")) return 4;
            if (k->Contains(L"powerbank") || k->Contains(L"sarj") || k->Contains(L"kablo")) return 5;
            if (k->Contains(L"canta")) return 6;
            if (k->Contains(L"semsiye")) return 7;
            if (k->Contains(L"mouse") || k->Contains(L"fare")) return 8;
            if (k->Contains(L"klavye")) return 9;
            if (k->Contains(L"kalem") || k->Contains(L"cizim") || k->Contains(L"boya")) return 10;
            if (k->Contains(L"laptop") || k->Contains(L"bilgisayar") || k->Contains(L"tablet")) return 11;
            if (k->Contains(L"not") || k->Contains(L"defter")) return 12;
            return 0;
        }

        // area içine ortalanmış kare çizim. ink: ana renk, paper: iç detay (genelde beyaz)
        static void Draw(Graphics^ g, String^ name, RectangleF area, Color ink, Color paper)
        {
            float s = Math::Min(area.Width, area.Height);
            if (s < 4.0f) return;
            RectangleF r = RectangleF(area.X + (area.Width - s) / 2.0f, area.Y + (area.Height - s) / 2.0f, s, s);
            SmoothingMode oldMode = g->SmoothingMode;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            SolidBrush^ inkB = gcnew SolidBrush(ink);
            SolidBrush^ paperB = gcnew SolidBrush(paper);
            SolidBrush^ softB = gcnew SolidBrush(UiTheme::Mix(ink, Color::White, 0.45f));
            Pen^ inkP = gcnew Pen(ink, Math::Max(1.4f, s * 0.075f));
            inkP->StartCap = LineCap::Round;
            inkP->EndCap = LineCap::Round;
            Pen^ paperP = gcnew Pen(paper, Math::Max(1.0f, s * 0.05f));
            paperP->StartCap = LineCap::Round;
            paperP->EndCap = LineCap::Round;
            float rr = s * 0.06f;

            switch (KindOf(name))
            {
            case 1:   // kitap
            {
                UiStyle::FillRound(g, ink, B(r, 0.22f, 0.15f, 0.78f, 0.85f), rr);
                g->FillRectangle(paperB, B(r, 0.67f, 0.21f, 0.73f, 0.79f));
                g->DrawLine(paperP, P(r, 0.33f, 0.33f), P(r, 0.56f, 0.33f));
                g->DrawLine(paperP, P(r, 0.33f, 0.45f), P(r, 0.52f, 0.45f));
                g->FillPolygon(softB, gcnew cli::array<PointF> { P(r, 0.44f, 0.15f), P(r, 0.54f, 0.15f), P(r, 0.54f, 0.30f), P(r, 0.49f, 0.25f), P(r, 0.44f, 0.30f) });
                break;
            }
            case 2:   // suluk
            {
                UiStyle::FillRound(g, ink, B(r, 0.33f, 0.30f, 0.67f, 0.87f), s * 0.10f);
                g->FillRectangle(inkB, B(r, 0.42f, 0.19f, 0.58f, 0.32f));
                UiStyle::FillRound(g, UiTheme::Mix(ink, UiTheme::Ink(), 0.30f), B(r, 0.39f, 0.11f, 0.61f, 0.21f), s * 0.03f);
                g->DrawLine(paperP, P(r, 0.41f, 0.52f), P(r, 0.59f, 0.52f));
                g->DrawLine(paperP, P(r, 0.41f, 0.63f), P(r, 0.59f, 0.63f));
                break;
            }
            case 3:   // kulaklık
            {
                Pen^ band = gcnew Pen(ink, s * 0.08f);
                g->DrawArc(band, B(r, 0.22f, 0.17f, 0.78f, 0.75f), 180.0f, 180.0f);
                delete band;
                UiStyle::FillRound(g, ink, B(r, 0.15f, 0.45f, 0.34f, 0.78f), s * 0.07f);
                UiStyle::FillRound(g, ink, B(r, 0.66f, 0.45f, 0.85f, 0.78f), s * 0.07f);
                g->FillRectangle(paperB, B(r, 0.21f, 0.52f, 0.25f, 0.71f));
                g->FillRectangle(paperB, B(r, 0.75f, 0.52f, 0.79f, 0.71f));
                break;
            }
            case 4:   // hesap makinesi
            {
                UiStyle::FillRound(g, ink, B(r, 0.26f, 0.11f, 0.74f, 0.89f), s * 0.07f);
                UiStyle::FillRound(g, paper, B(r, 0.33f, 0.18f, 0.67f, 0.33f), s * 0.03f);
                for (int yy = 0; yy < 3; yy++)
                    for (int xx = 0; xx < 3; xx++)
                    {
                        float x0 = 0.34f + xx * 0.12f;
                        float y0 = 0.43f + yy * 0.13f;
                        g->FillEllipse(paperB, B(r, x0, y0, x0 + 0.08f, y0 + 0.08f));
                    }
                break;
            }
            case 5:   // powerbank
            {
                UiStyle::FillRound(g, ink, B(r, 0.30f, 0.13f, 0.70f, 0.87f), s * 0.08f);
                g->FillPolygon(paperB, gcnew cli::array<PointF> { P(r, 0.55f, 0.23f), P(r, 0.38f, 0.53f), P(r, 0.49f, 0.53f),
                    P(r, 0.45f, 0.77f), P(r, 0.63f, 0.45f), P(r, 0.52f, 0.45f) });
                break;
            }
            case 6:   // çanta
            {
                Pen^ h = gcnew Pen(ink, s * 0.07f);
                g->DrawArc(h, B(r, 0.36f, 0.15f, 0.64f, 0.52f), 180.0f, 180.0f);
                delete h;
                UiStyle::FillRound(g, ink, B(r, 0.19f, 0.33f, 0.81f, 0.86f), s * 0.09f);
                g->DrawLine(paperP, P(r, 0.22f, 0.51f), P(r, 0.78f, 0.51f));
                UiStyle::FillRound(g, paper, B(r, 0.44f, 0.46f, 0.56f, 0.57f), s * 0.02f);
                break;
            }
            case 7:   // şemsiye
            {
                RectangleF u = B(r, 0.13f, 0.17f, 0.87f, 0.77f);
                g->FillPie(inkB, u.X, u.Y, u.Width, u.Height, 180.0f, 180.0f);
                g->DrawLine(inkP, P(r, 0.50f, 0.46f), P(r, 0.50f, 0.78f));
                g->DrawArc(inkP, B(r, 0.38f, 0.70f, 0.50f, 0.86f), 0.0f, 180.0f);
                g->DrawLine(paperP, P(r, 0.32f, 0.47f), P(r, 0.40f, 0.26f));
                break;
            }
            case 8:   // mouse
            {
                g->FillEllipse(inkB, B(r, 0.31f, 0.14f, 0.69f, 0.87f));
                g->DrawLine(paperP, P(r, 0.50f, 0.17f), P(r, 0.50f, 0.42f));
                g->DrawLine(paperP, P(r, 0.33f, 0.42f), P(r, 0.67f, 0.42f));
                break;
            }
            case 9:   // klavye
            {
                UiStyle::FillRound(g, ink, B(r, 0.09f, 0.29f, 0.91f, 0.72f), s * 0.07f);
                for (int i = 0; i < 5; i++)
                {
                    float x0 = 0.16f + i * 0.14f;
                    g->FillRectangle(paperB, B(r, x0, 0.37f, x0 + 0.09f, 0.45f));
                    g->FillRectangle(paperB, B(r, x0, 0.50f, x0 + 0.09f, 0.57f));
                }
                g->FillRectangle(paperB, B(r, 0.30f, 0.62f, 0.70f, 0.67f));
                break;
            }
            case 10:  // kalem
            {
                PointF a = P(r, 0.30f, 0.70f);
                PointF b = P(r, 0.72f, 0.28f);
                float w = s * 0.085f;
                float nx = 0.7071f * w;
                float ny = 0.7071f * w;
                g->FillPolygon(inkB, gcnew cli::array<PointF> { PointF(a.X + nx, a.Y + ny), PointF(b.X + nx, b.Y + ny),
                    PointF(b.X - nx, b.Y - ny), PointF(a.X - nx, a.Y - ny) });
                float t = s * 0.15f;
                PointF tip = PointF(a.X - 0.7071f * t, a.Y + 0.7071f * t);
                g->FillPolygon(softB, gcnew cli::array<PointF> { PointF(a.X + nx, a.Y + ny), PointF(a.X - nx, a.Y - ny), tip });
                g->FillEllipse(inkB, tip.X - s * 0.025f, tip.Y - s * 0.025f, s * 0.05f, s * 0.05f);
                break;
            }
            case 11:  // laptop
            {
                UiStyle::FillRound(g, ink, B(r, 0.19f, 0.19f, 0.81f, 0.63f), s * 0.05f);
                UiStyle::FillRound(g, paper, B(r, 0.24f, 0.24f, 0.76f, 0.58f), s * 0.02f);
                g->FillPolygon(inkB, gcnew cli::array<PointF> { P(r, 0.09f, 0.67f), P(r, 0.91f, 0.67f), P(r, 0.83f, 0.78f), P(r, 0.17f, 0.78f) });
                break;
            }
            case 12:  // defter / ders notu
            {
                UiStyle::FillRound(g, ink, B(r, 0.27f, 0.13f, 0.77f, 0.87f), s * 0.05f);
                g->DrawLine(paperP, P(r, 0.40f, 0.36f), P(r, 0.68f, 0.36f));
                g->DrawLine(paperP, P(r, 0.40f, 0.49f), P(r, 0.68f, 0.49f));
                g->DrawLine(paperP, P(r, 0.40f, 0.62f), P(r, 0.60f, 0.62f));
                for (int i = 0; i < 5; i++)
                {
                    float y0 = 0.21f + i * 0.14f;
                    g->FillEllipse(paperB, B(r, 0.24f, y0, 0.31f, y0 + 0.07f));
                }
                break;
            }
            default:  // hediye kutusu
            {
                UiStyle::FillRound(g, ink, B(r, 0.21f, 0.40f, 0.79f, 0.85f), s * 0.05f);
                UiStyle::FillRound(g, UiTheme::Mix(ink, UiTheme::Ink(), 0.18f), B(r, 0.16f, 0.29f, 0.84f, 0.43f), s * 0.04f);
                g->FillRectangle(paperB, B(r, 0.46f, 0.29f, 0.54f, 0.85f));
                Pen^ bow = gcnew Pen(ink, s * 0.06f);
                g->DrawEllipse(bow, B(r, 0.31f, 0.13f, 0.50f, 0.28f));
                g->DrawEllipse(bow, B(r, 0.50f, 0.13f, 0.69f, 0.28f));
                delete bow;
                break;
            }
            }
            delete inkB;
            delete paperB;
            delete softB;
            delete inkP;
            delete paperP;
            g->SmoothingMode = oldMode;
        }

        // Beyaz daire içinde eşya (zincirde ve kartlarda "rozet")
        static void DrawBadge(Graphics^ g, String^ name, PointF center, float radius, Color ink)
        {
            SolidBrush^ w = gcnew SolidBrush(Color::White);
            Pen^ ring = gcnew Pen(UiTheme::Mix(ink, Color::White, 0.55f), 1.5f);
            g->FillEllipse(w, center.X - radius, center.Y - radius, radius * 2.0f, radius * 2.0f);
            g->DrawEllipse(ring, center.X - radius, center.Y - radius, radius * 2.0f, radius * 2.0f);
            delete w;
            delete ring;
            float k = radius * 0.72f;
            Draw(g, name, RectangleF(center.X - k, center.Y - k, k * 2.0f, k * 2.0f), ink, Color::White);
        }
    };

    // ------------------------------------------------------------------
    //  Dalgalı takas zinciri yardımcıları
    // ------------------------------------------------------------------
    public ref class ChainArt abstract sealed
    {
    public:
        // a'dan b'ye giden dalgalı yolda t (0..1) anındaki nokta.
        // amp: dalga yüksekliği, waves: dalga sayısı, phase: kayma (animasyon), bulge: dışa doğru kavis
        static PointF WaveAt(PointF a, PointF b, float t, float amp, float waves, float phase, float bulge)
        {
            float dx = b.X - a.X;
            float dy = b.Y - a.Y;
            float len = (float)Math::Sqrt(dx * dx + dy * dy);
            if (len < 0.001f) return a;
            float nx = -dy / len;
            float ny = dx / len;
            float env = (float)Math::Sin(Math::PI * t);
            float off = amp * (float)Math::Sin(2.0 * Math::PI * waves * t - phase) * env + bulge * env;
            return PointF(a.X + dx * t + nx * off, a.Y + dy * t + ny * off);
        }

        static cli::array<PointF>^ WavePath(PointF a, PointF b, float amp, float waves, float phase, float bulge, int steps)
        {
            if (steps < 2) steps = 2;
            cli::array<PointF>^ pts = gcnew cli::array<PointF>(steps + 1);
            for (int i = 0; i <= steps; i++) pts[i] = WaveAt(a, b, (float)i / steps, amp, waves, phase, bulge);
            return pts;
        }

        // Kavis zincirin dışına doğru olsun (merkezden uzağa)
        static float OutwardSign(PointF a, PointF b, PointF center)
        {
            float nx = -(b.Y - a.Y);
            float ny = b.X - a.X;
            float mx = (a.X + b.X) / 2.0f - center.X;
            float my = (a.Y + b.Y) / 2.0f - center.Y;
            float d = nx * mx + ny * my;
            if (Math::Abs(d) < 1.0f) return 1.0f;
            return d > 0.0f ? 1.0f : -1.0f;
        }

        // İsme göre sabit canlı renk (avatar)
        static Color ToneOf(String^ s)
        {
            cli::array<int>^ hex = gcnew cli::array<int> { 0x0D766C, 0x6C5CC4, 0x2563EB, 0xE2553E, 0x16884A, 0xD96A12, 0xD63384, 0x1E3A8A };
            int h = 0;
            if (s != nullptr)
                for (int i = 0; i < s->Length; i++) h = (h * 31 + (int)s[i]) & 0x7FFFFFFF;
            int v = hex[h % hex->Length];
            return Color::FromArgb((v >> 16) & 255, (v >> 8) & 255, v & 255);
        }

        // Kimlik numarası: 2026002 -> 2026•••02 (gizlilik için)
        static String^ MaskId(String^ id)
        {
            if (String::IsNullOrEmpty(id)) return L"";
            if (id->StartsWith(L"M-")) return L"Misafir";
            if (id->Length <= 5) return id;
            return id->Substring(0, 4) + L"•••" + id->Substring(id->Length - 2);
        }
    };

    // ------------------------------------------------------------------
    //  PIN: yuvarlak kutucuklar
    // ------------------------------------------------------------------
    public ref class PinArt abstract sealed
    {
    public:
        static void Draw(Graphics^ g, String^ pin, RectangleF area, Color accent)
        {
            g->SmoothingMode = SmoothingMode::AntiAlias;
            String^ d = (pin == nullptr) ? String::Empty : pin->Replace(L" ", L"");
            System::Drawing::Font^ f = gcnew System::Drawing::Font(L"Segoe UI Semibold", Math::Max(10.0f, area.Height * 0.36f));
            Color ink = UiTheme::Mix(accent, UiTheme::Ink(), 0.25f);
            if (String::Equals(d, L"✓"))
            {
                RectangleF one = RectangleF(area.X, area.Y, Math::Min(area.Width, area.Height * 2.4f), area.Height);
                UiStyle::FillRound(g, UiTheme::Mix(accent, Color::White, 0.86f), one, 14.0f);
                UiStyle::DrawIcon(g, (wchar_t)0xE73E, L"✓", one, accent, area.Height * 0.32f);
                delete f;
                return;
            }
            int n = Math::Max(4, d->Length);
            if (n > 8) n = 8;
            float gap = 10.0f;
            float w = Math::Min(area.Height * 0.92f, (area.Width - gap * (n - 1)) / n);
            for (int i = 0; i < n; i++)
            {
                RectangleF t = RectangleF(area.X + i * (w + gap), area.Y, w, area.Height);
                wchar_t c = (i < d->Length) ? d[i] : L'–';
                bool has = Char::IsLetterOrDigit(c);
                UiStyle::FillRound(g, has ? UiTheme::Mix(accent, Color::White, 0.88f) : UiStyle::FieldFill(), t, 12.0f);
                UiStyle::DrawRound(g, has ? UiTheme::Mix(accent, Color::White, 0.55f) : UiStyle::Line(), 1.2f, t, 12.0f);
                String^ txt = L"–";
                if (has) txt = Convert::ToString(c);
                TextRenderer::DrawText(g, txt, f, Rectangle((int)t.X, (int)t.Y, (int)t.Width, (int)t.Height),
                    has ? ink : UiStyle::Gray(), TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter | TextFormatFlags::NoPrefix);
            }
            delete f;
        }
    };

    // ------------------------------------------------------------------
    //  Arama önerileri: yuvarlak kutu, başlık "Bunu mu arıyorsunuz?"
    // ------------------------------------------------------------------
    public ref class SuggestHost : public Control
    {
    public:
        PickList^ Picks;

        SuggestHost()
        {
            SetStyle(ControlStyles::UserPaint | ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer |
                ControlStyles::ResizeRedraw, true);
            this->BackColor = Color::White;
            this->Visible = false;
            this->TabStop = false;
            headFont = gcnew System::Drawing::Font(L"Segoe UI Semibold", 9.0f);
            Picks = gcnew PickList();
            Picks->Location = Point(8, 38);
            this->Controls->Add(Picks);
        }

        void ShowRows(Point at, int width, int rows)
        {
            if (rows < 1) rows = 1;
            int listH = rows * Picks->ItemHeight + 2;
            this->Bounds = Rectangle(at.X, at.Y, width, 38 + listH + 10);
            Picks->Bounds = Rectangle(8, 38, width - 16, listH);
            ApplyShape();
            this->Visible = true;
            this->BringToFront();
            Invalidate();
        }

    protected:
        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            g->Clear(Color::White);
            UiStyle::DrawRound(g, UiStyle::Line(), 1.4f, RectangleF(0.7f, 0.7f, Width - 1.4f, Height - 1.4f), 14.0f);
            UiStyle::DrawIcon(g, (wchar_t)0xE721, L"?", RectangleF(14.0f, 9.0f, 20.0f, 22.0f), UiStyle::AccentText(), 10.0f);
            TextRenderer::DrawText(g, L"Bunu mu arıyorsunuz?", headFont, Point(38, 11), UiStyle::Gray(), TextFormatFlags::NoPrefix);
        }

        virtual void OnSizeChanged(EventArgs^ e) override
        {
            Control::OnSizeChanged(e);
            ApplyShape();
        }

    private:
        System::Drawing::Font^ headFont;

        void ApplyShape()
        {
            if (Width <= 0 || Height <= 0) return;
            GraphicsPath^ p = UiStyle::Round(RectangleF(0.0f, 0.0f, (float)Width, (float)Height), 14.0f);
            System::Drawing::Region^ old = this->Region;
            this->Region = gcnew System::Drawing::Region(p);
            delete p;
            if (old != nullptr) delete old;
        }
    };

    // ------------------------------------------------------------------
    //  Bildirim kutusu: yuvarlak kartlar, simge, saat
    // ------------------------------------------------------------------
    public ref class NotifView : public Control
    {
    public:
        NotifView(List<String^>^ list, int width)
        {
            SetStyle(ControlStyles::UserPaint | ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer |
                ControlStyles::ResizeRedraw, true);
            this->BackColor = Color::White;
            this->Cursor = Cursors::Hand;
            items = gcnew List<String^>();
            if (list != nullptr)
            {
                for each (String^ s in list)
                {
                    items->Add(s);
                    if (items->Count >= 8) break;
                }
            }
            hover = -1;
            fText = gcnew System::Drawing::Font(L"Segoe UI", 9.5f);
            fTime = gcnew System::Drawing::Font(L"Segoe UI", 8.5f);
            fHead = gcnew System::Drawing::Font(L"Segoe UI Semibold", 11.5f);
            tops = gcnew List<int>();
            heights = gcnew List<int>();
            int y = 54;
            for each (String^ s in items)
            {
                System::Drawing::Size sz = TextRenderer::MeasureText(TextOf(s), fText, System::Drawing::Size(width - 92, 1000),
                    TextFormatFlags::WordBreak | TextFormatFlags::NoPrefix);
                int h = Math::Max(56, Math::Min(sz.Height, 58) + 32);
                tops->Add(y);
                heights->Add(h);
                y += h + 4;
            }
            if (items->Count == 0) y = 160;
            this->Size = System::Drawing::Size(width, y + 8);
        }

        static String^ TimeOf(String^ s)
        {
            if (s->Length > 7 && s[2] == L':' && s[5] == L' ') return s->Substring(0, 5);
            return L"";
        }

        static String^ TextOf(String^ s)
        {
            if (s->Length > 7 && s[2] == L':' && s[5] == L' ') return s->Substring(5)->Trim();
            return s;
        }

        // Ana pencereden çağrılır: zil düğmesinin altında açılır
        static void ShowPopup(Control^ anchor, List<String^>^ list)
        {
            ToolStripDropDown^ dd = gcnew ToolStripDropDown();
            ModernMenuRenderer::Apply(dd);
            dd->Padding = System::Windows::Forms::Padding(2);
            NotifView^ v = gcnew NotifView(list, 390);
            ToolStripControlHost^ host = gcnew ToolStripControlHost(v);
            host->Margin = System::Windows::Forms::Padding(0);
            host->Padding = System::Windows::Forms::Padding(0);
            host->AutoSize = false;
            host->Size = v->Size;
            dd->Items->Add(host);
            dd->Show(anchor, Point(anchor->Width - v->Width, anchor->Height + 6));
        }

    protected:
        virtual void OnMouseMove(MouseEventArgs^ e) override
        {
            Control::OnMouseMove(e);
            int h = -1;
            for (int i = 0; i < tops->Count; i++)
                if (e->Y >= tops[i] && e->Y < tops[i] + heights[i]) h = i;
            if (h != hover) { hover = h; Invalidate(); }
        }

        virtual void OnMouseLeave(EventArgs^ e) override
        {
            Control::OnMouseLeave(e);
            hover = -1;
            Invalidate();
        }

        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            g->Clear(Color::White);
            TextRenderer::DrawText(g, L"Bildirimler", fHead, Point(18, 14), UiStyle::Navy(), TextFormatFlags::NoPrefix);
            if (items->Count > 0)
            {
                String^ cnt = String::Format(L"{0} bildirim", items->Count);
                System::Drawing::Size cs = TextRenderer::MeasureText(cnt, fTime);
                RectangleF pill = RectangleF((float)(Width - cs.Width - 34), 15.0f, (float)(cs.Width + 18), 24.0f);
                UiStyle::FillRound(g, UiStyle::AccentTint(0.88f), pill, 12.0f);
                TextRenderer::DrawText(g, cnt, fTime, Rectangle((int)pill.X, (int)pill.Y, (int)pill.Width, (int)pill.Height),
                    UiStyle::AccentText(), TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter | TextFormatFlags::NoPrefix);
            }
            Pen^ sep = gcnew Pen(UiStyle::Line(), 1.0f);
            g->DrawLine(sep, 16, 48, Width - 16, 48);
            delete sep;

            if (items->Count == 0)
            {
                UiStyle::FillRound(g, UiStyle::AccentTint(0.9f), RectangleF(Width / 2.0f - 26.0f, 66.0f, 52.0f, 52.0f), 26.0f);
                UiStyle::DrawIcon(g, (wchar_t)0xEA8F, L"!", RectangleF(Width / 2.0f - 26.0f, 66.0f, 52.0f, 52.0f), UiStyle::AccentText(), 16.0f);
                TextRenderer::DrawText(g, L"Henüz bildirimin yok.", fText, Rectangle(0, 124, Width, 24), UiStyle::Gray(),
                    TextFormatFlags::HorizontalCenter | TextFormatFlags::NoPrefix);
                return;
            }

            for (int i = 0; i < items->Count; i++)
            {
                int top = tops[i];
                int h = heights[i];
                RectangleF row = RectangleF(8.0f, (float)top, Width - 16.0f, (float)h);
                if (i == hover) UiStyle::FillRound(g, UiStyle::AccentTint(0.93f), row, 14.0f);
                String^ text = TextOf(items[i]);
                Color tone = Color::Empty;
                wchar_t glyph = 0;
                String^ fb = nullptr;
                KindOf(text, tone, glyph, fb);
                RectangleF ic = RectangleF(20.0f, top + 12.0f, 36.0f, 36.0f);
                UiStyle::FillRound(g, UiTheme::Mix(tone, Color::White, 0.86f), ic, 18.0f);
                UiStyle::DrawIcon(g, glyph, fb, ic, tone, 11.0f);
                TextRenderer::DrawText(g, text, fText, Rectangle(68, top + 8, Width - 92, h - 30), UiStyle::Navy(),
                    TextFormatFlags::WordBreak | TextFormatFlags::EndEllipsis | TextFormatFlags::NoPrefix);
                String^ when = TimeOf(items[i]);
                if (when->Length > 0)
                    TextRenderer::DrawText(g, when, fTime, Point(68, top + h - 22), UiStyle::Gray(), TextFormatFlags::NoPrefix);
            }
        }

    private:
        List<String^>^ items;
        List<int>^ tops;
        List<int>^ heights;
        int hover;
        System::Drawing::Font^ fText;
        System::Drawing::Font^ fTime;
        System::Drawing::Font^ fHead;

        static void KindOf(String^ text, Color% tone, wchar_t% glyph, String^% fallback)
        {
            String^ k = UiStyle::Fold(text);
            tone = UiStyle::Accent();
            glyph = (wchar_t)0xE946;     // bilgi
            fallback = L"i";
            if (k->Contains(L"takas") || k->Contains(L"dolab") || k->Contains(L"dolap"))
            {
                tone = UiTheme::Purple(); glyph = (wchar_t)0xE8AB; fallback = L"T";
            }
            else if (k->Contains(L"hayalet") || k->Contains(L"ceza") || k->Contains(L"dustu") || k->Contains(L"gelmedi"))
            {
                tone = UiTheme::Coral(); glyph = (wchar_t)0xE7BA; fallback = L"!";
            }
            else if (k->Contains(L"duyuru"))
            {
                tone = UiTheme::Argb(217, 106, 18); glyph = (wchar_t)0xE946; fallback = L"D";
            }
            else if (k->Contains(L"rezerv") || k->Contains(L"check-in") || k->Contains(L"masa") || k->Contains(L"sira"))
            {
                tone = UiTheme::Teal(); glyph = (wchar_t)0xE787; fallback = L"R";
            }
            else if (k->Contains(L"hos geldin") || k->Contains(L"tamamland"))
            {
                tone = UiTheme::Green(); glyph = (wchar_t)0xE73E; fallback = L"✓";
            }
        }
    };

    // ------------------------------------------------------------------
    //  Ana sayfa sağ sütun kartı (temel sınıf)
    //  K: ekran ölçeği (tasarım 120 dpi = 1.0; 100% ekranda 0.8). Bütün
    //  boşluklar K ile çarpılır, böylece her ekranda kart taşmaz.
    // ------------------------------------------------------------------
    public ref class HomeCard : public Control
    {
    public:
        event CardActionHandler^ CardClicked;
        String^ Title;
        float K;

        HomeCard(String^ title)
        {
            SetStyle(ControlStyles::UserPaint | ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer |
                ControlStyles::ResizeRedraw, true);
            Title = title;
            K = 1.0f;
            fTitle = gcnew System::Drawing::Font(L"Segoe UI Semibold", 12.0f);
            fText = gcnew System::Drawing::Font(L"Segoe UI", 9.5f);
            fSmall = gcnew System::Drawing::Font(L"Segoe UI", 8.5f);
            fBold = gcnew System::Drawing::Font(L"Segoe UI Semibold", 9.5f);
            hits = gcnew List<RectangleF>();
            acts = gcnew List<String^>();
            hover = -1;
        }

    protected:
        System::Drawing::Font^ fTitle;
        System::Drawing::Font^ fText;
        System::Drawing::Font^ fSmall;
        System::Drawing::Font^ fBold;
        List<RectangleF>^ hits;
        List<String^>^ acts;
        int hover;

        // tasarım pikselini ekran pikseline çevirir
        int P(float v) { return (int)Math::Round(v * K); }
        float F(float v) { return v * K; }

        // Kartın içi (başlığın altı); türetilen kartlar çizer
        virtual void PaintBody(Graphics^ g, int top) {}

        // Başlığın sağına küçük yazı (örn. "şu an")
        virtual String^ Badge() { return nullptr; }

        void AddHit(RectangleF r, String^ act)
        {
            hits->Add(r);
            acts->Add(act);
        }

        bool IsHover(String^ act)
        {
            return hover >= 0 && hover < acts->Count && String::Equals(acts[hover], act);
        }

        // Yuvarlak küçük düğme (pill) çizer ve tıklanabilir yapar. right: sağ kenar
        RectangleF Pill(Graphics^ g, String^ text, float right, float y, bool primary, String^ act)
        {
            System::Drawing::Size sz = TextRenderer::MeasureText(text, fBold);
            RectangleF r = RectangleF(right - sz.Width - F(26.0f), y, sz.Width + F(26.0f), F(30.0f));
            bool hov = IsHover(act);
            Color fill = primary ? UiStyle::Accent() : UiStyle::AccentTint(hov ? 0.80f : 0.88f);
            if (primary && hov) fill = UiTheme::Mix(fill, UiTheme::Ink(), 0.12f);
            Color tc = primary ? UiTheme::TextOn(fill) : UiStyle::AccentText();
            UiStyle::FillRound(g, fill, r, r.Height / 2.0f);
            TextRenderer::DrawText(g, text, fBold, Rectangle((int)r.X, (int)r.Y, (int)r.Width, (int)r.Height), tc,
                TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter | TextFormatFlags::NoPrefix);
            AddHit(r, act);
            return r;
        }

        // Altı çizili gibi duran yazı bağlantısı ("Tümü →")
        RectangleF Link(Graphics^ g, String^ text, float right, float y, String^ act)
        {
            System::Drawing::Size sz = TextRenderer::MeasureText(text, fBold);
            RectangleF r = RectangleF(right - sz.Width - F(4.0f), y, sz.Width + F(4.0f), (float)sz.Height);
            Color c = IsHover(act) ? UiStyle::Accent() : UiStyle::AccentText();
            TextRenderer::DrawText(g, text, fBold, Point((int)r.X, (int)r.Y), c, TextFormatFlags::NoPrefix);
            AddHit(r, act);
            return r;
        }

        static Color BackOf(Control^ c)
        {
            while (c != nullptr)
            {
                if (c->BackColor.A == 255) return c->BackColor;
                c = c->Parent;
            }
            return Color::White;
        }

        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            g->Clear(BackOf(Parent));
            hits->Clear();
            acts->Clear();
            float rad = F(18.0f);
            RectangleF card = RectangleF(1.0f, 1.0f, Width - 2.0f, Height - 4.0f);
            UiStyle::FillRound(g, Color::FromArgb(14, 24, 39, 71), RectangleF(card.X, card.Y + 2.0f, card.Width, card.Height), rad);
            UiStyle::FillRound(g, Color::White, card, rad);
            UiStyle::DrawRound(g, UiStyle::Line(), 1.0f, card, rad);
            TextRenderer::DrawText(g, Title, fTitle, Point(P(18), P(14)), UiStyle::Navy(), TextFormatFlags::NoPrefix);
            String^ badge = Badge();
            if (!String::IsNullOrEmpty(badge))
            {
                int tw = TextRenderer::MeasureText(Title, fTitle).Width;
                float bx = P(18) + tw + F(4.0f);
                float by = P(14) + TextRenderer::MeasureText(Title, fTitle).Height / 2.0f;
                SolidBrush^ live = gcnew SolidBrush(UiTheme::Green());
                g->FillEllipse(live, bx, by - F(4.0f), F(8.0f), F(8.0f));
                delete live;
                TextRenderer::DrawText(g, badge, fSmall, Point((int)(bx + F(12.0f)), (int)(by - F(9.0f))), UiStyle::Gray(), TextFormatFlags::NoPrefix);
            }
            PaintBody(g, P(50));
        }

        virtual void OnMouseMove(MouseEventArgs^ e) override
        {
            Control::OnMouseMove(e);
            int h = -1;
            for (int i = 0; i < hits->Count; i++)
                if (hits[i].Contains((float)e->X, (float)e->Y)) h = i;
            if (h != hover)
            {
                hover = h;
                this->Cursor = (h >= 0) ? Cursors::Hand : Cursors::Default;
                Invalidate();
            }
        }

        virtual void OnMouseLeave(EventArgs^ e) override
        {
            Control::OnMouseLeave(e);
            if (hover != -1) { hover = -1; Invalidate(); }
            this->Cursor = Cursors::Default;
        }

        virtual void OnMouseClick(MouseEventArgs^ e) override
        {
            Control::OnMouseClick(e);
            for (int i = 0; i < hits->Count; i++)
            {
                if (hits[i].Contains((float)e->X, (float)e->Y))
                {
                    CardClicked(this, acts[i]);
                    return;
                }
            }
        }
    };

    // ------------------------------------------------------------------
    //  Ana sayfa: son duyurular (yalnızca kurum yöneticisi yazabilir)
    //  "Tümü →" Duyurular sayfasını açar.
    // ------------------------------------------------------------------
    public ref class AnnounceCard : public HomeCard
    {
    public:
        bool CanPost;

        AnnounceCard() : HomeCard(L"Duyurular")
        {
            CanPost = false;
            lines = gcnew List<String^>();
            Reload();
        }

        void Reload()
        {
            lines = CampusNotes::LoadAnnouncements();
            Invalidate();
        }

    protected:
        virtual void PaintBody(Graphics^ g, int top) override
        {
            if (CanPost) Pill(g, L"+ Yaz", Width - F(14.0f), F(12.0f), true, L"post");
            if (lines->Count == 0)
            {
                String^ msg = L"Henüz duyuru yok. Okul yönetiminin duyuruları burada görünür.";
                if (CanPost) msg = L"Henüz duyuru yok. Öğrencilerin göreceği duyuruyu \"+ Yaz\" ile ekle.";
                TextRenderer::DrawText(g, msg, fText, Rectangle(P(18), top, Width - P(36), Height - top - P(10)), UiStyle::Gray(),
                    TextFormatFlags::WordBreak | TextFormatFlags::NoPrefix);
                return;
            }
            int linkH = TextRenderer::MeasureText(L"Tümü", fBold).Height;
            int bottom = Height - linkH - P(14);
            int y = top - P(4);
            int shown = 0;
            for (int i = 0; i < lines->Count && shown < 2; i++)
            {
                String^ text = CampusNotes::TextOf(lines[i]);
                int textW = Width - P(66);
                System::Drawing::Size sz = TextRenderer::MeasureText(text, fText, System::Drawing::Size(textW, 400),
                    TextFormatFlags::WordBreak | TextFormatFlags::NoPrefix);
                int textH = Math::Min(sz.Height, TextRenderer::MeasureText(L"A", fText).Height * 2);
                int h = textH + TextRenderer::MeasureText(L"A", fSmall).Height + P(4);
                if (y + h > bottom) break;
                Color tone = (i == 0) ? UiTheme::Argb(217, 106, 18) : UiStyle::Accent();
                RectangleF dot = RectangleF(F(18.0f), y + F(2.0f), F(26.0f), F(26.0f));
                UiStyle::FillRound(g, UiTheme::Mix(tone, Color::White, 0.85f), dot, F(13.0f));
                UiStyle::DrawIcon(g, (wchar_t)0xE789, L"!", dot, tone, 9.0f);
                TextRenderer::DrawText(g, text, (i == 0) ? fBold : fText, Rectangle(P(52), y, textW, textH), UiStyle::Navy(),
                    TextFormatFlags::WordBreak | TextFormatFlags::EndEllipsis | TextFormatFlags::NoPrefix);
                TextRenderer::DrawText(g, CampusNotes::WhenOf(lines[i]), fSmall, Point(P(52), y + textH + P(2)), UiStyle::Gray(), TextFormatFlags::NoPrefix);
                y += h + P(8);
                shown++;
            }
            String^ more = L"Tümü →";
            if (lines->Count > shown) more = String::Format(L"Tümü ({0}) →", lines->Count);
            Link(g, more, Width - F(16.0f), (float)(Height - linkH - P(12)), L"all");
        }

    private:
        List<String^>^ lines;
    };

    // ------------------------------------------------------------------
    //  Duyurular sayfası: bütün duyurular, en yenisi üstte (yönetici silebilir)
    // ------------------------------------------------------------------
    public ref class AnnounceBoard : public HomeCard
    {
    public:
        bool CanDelete;

        AnnounceBoard() : HomeCard(L"Tüm duyurular")
        {
            CanDelete = false;
            lines = gcnew List<String^>();
        }

        void Reload()
        {
            lines = CampusNotes::LoadAnnouncements();
            Invalidate();
        }

        int Count() { return lines->Count; }

        // Bütün duyuruların sığacağı yükseklik (sayfa kaydırılır)
        int NeededHeight()
        {
            int h = P(56);
            if (lines->Count == 0) return h + P(90);
            for each (String^ l in lines) h += RowHeight(l) + P(10);
            return h + P(10);
        }

    protected:
        virtual String^ Badge() override
        {
            if (lines->Count == 0) return nullptr;
            return String::Format(L"{0} duyuru", lines->Count);
        }

        virtual void PaintBody(Graphics^ g, int top) override
        {
            if (lines->Count == 0)
            {
                RectangleF ic = RectangleF(F(18.0f), (float)top, F(44.0f), F(44.0f));
                UiStyle::FillRound(g, UiStyle::AccentTint(0.9f), ic, F(22.0f));
                UiStyle::DrawIcon(g, (wchar_t)0xE789, L"!", ic, UiStyle::AccentText(), 13.0f);
                String^ msg = L"Henüz duyuru yok. Okul yönetimi bir duyuru yazınca burada ve ana sayfada görünür.";
                if (CanDelete) msg = L"Henüz duyuru yok. Yukarıdaki kutudan ilk duyuruyu yaz.";
                TextRenderer::DrawText(g, msg, fText, Rectangle(P(74), top + P(10), Width - P(92), P(60)), UiStyle::Gray(),
                    TextFormatFlags::WordBreak | TextFormatFlags::NoPrefix);
                return;
            }
            int y = top;
            for (int i = 0; i < lines->Count; i++)
            {
                int h = RowHeight(lines[i]);
                RectangleF row = RectangleF(F(14.0f), (float)y, Width - F(28.0f), (float)h);
                UiStyle::FillRound(g, UiStyle::AccentTint(0.95f), row, F(14.0f));
                Color tone = (i == 0) ? UiTheme::Argb(217, 106, 18) : UiStyle::Accent();
                RectangleF ic = RectangleF(F(26.0f), y + F(14.0f), F(34.0f), F(34.0f));
                UiStyle::FillRound(g, UiTheme::Mix(tone, Color::White, 0.84f), ic, F(17.0f));
                UiStyle::DrawIcon(g, (wchar_t)0xE789, L"!", ic, tone, 11.0f);
                String^ when = CampusNotes::WhenOf(lines[i]);
                TextRenderer::DrawText(g, when, fSmall, Point(P(74), y + P(10)), UiStyle::Gray(), TextFormatFlags::NoPrefix);
                if (when->StartsWith(L"Bugün"))
                {
                    int ww = TextRenderer::MeasureText(when, fSmall).Width;
                    RectangleF pill = RectangleF((float)(P(74) + ww + P(6)), y + F(9.0f), F(44.0f), F(18.0f));
                    UiStyle::FillRound(g, UiTheme::Mix(UiTheme::Coral(), Color::White, 0.82f), pill, F(9.0f));
                    TextRenderer::DrawText(g, L"YENİ", fSmall, Rectangle((int)pill.X, (int)pill.Y, (int)pill.Width, (int)pill.Height), UiTheme::Coral(),
                        TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter | TextFormatFlags::NoPrefix);
                }
                TextRenderer::DrawText(g, CampusNotes::TextOf(lines[i]), fText, Rectangle(P(74), y + P(30), TextWidth(), h - P(36)),
                    UiStyle::Navy(), TextFormatFlags::WordBreak | TextFormatFlags::NoPrefix);
                if (CanDelete)
                {
                    RectangleF x = RectangleF(Width - F(58.0f), y + F(12.0f), F(28.0f), F(28.0f));
                    String^ act = L"del:" + Convert::ToString(i);
                    if (IsHover(act)) UiStyle::FillRound(g, UiTheme::Mix(UiTheme::Coral(), Color::White, 0.82f), x, F(14.0f));
                    UiStyle::DrawIcon(g, (wchar_t)0xE74D, L"x", x, IsHover(act) ? UiTheme::Coral() : UiStyle::Gray(), 9.0f);
                    AddHit(x, act);
                }
                y += h + P(10);
            }
        }

    private:
        List<String^>^ lines;

        int TextWidth() { return Math::Max(P(120), Width - P(74) - P(70)); }

        int RowHeight(String^ line)
        {
            System::Drawing::Size sz = TextRenderer::MeasureText(CampusNotes::TextOf(line), fText, System::Drawing::Size(TextWidth(), 2000),
                TextFormatFlags::WordBreak | TextFormatFlags::NoPrefix);
            return Math::Max(P(64), sz.Height + P(42));
        }
    };

    // ------------------------------------------------------------------
    //  Ortak çalışma odası: şu an kütüphane / grup odalarında kimler var
    // ------------------------------------------------------------------
    public ref class StudyCard : public HomeCard
    {
    public:
        StudyCard() : HomeCard(L"Ortak çalışma odası")
        {
            people = gcnew List<cli::array<String^>^>();
            phase = 0.0f;
        }

        // her satır: { ad (kısaltılmış), yer, "bitiş 16:00" }
        void SetPeople(List<cli::array<String^>^>^ rows)
        {
            people = rows;
            if (people == nullptr) people = gcnew List<cli::array<String^>^>();
            Invalidate();
        }

        float phase;

        // Kimse yoksa çizim (hafif hareketli) gösterilir
        bool IsEmpty() { return people->Count == 0; }

    protected:
        virtual String^ Badge() override { return L"şu an"; }

        virtual void PaintBody(Graphics^ g, int top) override
        {
            int pillY = Height - P(46);
            if (people->Count == 0)
            {
                int textH = TextRenderer::MeasureText(L"A", fText).Height * 2;
                int textY = pillY - textH - P(6);
                PaintIllustration(g, RectangleF(F(18.0f), (float)top - F(4.0f), Width - F(36.0f), (float)(textY - top)));
                TextRenderer::DrawText(g, L"Şu an ortak odada kimse yok. İlk sen başla!", fText,
                    Rectangle(P(14), textY, Width - P(28), textH), UiStyle::Gray(),
                    TextFormatFlags::HorizontalCenter | TextFormatFlags::WordBreak | TextFormatFlags::NoPrefix);
                float pw = TextRenderer::MeasureText(L"Grup odası ayır", fBold).Width + F(26.0f);
                Pill(g, L"Grup odası ayır", (Width + pw) / 2.0f, (float)pillY, true, L"book-group");
                return;
            }
            int rowH = P(46);
            int y = top;
            int shown = 0;
            for (int i = 0; i < people->Count; i++)
            {
                if (y + rowH > pillY - P(4)) break;
                cli::array<String^>^ p = people[i];
                Color tone = ChainArt::ToneOf(p[0]);
                RectangleF av = RectangleF(F(18.0f), y + F(2.0f), F(36.0f), F(36.0f));
                UiStyle::FillRound(g, tone, av, F(18.0f));
                TextRenderer::DrawText(g, AccountRules::Initials(p[0]), fBold, Rectangle((int)av.X, (int)av.Y, (int)av.Width, (int)av.Height),
                    Color::White, TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter | TextFormatFlags::NoPrefix);
                SolidBrush^ online = gcnew SolidBrush(UiTheme::Green());
                SolidBrush^ ring = gcnew SolidBrush(Color::White);
                g->FillEllipse(ring, av.Right - F(11.0f), av.Bottom - F(11.0f), F(12.0f), F(12.0f));
                g->FillEllipse(online, av.Right - F(9.0f), av.Bottom - F(9.0f), F(8.0f), F(8.0f));
                delete online;
                delete ring;
                TextRenderer::DrawText(g, p[0], fBold, Point(P(64), y), UiStyle::Navy(), TextFormatFlags::NoPrefix);
                String^ where = p[1];
                if (p->Length > 2 && !String::IsNullOrEmpty(p[2])) where = where + L" · " + p[2];
                TextRenderer::DrawText(g, where, fSmall, Rectangle(P(64), y + TextRenderer::MeasureText(L"A", fBold).Height, Width - P(80), P(20)),
                    UiStyle::Gray(), TextFormatFlags::EndEllipsis | TextFormatFlags::NoPrefix);
                y += rowH;
                shown++;
            }
            if (people->Count > shown)
                TextRenderer::DrawText(g, String::Format(L"+{0} kişi daha", people->Count - shown), fSmall, Point(P(18), pillY + P(6)),
                    UiStyle::Gray(), TextFormatFlags::NoPrefix);
            Pill(g, L"Sen de katıl", Width - F(16.0f), (float)pillY, false, L"book-group");
        }

    private:
        List<cli::array<String^>^>^ people;

        // Soyut çizim: yumuşak daireler, masa, lamba, kitap ve termos
        void PaintIllustration(Graphics^ g, RectangleF r)
        {
            if (r.Height < 24.0f) return;
            Color a = UiStyle::Accent();
            float cx = r.X + r.Width / 2.0f;
            float cy = r.Y + r.Height / 2.0f;
            float k = Math::Min(r.Width, r.Height * 1.25f);
            float wob = (float)Math::Sin(phase) * 2.5f * K;
            SolidBrush^ b1 = gcnew SolidBrush(UiTheme::Mix(a, Color::White, 0.86f));
            SolidBrush^ b2 = gcnew SolidBrush(UiTheme::Mix(UiTheme::Yellow(), Color::White, 0.70f));
            SolidBrush^ b3 = gcnew SolidBrush(UiTheme::Mix(UiTheme::Purple(), Color::White, 0.82f));
            g->FillEllipse(b1, cx - k * 0.40f, cy - k * 0.34f + wob, k * 0.62f, k * 0.62f);
            g->FillEllipse(b2, cx + k * 0.08f, cy - k * 0.38f - wob, k * 0.32f, k * 0.32f);
            g->FillEllipse(b3, cx + k * 0.22f, cy + k * 0.02f + wob, k * 0.22f, k * 0.22f);
            delete b1;
            delete b2;
            delete b3;
            Pen^ desk = gcnew Pen(UiTheme::Mix(a, UiTheme::Ink(), 0.35f), Math::Max(2.0f, k * 0.03f));
            desk->StartCap = LineCap::Round;
            desk->EndCap = LineCap::Round;
            float dy = cy + k * 0.18f;
            g->DrawLine(desk, cx - k * 0.34f, dy, cx + k * 0.34f, dy);
            g->DrawLine(desk, cx - k * 0.27f, dy, cx - k * 0.27f, dy + k * 0.16f);
            g->DrawLine(desk, cx + k * 0.27f, dy, cx + k * 0.27f, dy + k * 0.16f);
            g->DrawLine(desk, cx + k * 0.20f, dy, cx + k * 0.20f, dy - k * 0.20f);
            g->DrawLine(desk, cx + k * 0.20f, dy - k * 0.20f, cx + k * 0.11f, dy - k * 0.26f);
            SolidBrush^ shade = gcnew SolidBrush(UiTheme::Yellow());
            g->FillPie(shade, cx + k * 0.01f, dy - k * 0.33f, k * 0.16f, k * 0.16f, 180.0f, 180.0f);
            delete shade;
            delete desk;
            ItemArt::Draw(g, L"kitap", RectangleF(cx - k * 0.24f, dy - k * 0.21f, k * 0.20f, k * 0.20f), UiStyle::Accent(), Color::White);
            ItemArt::Draw(g, L"termos", RectangleF(cx - k * 0.05f, dy - k * 0.18f, k * 0.17f, k * 0.17f), UiTheme::Coral(), Color::White);
        }
    };

    // ------------------------------------------------------------------
    //  Açılış saatleri: kütüphane ve yemekhane · hafta içi / hafta sonu
    //  Bugün geçerli satır kalın; sağda "Açık · 23:00'e kadar" etiketi
    // ------------------------------------------------------------------
    public ref class HoursCard : public HomeCard
    {
    public:
        HoursCard() : HomeCard(L"Açılış saatleri") {}

    protected:
        virtual void PaintBody(Graphics^ g, int top) override
        {
            DateTime now = DateTime::Now;
            bool weekend = now.DayOfWeek == DayOfWeek::Saturday || now.DayOfWeek == DayOfWeek::Sunday;
            int nowMin = now.Hour * 60 + now.Minute;
            cli::array<String^>^ keys = gcnew cli::array<String^> { L"kutuphane", L"yemekhane" };
            cli::array<String^>^ names = gcnew cli::array<String^> { L"Kütüphane", L"Yemekhane" };
            cli::array<String^>^ items = gcnew cli::array<String^> { L"kitap", L"termos" };
            cli::array<Color>^ tones = gcnew cli::array<Color> { UiTheme::Purple(), UiTheme::Argb(217, 106, 18) };
            int lineH = TextRenderer::MeasureText(L"A", fSmall).Height;
            int nameH = TextRenderer::MeasureText(L"A", fBold).Height;
            int y = top - P(2);
            for (int i = 0; i < 2; i++)
            {
                String^ wd = CampusNotes::Hours(keys[i], false);
                String^ we = CampusNotes::Hours(keys[i], true);
                String^ info = nullptr;
                bool open = CampusNotes::OpenNow(weekend ? we : wd, nowMin, info);
                RectangleF ic = RectangleF(F(18.0f), y + F(2.0f), F(34.0f), F(34.0f));
                UiStyle::FillRound(g, UiTheme::Mix(tones[i], Color::White, 0.85f), ic, F(17.0f));
                ItemArt::Draw(g, items[i], RectangleF(ic.X + F(7.0f), ic.Y + F(7.0f), F(20.0f), F(20.0f)), tones[i], Color::White);
                TextRenderer::DrawText(g, names[i], fBold, Point(P(62), y), UiStyle::Navy(), TextFormatFlags::NoPrefix);

                // durum etiketi (sağda)
                Color st = UiTheme::Coral();
                String^ stText = L"Kapalı · " + info;
                if (open) { st = UiTheme::Green(); stText = L"Açık · " + info; }
                System::Drawing::Size ss = TextRenderer::MeasureText(stText, fSmall);
                float pw = ss.Width + F(14.0f);
                RectangleF pill = RectangleF(Width - F(16.0f) - pw, y + F(1.0f), pw, ss.Height + F(4.0f));
                UiStyle::FillRound(g, UiTheme::Mix(st, Color::White, 0.86f), pill, pill.Height / 2.0f);
                TextRenderer::DrawText(g, stText, fSmall, Rectangle((int)pill.X, (int)pill.Y, (int)pill.Width, (int)pill.Height), st,
                    TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter | TextFormatFlags::NoPrefix);

                // hafta içi / hafta sonu satırları (bugünkü kalın)
                int ly = y + nameH + P(2);
                DrawLine(g, L"Hafta içi", wd, P(62), ly, !weekend);
                DrawLine(g, L"Hafta sonu", we, P(62), ly + lineH + P(2), weekend);
                y = ly + 2 * (lineH + P(2)) + P(10);
            }
        }

    private:
        void DrawLine(Graphics^ g, String^ label, String^ spec, int x, int y, bool today)
        {
            String^ text = label + L": " + spec->Replace(L",", L" ·")->Replace(L"-", L"–");
            System::Drawing::Font^ f = today ? fBold : fSmall;
            Color c = today ? UiStyle::Navy() : UiStyle::Gray();
            TextRenderer::DrawText(g, text, f, Rectangle(x, y, Width - x - P(14), TextRenderer::MeasureText(L"A", f).Height),
                c, TextFormatFlags::EndEllipsis | TextFormatFlags::NoPrefix);
        }
    };
}
