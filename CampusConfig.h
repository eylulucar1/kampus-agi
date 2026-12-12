#pragma once
// =====================================================================
//  CampusConfig.h  -  Kurum (okul) kampus kurulumu
//
//  Her okul kendi kampusunu "Kampus Kurulumu" ekranindan kurar:
//  plan resmini yukler, binalari / girisleri / dolaplari tiklayarak
//  koyar, yollari cizer ve her binadaki masa / oda sayilarini yazar.
//
//  Bilgiler data/kurum/ klasorunde UTF-8 CSV olarak saklanir; Excel ile
//  de acilip duzenlenebilir:
//    kurum.txt     ad=..., kampus=..., harita=harita.png, olcek=0.5, genislik=, yukseklik=
//    noktalar.csv  id;tur;kategori;ad;x;y;kutuX;kutuY;kutuG;kutuH
//    yollar.csv    a;b;merdiven
//    alanlar.csv   bina;kat;tur;adet;kisi;sessiz;priz;pencere;etiket
//                  (etiket: alanin adi / notu, "#" ile baslarsa ders etiketi)
//
//  Uygulama data/kurum/noktalar.csv varsa "kurum modunda" acilir: her sey
//  bos baslar, ornek kisi / rezervasyon olmaz. Sunum icin demo modu ayri.
// =====================================================================
namespace CampusReservationNetwork {

    using namespace System;
    using namespace System::IO;
    using namespace System::Text;
    using namespace System::Drawing;
    using namespace System::Globalization;
    using namespace System::Collections::Generic;

    // Haritadaki nokta turu
    public enum class PointKind { Building = 0, Gate = 1, Junction = 2, Locker = 3 };

    // Bina kategorisi (ana sayfa kartlariyla ayni sira)
    public enum class BuildingKind { Faculty = 0, Library = 1, Cafeteria = 2, Sports = 3, Parking = 4, LockerHall = 5, Other = 6 };

    // Rezerve edilebilir alan turu
    public enum class SpaceKind { Classroom = 0, QuietDesk = 1, ComputerDesk = 2, GroupRoom = 3, SportsField = 4, ParkingSpot = 5, Dining = 6, Hall = 7 };

    public ref class CampusPoint
    {
    public:
        String^ Id;            // "B1", "G1", "J1", "L1" ...
        PointKind Kind;
        BuildingKind Category; // yalnizca binalar icin
        String^ Name;
        float X;               // graf dugumu: binanin kapisi / kavsak
        float Y;
        RectangleF Box;        // plan resmi yoksa cizilen bina kutusu (bos olabilir)

        CampusPoint() : Kind(PointKind::Junction), Category(BuildingKind::Other), X(0), Y(0)
        {
            Id = L"";
            Name = L"";
            Box = RectangleF::Empty;
        }
    };

    public ref class CampusRoad
    {
    public:
        String^ A;
        String^ B;
        bool Stairs;           // merdivenli: engelsiz rotada kullanilmaz
    };

    public ref class CampusSpace
    {
    public:
        String^ Building;      // bina Id
        String^ Floor;         // "Zemin", "1", "2" ...
        SpaceKind Kind;
        int Count;             // adet (80 masa, 6 grup odasi ...)
        int Seats;             // birim basina kisi (grup odasi 6, derslik 40 ...)
        bool Quiet;
        bool Outlet;
        bool Window;
        String^ Tag;           // ad / not ("Hasan Polatkan", "Hali saha"); "#" ile baslarsa ders etiketi (#VeriYapilari)

        CampusSpace() : Kind(SpaceKind::QuietDesk), Count(0), Seats(1), Quiet(false), Outlet(false), Window(false)
        {
            Building = L"";
            Floor = L"1";
            Tag = L"";
        }
    };

    public ref class CampusConfig
    {
    public:
        String^ Institution;
        String^ Campus;
        String^ MapImage;      // data/kurum altindaki dosya adi (bos: plan resmi yok)
        float MetersPerUnit;   // harita birimi -> metre
        float Width;           // harita mantiksal genisligi (plan resmi varsa resmin boyutu)
        float Height;
        List<CampusPoint^>^ Points;
        List<CampusRoad^>^ Roads;
        List<CampusSpace^>^ Spaces;

        CampusConfig()
        {
            Institution = L"";
            Campus = L"";
            MapImage = L"";
            MetersPerUnit = 0.5f;
            Width = 1000.0f;
            Height = 700.0f;
            Points = gcnew List<CampusPoint^>();
            Roads = gcnew List<CampusRoad^>();
            Spaces = gcnew List<CampusSpace^>();
        }

        // ------------------------------------------------------------ adlar
        static cli::array<String^>^ CategoryNames()
        {
            return gcnew cli::array<String^> { L"Fak\u00fclte / derslik binas\u0131", L"K\u00fct\u00fcphane", L"Yemekhane",
                L"Spor alan\u0131", L"Otopark", L"Dolap binas\u0131", L"Di\u011fer" };
        }

        static cli::array<String^>^ SpaceNames()
        {
            return gcnew cli::array<String^> { L"Derslik", L"Sessiz masa", L"Bilgisayarl\u0131 masa",
                L"Grup odas\u0131", L"Spor sahas\u0131", L"Park yeri", L"Yemek salonu", L"Konferans salonu" };
        }

        static String^ SpaceName(SpaceKind k) { return SpaceNames()[(int)k]; }

        static String^ FloorText(String^ floor)
        {
            if (String::IsNullOrWhiteSpace(floor)) return L"";
            int n = 0;
            if (Int32::TryParse(floor->Trim(), n)) return String::Format(L"{0}. kat", n);
            return floor->Trim();
        }

        // ------------------------------------------------------------ yardimcilar
        static String^ Folder() { return L"data/kurum"; }

        static bool Exists() { return File::Exists(Path::Combine(Folder(), L"noktalar.csv")); }

        CampusPoint^ Find(String^ id)
        {
            if (id == nullptr) return nullptr;
            for each (CampusPoint^ p in Points)
                if (String::Equals(p->Id, id)) return p;
            return nullptr;
        }

        String^ NewId(String^ prefix)
        {
            int n = 1;
            while (Find(prefix + Convert::ToString(n)) != nullptr) n++;
            return prefix + Convert::ToString(n);
        }

        int CountOf(PointKind kind)
        {
            int n = 0;
            for each (CampusPoint^ p in Points) if (p->Kind == kind) n++;
            return n;
        }

        bool HasRoad(String^ a, String^ b)
        {
            for each (CampusRoad^ r in Roads)
                if ((String::Equals(r->A, a) && String::Equals(r->B, b)) || (String::Equals(r->A, b) && String::Equals(r->B, a)))
                    return true;
            return false;
        }

        void AddRoad(String^ a, String^ b, bool stairs)
        {
            if (String::Equals(a, b) || HasRoad(a, b)) return;
            CampusRoad^ r = gcnew CampusRoad();
            r->A = a;
            r->B = b;
            r->Stairs = stairs;
            Roads->Add(r);
        }

        void RemovePoint(CampusPoint^ p)
        {
            if (p == nullptr) return;
            Points->Remove(p);
            for (int i = Roads->Count - 1; i >= 0; i--)
                if (String::Equals(Roads[i]->A, p->Id) || String::Equals(Roads[i]->B, p->Id)) Roads->RemoveAt(i);
            for (int i = Spaces->Count - 1; i >= 0; i--)
                if (String::Equals(Spaces[i]->Building, p->Id)) Spaces->RemoveAt(i);
        }

        float Distance(CampusPoint^ a, CampusPoint^ b)
        {
            float dx = a->X - b->X;
            float dy = a->Y - b->Y;
            return (float)Math::Sqrt(dx * dx + dy * dy);
        }

        // Masa kodunda kullanilan kisa bina kodu: "Ziraat Bankasi Kutuphanesi" -> "ZBK"
        String^ CodeOf(CampusPoint^ b)
        {
            String^ code = Initials(b->Name);
            if (code->Length == 0) code = b->Id;
            // ayni kodu alan baska bina varsa sonuna Id eklenir
            for each (CampusPoint^ o in Points)
            {
                if (o == b || o->Kind != PointKind::Building) continue;
                if (String::Equals(Initials(o->Name), code)) return code + b->Id->Substring(1);
            }
            return code;
        }

        // Haritadaki etiket: adin " . " oncesi ("C Blok . Hukuk, Siyasal" -> "C Blok")
        static String^ ShortName(String^ name)
        {
            if (name == nullptr) return L"";
            int i = name->IndexOf(L" \u00b7 ");
            if (i > 0) return name->Substring(0, i)->Trim();
            return name;
        }

        // Kod: kisa adin bas harfleri ("C Blok" -> "CB"); tek kelimeyse ilk 3 harf ("Kutuphane" -> "KUT")
        static String^ Initials(String^ name)
        {
            StringBuilder^ sb = gcnew StringBuilder();
            if (name == nullptr) return L"";
            cli::array<String^>^ words = ShortName(name)->Split(gcnew cli::array<wchar_t> { L' ', L'-', L'/' }, StringSplitOptions::RemoveEmptyEntries);
            if (words->Length == 1)
            {
                for each (wchar_t ch in words[0])
                {
                    wchar_t c = Fold(ch);
                    if (Char::IsLetterOrDigit(c) && sb->Length < 3) sb->Append(Char::ToUpperInvariant(c));
                }
                return sb->ToString();
            }
            for each (String^ w in words)
            {
                wchar_t c = Fold(w[0]);
                if (Char::IsLetterOrDigit(c) && sb->Length < 4) sb->Append(Char::ToUpperInvariant(c));
            }
            return sb->ToString();
        }

        static wchar_t Fold(wchar_t c)
        {
            switch (c)
            {
            case L'\u00e7': return L'c';
            case L'\u00c7': return L'C';
            case L'\u011f': return L'g';
            case L'\u011e': return L'G';
            case L'\u0131': return L'i';
            case L'\u0130': return L'I';
            case L'\u00f6': return L'o';
            case L'\u00d6': return L'O';
            case L'\u015f': return L's';
            case L'\u015e': return L'S';
            case L'\u00fc': return L'u';
            case L'\u00dc': return L'U';
            default: return c;
            }
        }

        // Masa / oda kodu: KOD-KAT-HARF+SIRA  ("ZBK-2-S014"); kat yoksa KOD-HARF+SIRA ("ZBK-S014")
        static String^ SpaceId(String^ buildingCode, CampusSpace^ s, int n)
        {
            cli::array<String^>^ letters = gcnew cli::array<String^> { L"D", L"S", L"B", L"G", L"SAHA", L"P", L"Y", L"K" };
            StringBuilder^ f = gcnew StringBuilder();
            String^ floor = s->Floor;
            if (floor == nullptr) floor = L"";
            for each (wchar_t c in floor)
            {
                wchar_t x = Fold(c);
                if (Char::IsLetterOrDigit(x) && f->Length < 3) f->Append(Char::ToUpperInvariant(x));
            }
            if (f->Length == 0)   // kat yazilmamis: "ZBK-S001"
                return String::Format(L"{0}-{1}{2:000}", buildingCode, letters[(int)s->Kind], n);
            return String::Format(L"{0}-{1}-{2}{3:000}", buildingCode, f->ToString(), letters[(int)s->Kind], n);
        }

        // Yola bagli olmayan binalar (ilk giristen / ilk binadan ulasilamayanlar)
        List<String^>^ UnreachableBuildings()
        {
            List<String^>^ result = gcnew List<String^>();
            CampusPoint^ start = nullptr;
            for each (CampusPoint^ p in Points) if (p->Kind == PointKind::Gate) { start = p; break; }
            if (start == nullptr)
                for each (CampusPoint^ p in Points) if (p->Kind == PointKind::Building) { start = p; break; }
            if (start == nullptr) return result;

            Dictionary<String^, bool>^ seen = gcnew Dictionary<String^, bool>();
            System::Collections::Generic::Queue<String^>^ q = gcnew System::Collections::Generic::Queue<String^>();
            seen[start->Id] = true;
            q->Enqueue(start->Id);
            while (q->Count > 0)
            {
                String^ cur = q->Dequeue();
                for each (CampusRoad^ r in Roads)
                {
                    String^ next = nullptr;
                    if (String::Equals(r->A, cur)) next = r->B;
                    else if (String::Equals(r->B, cur)) next = r->A;
                    if (next != nullptr && !seen->ContainsKey(next))
                    {
                        seen[next] = true;
                        q->Enqueue(next);
                    }
                }
            }
            for each (CampusPoint^ p in Points)
                if ((p->Kind == PointKind::Building || p->Kind == PointKind::Locker) && !seen->ContainsKey(p->Id))
                    result->Add(p->Name);
            return result;
        }

        Image^ LoadMapImage()
        {
            if (String::IsNullOrEmpty(MapImage)) return nullptr;
            String^ p = Path::Combine(Folder(), MapImage);
            if (!File::Exists(p)) return nullptr;
            try
            {
                MemoryStream^ ms = gcnew MemoryStream(File::ReadAllBytes(p));
                Image^ img = Image::FromStream(ms);
                return gcnew Bitmap(img);   // dosya kilitlenmesin diye kopya
            }
            catch (Exception^)
            {
                return nullptr;
            }
        }

        // Harita boyutu degisince (plan resmi yuklenince) noktalari orantili tasi
        void Rescale(float newWidth, float newHeight)
        {
            if (Width <= 0 || Height <= 0 || newWidth <= 0 || newHeight <= 0) return;
            float fx = newWidth / Width;
            float fy = newHeight / Height;
            for each (CampusPoint^ p in Points)
            {
                p->X *= fx;
                p->Y *= fy;
                if (!p->Box.IsEmpty) p->Box = RectangleF(p->Box.X * fx, p->Box.Y * fy, p->Box.Width * fx, p->Box.Height * fy);
            }
            MetersPerUnit = MetersPerUnit / ((fx + fy) / 2.0f);
            Width = newWidth;
            Height = newHeight;
        }

        // ------------------------------------------------------------ kaydet / yukle
        static String^ Clean(String^ s)
        {
            if (s == nullptr) return L"";
            return s->Replace(L";", L",")->Replace(L"\r", L" ")->Replace(L"\n", L" ")->Trim();
        }

        static String^ F(float v) { return v.ToString(L"0.##", CultureInfo::InvariantCulture); }

        static String^ B01(bool v)
        {
            if (v) return L"1";
            return L"0";
        }

        static float ParseF(String^ s, float def)
        {
            float v = 0;
            if (s != nullptr && Single::TryParse(s->Trim()->Replace(L",", L"."), NumberStyles::Float, CultureInfo::InvariantCulture, v)) return v;
            return def;
        }

        static int ParseI(String^ s, int def)
        {
            int v = 0;
            if (s != nullptr && Int32::TryParse(s->Trim(), v)) return v;
            return def;
        }

        static bool ParseB(String^ s)
        {
            if (s == nullptr) return false;
            String^ t = s->Trim()->ToLowerInvariant();
            return String::Equals(t, L"1") || String::Equals(t, L"evet") || String::Equals(t, L"true") || String::Equals(t, L"x");
        }

        void Save()
        {
            String^ dir = Folder();
            Directory::CreateDirectory(dir);

            List<String^>^ info = gcnew List<String^>();
            info->Add(L"ad=" + Clean(Institution));
            info->Add(L"kampus=" + Clean(Campus));
            info->Add(L"harita=" + Clean(MapImage));
            info->Add(L"olcek=" + MetersPerUnit.ToString(L"0.#####", CultureInfo::InvariantCulture));
            info->Add(L"genislik=" + F(Width));
            info->Add(L"yukseklik=" + F(Height));
            File::WriteAllLines(Path::Combine(dir, L"kurum.txt"), info->ToArray(), Encoding::UTF8);

            List<String^>^ pts = gcnew List<String^>();
            pts->Add(L"id;tur;kategori;ad;x;y;kutuX;kutuY;kutuG;kutuH");
            for each (CampusPoint^ p in Points)
            {
                pts->Add(String::Join(L";", gcnew cli::array<String^> {
                    Clean(p->Id), Convert::ToString((int)p->Kind), Convert::ToString((int)p->Category), Clean(p->Name),
                    F(p->X), F(p->Y), F(p->Box.X), F(p->Box.Y), F(p->Box.Width), F(p->Box.Height) }));
            }
            File::WriteAllLines(Path::Combine(dir, L"noktalar.csv"), pts->ToArray(), Encoding::UTF8);

            List<String^>^ roads = gcnew List<String^>();
            roads->Add(L"a;b;merdiven");
            for each (CampusRoad^ r in Roads)
            {
                roads->Add(Clean(r->A) + L";" + Clean(r->B) + L";" + B01(r->Stairs));
            }
            File::WriteAllLines(Path::Combine(dir, L"yollar.csv"), roads->ToArray(), Encoding::UTF8);

            List<String^>^ sp = gcnew List<String^>();
            sp->Add(L"bina;kat;tur;adet;kisi;sessiz;priz;pencere;etiket");
            for each (CampusSpace^ s in Spaces)
            {
                sp->Add(String::Join(L";", gcnew cli::array<String^> {
                    Clean(s->Building), Clean(s->Floor), Convert::ToString((int)s->Kind), Convert::ToString(s->Count),
                    Convert::ToString(s->Seats), B01(s->Quiet), B01(s->Outlet), B01(s->Window), Clean(s->Tag) }));
            }
            File::WriteAllLines(Path::Combine(dir, L"alanlar.csv"), sp->ToArray(), Encoding::UTF8);
        }

        static cli::array<String^>^ Cells(String^ line)
        {
            return line->Split(gcnew cli::array<wchar_t> { L';' });
        }

        static CampusConfig^ Load()
        {
            CampusConfig^ c = gcnew CampusConfig();
            String^ dir = Folder();
            try
            {
                String^ infoPath = Path::Combine(dir, L"kurum.txt");
                if (File::Exists(infoPath))
                {
                    for each (String^ line in File::ReadAllLines(infoPath, Encoding::UTF8))
                    {
                        int eq = line->IndexOf(L'=');
                        if (eq <= 0) continue;
                        String^ k = line->Substring(0, eq)->Trim();
                        String^ v = line->Substring(eq + 1)->Trim();
                        if (String::Equals(k, L"ad")) c->Institution = v;
                        else if (String::Equals(k, L"kampus")) c->Campus = v;
                        else if (String::Equals(k, L"harita")) c->MapImage = v;
                        else if (String::Equals(k, L"olcek")) c->MetersPerUnit = ParseF(v, 0.5f);
                        else if (String::Equals(k, L"genislik")) c->Width = ParseF(v, 1000.0f);
                        else if (String::Equals(k, L"yukseklik")) c->Height = ParseF(v, 700.0f);
                    }
                }

                String^ ptsPath = Path::Combine(dir, L"noktalar.csv");
                if (File::Exists(ptsPath))
                {
                    cli::array<String^>^ lines = File::ReadAllLines(ptsPath, Encoding::UTF8);
                    for (int i = 1; i < lines->Length; i++)
                    {
                        cli::array<String^>^ x = Cells(lines[i]);
                        if (x->Length < 6 || x[0]->Trim()->Length == 0) continue;
                        CampusPoint^ p = gcnew CampusPoint();
                        p->Id = x[0]->Trim();
                        p->Kind = (PointKind)ParseI(x[1], 2);
                        p->Category = (BuildingKind)ParseI(x[2], 6);
                        p->Name = x[3]->Trim();
                        p->X = ParseF(x[4], 0);
                        p->Y = ParseF(x[5], 0);
                        if (x->Length >= 10)
                        {
                            float w = ParseF(x[8], 0);
                            float h = ParseF(x[9], 0);
                            if (w > 0 && h > 0) p->Box = RectangleF(ParseF(x[6], 0), ParseF(x[7], 0), w, h);
                        }
                        c->Points->Add(p);
                    }
                }

                String^ roadPath = Path::Combine(dir, L"yollar.csv");
                if (File::Exists(roadPath))
                {
                    cli::array<String^>^ lines = File::ReadAllLines(roadPath, Encoding::UTF8);
                    for (int i = 1; i < lines->Length; i++)
                    {
                        cli::array<String^>^ x = Cells(lines[i]);
                        if (x->Length < 2) continue;
                        bool stairs = false;
                        if (x->Length >= 3) stairs = ParseB(x[2]);
                        if (c->Find(x[0]->Trim()) != nullptr && c->Find(x[1]->Trim()) != nullptr)
                            c->AddRoad(x[0]->Trim(), x[1]->Trim(), stairs);
                    }
                }

                String^ spPath = Path::Combine(dir, L"alanlar.csv");
                if (File::Exists(spPath))
                {
                    cli::array<String^>^ lines = File::ReadAllLines(spPath, Encoding::UTF8);
                    for (int i = 1; i < lines->Length; i++)
                    {
                        cli::array<String^>^ x = Cells(lines[i]);
                        if (x->Length < 4) continue;
                        CampusSpace^ s = gcnew CampusSpace();
                        s->Building = x[0]->Trim();
                        s->Floor = x[1]->Trim();
                        s->Kind = (SpaceKind)Math::Max(0, Math::Min((int)SpaceKind::Hall, ParseI(x[2], 1)));
                        s->Count = Math::Max(0, ParseI(x[3], 0));
                        if (x->Length > 4) s->Seats = Math::Max(1, ParseI(x[4], 1));
                        if (x->Length > 5) s->Quiet = ParseB(x[5]);
                        if (x->Length > 6) s->Outlet = ParseB(x[6]);
                        if (x->Length > 7) s->Window = ParseB(x[7]);
                        if (x->Length > 8) s->Tag = x[8]->Trim();
                        if (c->Find(s->Building) != nullptr) c->Spaces->Add(s);
                    }
                }
            }
            catch (Exception^)
            {
                // Bozuk dosya: okunabilen kadari kullanilir
            }
            return c;
        }

        // ------------------------------------------------------------ hazir kurulumlar
        static CampusPoint^ MakePoint(String^ id, PointKind kind, BuildingKind cat, String^ name, float x, float y)
        {
            CampusPoint^ p = gcnew CampusPoint();
            p->Id = id;
            p->Kind = kind;
            p->Category = cat;
            p->Name = name;
            p->X = x;
            p->Y = y;
            return p;
        }

        static CampusSpace^ MakeSpace(String^ building, String^ floor, SpaceKind kind, int count, int seats, bool quiet, bool outlet, bool window)
        {
            CampusSpace^ s = gcnew CampusSpace();
            s->Building = building;
            s->Floor = floor;
            s->Kind = kind;
            s->Count = count;
            s->Seats = seats;
            s->Quiet = quiet;
            s->Outlet = outlet;
            s->Window = window;
            return s;
        }

        static CampusSpace^ MakeSpace(String^ building, String^ floor, SpaceKind kind, int count, int seats, bool quiet, bool outlet, bool window, String^ tag)
        {
            CampusSpace^ s = MakeSpace(building, floor, kind, count, seats, quiet, outlet, window);
            s->Tag = tag;
            return s;
        }

        // Sunum icin ornek kampus (uygulamanin ilk halindeki harita)
        static CampusConfig^ Demo()
        {
            CampusConfig^ c = gcnew CampusConfig();
            c->Institution = L"\u00d6rnek \u00dcniversite";
            c->Campus = L"Ana Kamp\u00fcs";
            c->MetersPerUnit = 0.448f;
            c->Width = 810.0f;
            c->Height = 560.0f;
            typedef PointKind K;
            typedef BuildingKind C;
            CampusPoint^ p;
            p = MakePoint(L"MUHENDISLIK", K::Building, C::Faculty, L"M\u00fchendislik", 186, 179);
            p->Box = RectangleF(76, 66, 220, 103);
            c->Points->Add(p);
            p = MakePoint(L"KUTUPHANE", K::Building, C::Library, L"K\u00fct\u00fcphane", 560, 160);
            p->Box = RectangleF(470, 56, 180, 94);
            c->Points->Add(p);
            p = MakePoint(L"YEMEKHANE", K::Building, C::Cafeteria, L"Yemekhane", 281, 338);
            p->Box = RectangleF(196, 338, 170, 85);
            c->Points->Add(p);
            p = MakePoint(L"SPOR", K::Building, C::Sports, L"Spor Sahas\u0131", 560, 357);
            p->Box = RectangleF(480, 357, 160, 75);
            c->Points->Add(p);
            p = MakePoint(L"OTOPARK", K::Building, C::Parking, L"Otopark", 721, 310);
            p->Box = RectangleF(676, 310, 90, 66);
            c->Points->Add(p);
            p = MakePoint(L"DOLAP", K::Building, C::LockerHall, L"Dolap", 67, 376);
            p->Box = RectangleF(18, 376, 98, 56);
            c->Points->Add(p);
            c->Points->Add(MakePoint(L"DOLAP-KUT", K::Locker, C::Other, L"K\u00fct\u00fcphane \u00f6n\u00fc dolab\u0131", 622, 192));
            c->Points->Add(MakePoint(L"DOLAP-YEM", K::Locker, C::Other, L"Yemekhane yan\u0131 dolab\u0131", 340, 316));
            c->Points->Add(MakePoint(L"ANA-GIRIS", K::Gate, C::Other, L"Ana Giri\u015f", 406, 540));
            c->Points->Add(MakePoint(L"KUZEY-KAPI", K::Gate, C::Other, L"Kuzey Kap\u0131s\u0131", 666, 24));
            c->Points->Add(MakePoint(L"BATI-KAPI", K::Gate, C::Other, L"Bat\u0131 Kap\u0131s\u0131", 136, 540));
            cli::array<float>^ kx = gcnew cli::array<float> { 67.0f, 136.0f, 186.0f, 281.0f, 406.0f, 560.0f, 666.0f, 721.0f };
            for (int i = 0; i < kx->Length; i++)
                c->Points->Add(MakePoint(L"K" + Convert::ToString(i + 1), K::Junction, C::Other, L"", kx[i], 282));
            for (int i = 1; i < kx->Length; i++)
                c->AddRoad(L"K" + Convert::ToString(i), L"K" + Convert::ToString(i + 1), false);
            c->AddRoad(L"MUHENDISLIK", L"K3", false);
            c->AddRoad(L"KUTUPHANE", L"K6", false);
            c->AddRoad(L"YEMEKHANE", L"K4", false);
            c->AddRoad(L"SPOR", L"K6", false);
            c->AddRoad(L"OTOPARK", L"K8", false);
            c->AddRoad(L"DOLAP", L"K1", false);
            c->AddRoad(L"ANA-GIRIS", L"K5", false);
            c->AddRoad(L"KUZEY-KAPI", L"K7", false);
            c->AddRoad(L"BATI-KAPI", L"K2", false);
            c->AddRoad(L"KUTUPHANE", L"DOLAP-KUT", false);
            c->AddRoad(L"YEMEKHANE", L"DOLAP-YEM", false);
            c->AddRoad(L"MUHENDISLIK", L"KUTUPHANE", true);   // merdivenli kestirme

            typedef SpaceKind S;
            c->Spaces->Add(MakeSpace(L"MUHENDISLIK", L"1", S::Classroom, 3, 40, false, true, true));
            c->Spaces->Add(MakeSpace(L"KUTUPHANE", L"1", S::QuietDesk, 2, 1, true, true, true));
            c->Spaces->Add(MakeSpace(L"KUTUPHANE", L"1", S::ComputerDesk, 1, 1, true, true, false));
            c->Spaces->Add(MakeSpace(L"KUTUPHANE", L"2", S::GroupRoom, 2, 6, false, true, true));
            c->Spaces->Add(MakeSpace(L"YEMEKHANE", L"Zemin", S::Dining, 1, 200, false, false, true));
            c->Spaces->Add(MakeSpace(L"SPOR", L"Zemin", S::SportsField, 2, 14, false, false, false));
            c->Spaces->Add(MakeSpace(L"OTOPARK", L"Zemin", S::ParkingSpot, 2, 1, false, false, false));
            return c;
        }

        // Istanbul Medeniyet Universitesi - Goztepe Kampusu, gercek yerlesim (OpenStreetMap geometrisi).
        // Kuzey Yerleskesi D-100'un kuzeyinde: yeni binalar Goztepe kavsagi tarafinda (Kutuphane, B, C, K Blok,
        // Yemekhane + Monti Kafe, yer alti otopark), eski binalar Unalan tarafinda (D Blok Tip, E Blok Ilahiyat,
        // H Blok Muhendislik); ikisini agacli uzun yol baglar. Guney Yerleskesi D-100'un guneyinde, Unalan metrosu
        // tarafinda; Kuzey'e ust gecitle baglanir. 1 harita birimi = 1 m.
        // Blok-fakulte eslesmesi IMU'nun "Yerleskeler ve Ulasim" sayfasindan. Kutuphane masa sayilari, yemekhane /
        // kafe / otopark kapasiteleri ve D, E, H bloklarinin eski binalar arasindaki yerleri TAHMINDIR.
        static CampusConfig^ ImuTemplate()
        {
            CampusConfig^ c = gcnew CampusConfig();
            c->Institution = L"\u0130stanbul Medeniyet \u00dcniversitesi";
            c->Campus = L"G\u00f6ztepe (Kuzey + G\u00fcney)";
            c->MapImage = L"imu_goztepe.png";     // data/kurum altinda yoksa kutularla cizilir
            c->MetersPerUnit = 1.0f;
            c->Width = 1220.0f;
            c->Height = 600.0f;
            typedef PointKind K;
            typedef BuildingKind C;
            typedef SpaceKind S;
            CampusPoint^ p;
            p = MakePoint(L"B1", K::Building, C::Library, L"K\u00fct\u00fcphane \u00b7 Ziraat Bankas\u0131 K\u00fct\u00fcphanesi, Rekt\u00f6rl\u00fck", 1005.0f, 362.0f);
            p->Box = RectangleF(949.0f, 340.0f, 137.0f, 85.0f);
            c->Points->Add(p);
            p = MakePoint(L"B2", K::Building, C::Faculty, L"B Blok \u00b7 \u00d6\u011frenci \u0130\u015fleri, Kariyer, K\u0131rm\u0131z\u0131 Salon", 990.0f, 300.0f);
            p->Box = RectangleF(934.0f, 259.0f, 133.0f, 78.0f);
            c->Points->Add(p);
            p = MakePoint(L"B3", K::Building, C::Faculty, L"C Blok \u00b7 E\u011fitim, Hukuk, Siyasal Bilgiler", 1072.0f, 328.0f);
            p->Box = RectangleF(1054.0f, 264.0f, 60.0f, 64.0f);
            c->Points->Add(p);
            p = MakePoint(L"B4", K::Building, C::Faculty, L"K Blok \u00b7 Sanat Tasar\u0131m Mimarl\u0131k, B\u0130LTAM, SKS", 683.0f, 188.0f);
            p->Box = RectangleF(647.0f, 164.0f, 41.0f, 24.0f);
            c->Points->Add(p);
            p = MakePoint(L"B5", K::Building, C::Cafeteria, L"Yemekhane", 888.0f, 352.0f);
            p->Box = RectangleF(816.0f, 321.0f, 76.0f, 69.0f);
            c->Points->Add(p);
            c->Points->Add(MakePoint(L"B6", K::Building, C::Cafeteria, L"Monti Kafe \u00b7 Yemekhanenin k\u00f6\u015fesinde", 875.0f, 392.0f));
            p = MakePoint(L"B7", K::Building, C::Parking, L"Otopark \u00b7 B Blok alt\u0131, yer alt\u0131", 1006.0f, 236.0f);
            p->Box = RectangleF(951.0f, 226.0f, 139.0f, 54.0f);
            c->Points->Add(p);
            p = MakePoint(L"B8", K::Building, C::Faculty, L"D Blok \u00b7 T\u0131p Fak\u00fcltesi", 532.0f, 213.0f);
            p->Box = RectangleF(520.0f, 175.0f, 71.0f, 58.0f);
            c->Points->Add(p);
            p = MakePoint(L"B9", K::Building, C::Faculty, L"H Blok \u00b7 M\u00fchendislik ve Do\u011fa Bilimleri", 608.0f, 188.0f);
            p->Box = RectangleF(607.0f, 186.0f, 58.0f, 37.0f);
            c->Points->Add(p);
            p = MakePoint(L"B10", K::Building, C::Faculty, L"E Blok \u00b7 \u0130lahiyat Fak\u00fcltesi", 584.0f, 269.0f);
            p->Box = RectangleF(584.0f, 228.0f, 45.0f, 35.0f);
            c->Points->Add(p);
            p = MakePoint(L"B11", K::Building, C::Sports, L"Kuzey Saha \u00b7 Basketbol, masa tenisi", 629.0f, 237.0f);
            p->Box = RectangleF(595.0f, 207.0f, 34.0f, 29.0f);
            c->Points->Add(p);
            p = MakePoint(L"B18", K::Building, C::Faculty, L"F Blok \u00b7 Kuzey eski binalar", 755.0f, 322.0f);
            p->Box = RectangleF(718.0f, 303.0f, 71.0f, 56.0f);
            c->Points->Add(p);
            p = MakePoint(L"B12", K::Building, C::Faculty, L"G\u00fcney A Blok \u00b7 Edebiyat Fak\u00fcltesi, D\u0130LMER", 572.0f, 398.0f);
            p->Box = RectangleF(546.0f, 370.0f, 73.0f, 51.0f);
            c->Points->Add(p);
            p = MakePoint(L"B13", K::Building, C::Other, L"G\u00fcney B Blok \u00b7 \u00c2\u015f\u0131k Pa\u015fa Konferans Salonu", 498.0f, 362.0f);
            p->Box = RectangleF(462.0f, 330.0f, 73.0f, 58.0f);
            c->Points->Add(p);
            p = MakePoint(L"B14", K::Building, C::Sports, L"Hal\u0131 Saha", 372.0f, 347.0f);
            p->Box = RectangleF(345.0f, 285.0f, 47.0f, 56.0f);
            c->Points->Add(p);
            p = MakePoint(L"B15", K::Building, C::Sports, L"Basketbol \u00b7 Voleybol, masa tenisi", 306.0f, 262.0f);
            p->Box = RectangleF(298.0f, 257.0f, 29.0f, 35.0f);
            c->Points->Add(p);
            p = MakePoint(L"B16", K::Building, C::Sports, L"Tenis Kortlar\u0131", 317.0f, 314.0f);
            p->Box = RectangleF(305.0f, 289.0f, 47.0f, 47.0f);
            c->Points->Add(p);
            p = MakePoint(L"B17", K::Building, C::Parking, L"Otopark \u00b7 G\u00fcney Yerle\u015fkesi, a\u00e7\u0131k", 442.0f, 300.0f);
            p->Box = RectangleF(378.0f, 295.0f, 91.0f, 96.0f);
            c->Points->Add(p);
            c->Points->Add(MakePoint(L"G1", K::Gate, C::Other, L"D-100 Giri\u015fi", 950.0f, 462.0f));
            c->Points->Add(MakePoint(L"G2", K::Gate, C::Other, L"G\u00f6ztepe Metro", 1105.0f, 455.0f));
            c->Points->Add(MakePoint(L"G3", K::Gate, C::Other, L"Otopark Giri\u015fi", 1020.0f, 170.0f));
            c->Points->Add(MakePoint(L"G4", K::Gate, C::Other, L"\u00dcnalan Giri\u015fi", 595.0f, 126.0f));
            c->Points->Add(MakePoint(L"G5", K::Gate, C::Other, L"\u00dcnalan Metro", 100.0f, 178.0f));
            c->Points->Add(MakePoint(L"L1", K::Locker, C::Other, L"K\u00fct\u00fcphane \u00f6n\u00fc dolab\u0131", 1078.0f, 352.0f));
            c->Points->Add(MakePoint(L"L2", K::Locker, C::Other, L"G\u00fcney dolab\u0131", 520.0f, 418.0f));
            c->Points->Add(MakePoint(L"J1", K::Junction, C::Other, L"", 1005.0f, 339.0f));
            c->Points->Add(MakePoint(L"J2", K::Junction, C::Other, L"", 980.0f, 327.0f));
            c->Points->Add(MakePoint(L"J3", K::Junction, C::Other, L"", 931.0f, 303.0f));
            c->Points->Add(MakePoint(L"J4", K::Junction, C::Other, L"", 902.0f, 348.0f));
            c->Points->Add(MakePoint(L"J5", K::Junction, C::Other, L"", 915.0f, 378.0f));
            c->Points->Add(MakePoint(L"J6", K::Junction, C::Other, L"", 935.0f, 425.0f));
            c->Points->Add(MakePoint(L"J7", K::Junction, C::Other, L"", 1060.0f, 367.0f));
            c->Points->Add(MakePoint(L"J8", K::Junction, C::Other, L"", 1097.0f, 385.0f));
            c->Points->Add(MakePoint(L"J9", K::Junction, C::Other, L"", 805.0f, 300.0f));
            c->Points->Add(MakePoint(L"J10", K::Junction, C::Other, L"", 711.0f, 253.0f));
            c->Points->Add(MakePoint(L"J11", K::Junction, C::Other, L"", 675.0f, 226.0f));
            c->Points->Add(MakePoint(L"J12", K::Junction, C::Other, L"", 652.0f, 228.0f));
            c->Points->Add(MakePoint(L"J13", K::Junction, C::Other, L"", 594.0f, 201.0f));
            c->Points->Add(MakePoint(L"J14", K::Junction, C::Other, L"", 577.0f, 245.0f));
            c->Points->Add(MakePoint(L"J15", K::Junction, C::Other, L"", 623.0f, 266.0f));
            c->Points->Add(MakePoint(L"J16", K::Junction, C::Other, L"", 684.0f, 325.0f));
            c->Points->Add(MakePoint(L"J17", K::Junction, C::Other, L"", 651.0f, 389.0f));
            c->Points->Add(MakePoint(L"J18", K::Junction, C::Other, L"", 588.0f, 428.0f));
            c->Points->Add(MakePoint(L"J19", K::Junction, C::Other, L"", 529.0f, 404.0f));
            c->Points->Add(MakePoint(L"J20", K::Junction, C::Other, L"", 426.0f, 382.0f));
            c->Points->Add(MakePoint(L"J21", K::Junction, C::Other, L"", 381.0f, 362.0f));
            c->Points->Add(MakePoint(L"J22", K::Junction, C::Other, L"", 320.0f, 355.0f));
            c->Points->Add(MakePoint(L"J23", K::Junction, C::Other, L"", 170.0f, 283.0f));
            c->Points->Add(MakePoint(L"J24", K::Junction, C::Other, L"", 173.0f, 192.0f));
            c->Points->Add(MakePoint(L"J25", K::Junction, C::Other, L"", 348.0f, 247.0f));
            c->Points->Add(MakePoint(L"J26", K::Junction, C::Other, L"", 438.0f, 291.0f));
            c->AddRoad(L"J1", L"J2", false);
            c->AddRoad(L"J2", L"J3", false);
            c->AddRoad(L"J3", L"J4", false);
            c->AddRoad(L"J4", L"J5", false);
            c->AddRoad(L"J5", L"J6", false);
            c->AddRoad(L"J6", L"G1", false);
            c->AddRoad(L"J1", L"J7", false);
            c->AddRoad(L"J7", L"J8", false);
            c->AddRoad(L"J8", L"G2", false);
            c->AddRoad(L"B1", L"J1", false);
            c->AddRoad(L"B2", L"J2", false);
            c->AddRoad(L"B2", L"B7", false);
            c->AddRoad(L"B7", L"G3", false);
            c->AddRoad(L"B3", L"J7", false);
            c->AddRoad(L"B5", L"J4", false);
            c->AddRoad(L"B6", L"J5", false);
            c->AddRoad(L"L1", L"J1", false);
            c->AddRoad(L"J4", L"J9", false);
            c->AddRoad(L"J9", L"J10", false);
            c->AddRoad(L"J10", L"J11", false);
            c->AddRoad(L"J11", L"J12", false);
            c->AddRoad(L"J12", L"J13", false);
            c->AddRoad(L"J13", L"J14", false);
            c->AddRoad(L"J14", L"J15", false);
            c->AddRoad(L"J15", L"J11", false);
            c->AddRoad(L"J13", L"G4", false);
            c->AddRoad(L"B8", L"J14", false);
            c->AddRoad(L"B9", L"J12", false);
            c->AddRoad(L"B10", L"J15", false);
            c->AddRoad(L"B11", L"J15", false);
            c->AddRoad(L"B4", L"J11", false);
            c->AddRoad(L"B18", L"J9", false);
            c->AddRoad(L"J10", L"J16", false);
            c->AddRoad(L"J16", L"J17", false);
            c->AddRoad(L"J17", L"J18", false);
            c->AddRoad(L"J17", L"B12", false);
            c->AddRoad(L"J18", L"J19", false);
            c->AddRoad(L"J19", L"J20", false);
            c->AddRoad(L"J20", L"J21", false);
            c->AddRoad(L"J21", L"J22", false);
            c->AddRoad(L"J22", L"J23", false);
            c->AddRoad(L"J23", L"J24", false);
            c->AddRoad(L"J24", L"G5", false);
            c->AddRoad(L"J24", L"J25", false);
            c->AddRoad(L"J25", L"J26", false);
            c->AddRoad(L"J26", L"J20", false);
            c->AddRoad(L"B12", L"J19", false);
            c->AddRoad(L"B13", L"J19", false);
            c->AddRoad(L"B13", L"J20", false);
            c->AddRoad(L"B14", L"J21", false);
            c->AddRoad(L"B15", L"J25", false);
            c->AddRoad(L"B16", L"J22", false);
            c->AddRoad(L"B17", L"J26", false);
            c->AddRoad(L"L2", L"J19", false);
            c->Spaces->Add(MakeSpace(L"B1", L"", S::QuietDesk, 300, 1, true, true, false, L"1. Kullan\u0131c\u0131 Salonu"));
            c->Spaces->Add(MakeSpace(L"B1", L"", S::QuietDesk, 300, 1, true, true, false, L"2. Kullan\u0131c\u0131 Salonu"));
            c->Spaces->Add(MakeSpace(L"B1", L"", S::QuietDesk, 300, 1, true, true, false, L"3. Kullan\u0131c\u0131 Salonu"));
            c->Spaces->Add(MakeSpace(L"B1", L"", S::QuietDesk, 300, 1, true, true, true, L"4. Kullan\u0131c\u0131 Salonu"));
            c->Spaces->Add(MakeSpace(L"B1", L"", S::QuietDesk, 300, 1, true, true, true, L"5. Kullan\u0131c\u0131 Salonu"));
            c->Spaces->Add(MakeSpace(L"B1", L"", S::ComputerDesk, 75, 1, true, true, false, L"Multimedya alan\u0131"));
            c->Spaces->Add(MakeSpace(L"B1", L"", S::GroupRoom, 11, 6, false, true, false, L""));
            c->Spaces->Add(MakeSpace(L"B1", L"", S::Hall, 1, 106, false, true, false, L"Hasan Polatkan"));
            c->Spaces->Add(MakeSpace(L"B1", L"", S::Hall, 1, 125, false, true, false, L"Ziraat Bankas\u0131"));
            c->Spaces->Add(MakeSpace(L"B1", L"", S::Hall, 1, 128, false, true, false, L"Bankkart"));
            c->Spaces->Add(MakeSpace(L"B2", L"", S::Classroom, 0, 40, false, true, true, L""));
            c->Spaces->Add(MakeSpace(L"B2", L"", S::Hall, 1, 117, false, true, false, L"K\u0131rm\u0131z\u0131 Salon"));
            c->Spaces->Add(MakeSpace(L"B2", L"", S::Hall, 1, 117, false, true, false, L"Mavi Salon"));
            c->Spaces->Add(MakeSpace(L"B3", L"", S::Classroom, 0, 40, false, true, true, L""));
            c->Spaces->Add(MakeSpace(L"B4", L"", S::Classroom, 0, 40, false, true, true, L""));
            c->Spaces->Add(MakeSpace(L"B5", L"", S::Dining, 1, 400, false, false, true, L""));
            c->Spaces->Add(MakeSpace(L"B6", L"", S::Dining, 1, 60, false, true, true, L""));
            c->Spaces->Add(MakeSpace(L"B7", L"", S::ParkingSpot, 250, 1, false, false, false, L""));
            c->Spaces->Add(MakeSpace(L"B8", L"", S::Classroom, 0, 40, false, true, true, L""));
            c->Spaces->Add(MakeSpace(L"B8", L"", S::Hall, 1, 110, false, true, false, L"Hekim Berke Amfisi"));
            c->Spaces->Add(MakeSpace(L"B9", L"", S::Classroom, 0, 40, false, true, true, L""));
            c->Spaces->Add(MakeSpace(L"B10", L"", S::Classroom, 0, 40, false, true, true, L""));
            c->Spaces->Add(MakeSpace(L"B18", L"", S::Classroom, 0, 40, false, true, true, L""));
            c->Spaces->Add(MakeSpace(L"B11", L"", S::SportsField, 1, 10, false, false, false, L"Basketbol / voleybol"));
            c->Spaces->Add(MakeSpace(L"B11", L"", S::SportsField, 2, 4, false, false, false, L"Masa tenisi"));
            c->Spaces->Add(MakeSpace(L"B12", L"", S::Classroom, 0, 40, false, true, true, L""));
            c->Spaces->Add(MakeSpace(L"B13", L"", S::Hall, 1, 260, false, true, false, L"\u00c2\u015f\u0131k Pa\u015fa"));
            c->Spaces->Add(MakeSpace(L"B13", L"", S::Hall, 1, 96, false, true, false, L"\u00d6mer Halisdemir Amfisi"));
            c->Spaces->Add(MakeSpace(L"B14", L"", S::SportsField, 1, 14, false, false, false, L"Hal\u0131 saha"));
            c->Spaces->Add(MakeSpace(L"B15", L"", S::SportsField, 2, 10, false, false, false, L"Basketbol / voleybol"));
            c->Spaces->Add(MakeSpace(L"B15", L"", S::SportsField, 2, 4, false, false, false, L"Masa tenisi"));
            c->Spaces->Add(MakeSpace(L"B16", L"", S::SportsField, 2, 4, false, false, false, L"Tenis kortu"));
            c->Spaces->Add(MakeSpace(L"B17", L"", S::ParkingSpot, 150, 1, false, false, false, L""));
            return c;
        }
    };
}
