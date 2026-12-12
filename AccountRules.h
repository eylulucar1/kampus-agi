#pragma once
// =====================================================================
//  AccountRules.h  -  Kampus Agi hesap kurallari
//  - Ad soyad dogrulama (anonim / sahte isim engeli)
//  - Universite e-postasi -> ogrenci kaydindan (Ogrenci Isleri) ad soyad
//  - Kullanici adi olarak okul numarasi (IMU OBS gibi): 25...  ->  25...@alanadi
//  - Sifre: harf+rakam ya da (IMU OBS gibi) 11 haneli T.C. kimlik no bicimi
//  - Misafir hesabi: tam ad + e-posta dogrulama kodu + sinirli erisim
//  - Sifre ozeti (PBKDF2, tuzlu) ve data/accounts.csv kaydi
//  - data/settings.txt icindeki kurum ayarlari (Rektorluk paneli)
// =====================================================================

#include "UiDialogs.h"

namespace CampusReservationNetwork {

    using namespace System;
    using namespace System::Collections::Generic;

    public ref class AccountInfo
    {
    public:
        String^ Email;
        String^ FullName;
        String^ Department;
        String^ Role;        // "ogrenci" ya da "misafir"
        String^ StudentNo;
        String^ Salt;
        String^ Hash;
    };

    public ref class AccountRules abstract sealed
    {
    public:
        // ------------------------------------------------------------
        //  Klasor ve ayarlar
        // ------------------------------------------------------------
        static String^ DataDir()
        {
            String^ d = L"data";
            if (!System::IO::Directory::Exists(d)) System::IO::Directory::CreateDirectory(d);
            return d;
        }

        static String^ SettingsPath() { return System::IO::Path::Combine(DataDir(), L"settings.txt"); }

        static String^ GetSetting(String^ key, String^ fallback)
        {
            try
            {
                String^ p = SettingsPath();
                if (!System::IO::File::Exists(p)) return fallback;
                for each (String^ line in System::IO::File::ReadAllLines(p, System::Text::Encoding::UTF8))
                {
                    int eq = line->IndexOf(L'=');
                    if (eq > 0 && String::Equals(line->Substring(0, eq)->Trim(), key))
                        return line->Substring(eq + 1)->Trim();
                }
            }
            catch (Exception^) {}
            return fallback;
        }

        static int GetSettingInt(String^ key, int fallback)
        {
            int v = 0;
            if (Int32::TryParse(GetSetting(key, Convert::ToString(fallback)), v)) return v;
            return fallback;
        }

        static bool GetSettingBool(String^ key, bool fallback)
        {
            String^ s = GetSetting(key, Convert::ToString(fallback ? 1 : 0));
            return String::Equals(s, L"1") || String::Equals(s->ToLowerInvariant(), L"true");
        }

        static void SetSetting(String^ key, String^ value)
        {
            List<String^>^ lines = gcnew List<String^>();
            bool found = false;
            String^ p = SettingsPath();
            if (System::IO::File::Exists(p))
            {
                for each (String^ line in System::IO::File::ReadAllLines(p, System::Text::Encoding::UTF8))
                {
                    int eq = line->IndexOf(L'=');
                    if (eq > 0 && String::Equals(line->Substring(0, eq)->Trim(), key))
                    {
                        lines->Add(key + L"=" + value);
                        found = true;
                    }
                    else lines->Add(line);
                }
            }
            if (!found) lines->Add(key + L"=" + value);
            System::IO::File::WriteAllLines(p, lines->ToArray(), System::Text::Encoding::UTF8);
        }

        static String^ GetDomain() { return GetSetting(L"domain", L"ismu.edu.tr")->ToLowerInvariant(); }

        // ------------------------------------------------------------
        //  Metin yardimcilari
        // ------------------------------------------------------------
        // Turkce harfleri ASCII karsiligina cevirir (Trie ve karsilastirma icin)
        static String^ FoldTurkish(String^ s)
        {
            if (s == nullptr) return L"";
            System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder(s->Length);
            for (int i = 0; i < s->Length; i++)
            {
                wchar_t c = s[i];
                switch (c)
                {
                case L'\u00e7': sb->Append(L'c'); break;
                case L'\u00c7': sb->Append(L'C'); break;
                case L'\u011f': sb->Append(L'g'); break;
                case L'\u011e': sb->Append(L'G'); break;
                case L'\u0131': sb->Append(L'i'); break;
                case L'\u0130': sb->Append(L'I'); break;
                case L'\u00f6': sb->Append(L'o'); break;
                case L'\u00d6': sb->Append(L'O'); break;
                case L'\u015f': sb->Append(L's'); break;
                case L'\u015e': sb->Append(L'S'); break;
                case L'\u00fc': sb->Append(L'u'); break;
                case L'\u00dc': sb->Append(L'U'); break;
                default: sb->Append(c); break;
                }
            }
            return sb->ToString();
        }

        static System::Globalization::CultureInfo^ Turkish()
        {
            return gcnew System::Globalization::CultureInfo(L"tr-TR");
        }

        // "  eylul   UCAR " -> "Eylul Ucar"  ("ayse-nur" -> "Ayse-Nur")
        static String^ NormalizeName(String^ raw)
        {
            if (raw == nullptr) return L"";
            System::Globalization::CultureInfo^ tr = Turkish();
            cli::array<String^>^ parts = raw->Trim()->Split((cli::array<wchar_t>^)nullptr, StringSplitOptions::RemoveEmptyEntries);
            System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();
            for each (String^ p in parts)
            {
                String^ lower = p->ToLower(tr);
                System::Text::StringBuilder^ w = gcnew System::Text::StringBuilder();
                bool start = true;
                for (int i = 0; i < lower->Length; i++)
                {
                    wchar_t c = lower[i];
                    w->Append(start ? Char::ToUpper(c, tr) : c);
                    start = (c == L'-' || c == L'\'');
                }
                if (sb->Length > 0) sb->Append(L' ');
                sb->Append(w->ToString());
            }
            return sb->ToString();
        }

        // "Eylul Ucar" -> "Eylul U."  (baskalarina gorunen gizlilik dostu ad)
        static String^ MaskedName(String^ fullName)
        {
            String^ n = NormalizeName(fullName);
            int last = n->LastIndexOf(L' ');
            if (last <= 0 || last + 1 >= n->Length) return n;
            return n->Substring(0, last + 2) + L".";
        }

        static String^ Initials(String^ fullName)
        {
            String^ n = NormalizeName(fullName);
            if (n->Length == 0) return L"?";
            int last = n->LastIndexOf(L' ');
            if (last <= 0 || last + 1 >= n->Length) return n->Substring(0, 1);
            return n->Substring(0, 1) + n->Substring(last + 1, 1);
        }

        // ------------------------------------------------------------
        //  Ad soyad dogrulama
        //  Kurallar: en az 2 kelime, her kelime en az 2 harf, yalnizca harf
        //  (tire ve kesme isareti serbest), sesli harf icermeli, ayni harf
        //  3 kez ust uste olmaz, "anonim/misafir/test/asdf" gibi sahte adlar yasak.
        // ------------------------------------------------------------
        static bool ValidateFullName(String^ raw, String^% error)
        {
            error = nullptr;
            String^ n = NormalizeName(raw);
            if (n->Length == 0) { error = L"Ad soyad bo\u015f b\u0131rak\u0131lamaz. Anonim hesap a\u00e7\u0131lamaz."; return false; }
            if (n->Length < 5 || n->Length > 60) { error = L"Ad soyad 5 ile 60 karakter aras\u0131nda olmal\u0131."; return false; }

            cli::array<String^>^ words = n->Split(gcnew cli::array<wchar_t> { L' ' });
            if (words->Length < 2) { error = L"Ad\u0131n\u0131 ve soyad\u0131n\u0131 birlikte yaz (en az iki kelime)."; return false; }

            for each (String^ w in words)
            {
                int letters = 0;
                for (int i = 0; i < w->Length; i++)
                {
                    wchar_t c = w[i];
                    if (Char::IsLetter(c)) letters++;
                    else if (c != L'-' && c != L'\'')
                    {
                        error = L"Ad soyad yaln\u0131zca harf i\u00e7erebilir; rakam, emoji ve simge kullan\u0131lamaz.";
                        return false;
                    }
                }
                if (letters < 2) { error = L"Her kelime en az iki harf olmal\u0131; k\u0131saltma (A. Y\u0131lmaz gibi) kullanma."; return false; }
                if (!HasVowel(w)) { error = L"\"" + w + L"\" ger\u00e7ek bir isim gibi g\u00f6r\u00fcnm\u00fcyor."; return false; }
                if (HasTripleRepeat(w)) { error = L"\"" + w + L"\" ger\u00e7ek bir isim gibi g\u00f6r\u00fcnm\u00fcyor."; return false; }
                if (LooksRandom(w)) { error = L"\"" + w + L"\" ger\u00e7ek bir isim gibi g\u00f6r\u00fcnm\u00fcyor. Ad\u0131n\u0131 ve soyad\u0131n\u0131 kimli\u011findeki gibi yaz."; return false; }
            }
            if (words->Length > 5) { error = L"Ad soyad en fazla be\u015f kelime olabilir."; return false; }
            for (int i = 1; i < words->Length; i++)
                if (String::Equals(FoldTurkish(words[i])->ToLowerInvariant(), FoldTurkish(words[0])->ToLowerInvariant()))
                { error = L"Ad ile soyad ayn\u0131 olamaz. Ger\u00e7ek ad\u0131n\u0131 ve soyad\u0131n\u0131 yaz."; return false; }

            String^ folded = FoldTurkish(n)->ToLowerInvariant();
            String^ joined = folded->Replace(L" ", L"");
            for each (String^ bad in Blocklist())
            {
                if (String::Equals(joined, bad->Replace(L" ", L"")))
                {
                    error = L"Bu bir isim de\u011fil. Kamp\u00fcs A\u011f\u0131'nda anonim veya takma adla hesap a\u00e7\u0131lamaz.";
                    return false;
                }
                for each (String^ w in folded->Split(gcnew cli::array<wchar_t> { L' ' }))
                {
                    if (String::Equals(w, bad))
                    {
                        error = L"\"" + w + L"\" isim olarak kabul edilmiyor. Ger\u00e7ek ad\u0131n\u0131 ve soyad\u0131n\u0131 yaz.";
                        return false;
                    }
                }
            }
            return true;
        }

        static cli::array<String^>^ Blocklist()
        {
            return gcnew cli::array<String^> {
                L"anonim", L"anonymous", L"anon", L"isimsiz", L"bilinmeyen", L"bilinmiyor", L"misafir",
                L"guest", L"kullanici", L"user", L"ogrenci", L"student", L"test", L"deneme", L"admin",
                L"yonetici", L"root", L"asdf", L"qwerty", L"xxx", L"abc", L"null", L"none", L"yok",
                L"soyad", L"soyisim", L"isim", L"adsoyad", L"fake", L"sahte", L"gizli", L"kimse",
                L"nobody", L"falan", L"filan", L"ad soyad", L"isim soyisim" };
        }

        static bool HasVowel(String^ w)
        {
            String^ v = FoldTurkish(w)->ToLowerInvariant();
            for (int i = 0; i < v->Length; i++)
            {
                wchar_t c = v[i];
                if (c == L'a' || c == L'e' || c == L'i' || c == L'o' || c == L'u') return true;
            }
            return false;
        }

        // Rastgele tusa basilmis gibi mi? ("asdf", "qwer", "asdasd", "bcdfg", "lalala")
        static bool LooksRandom(String^ word)
        {
            String^ w = FoldTurkish(word)->ToLowerInvariant()->Replace(L"-", L"")->Replace(L"'", L"");
            if (w->Length < 3) return false;
            cli::array<String^>^ rows = gcnew cli::array<String^> {
                L"qwertyuiop", L"asdfghjkl", L"zxcvbnm", L"poiuytrewq", L"lkjhgfdsa", L"mnbvcxz",
                L"abcdefghijklmnopqrstuvwxyz", L"zyxwvutsrqponmlkjihgfedcba" };
            for each (String^ row in rows)
                for (int i = 0; i + 4 <= row->Length; i++)
                    if (w->Contains(row->Substring(i, 4))) return true;      // 4 harf ard arda (klavye / alfabe sirasi)
            for (int len = 1; len <= 3; len++)
            {
                if (w->Length % len != 0) continue;
                int times = w->Length / len;
                if ((len <= 2 && times < 3) || (len == 3 && times < 2)) continue;
                String^ unit = w->Substring(0, len);
                bool same = true;
                for (int i = len; i < w->Length; i += len)
                    if (!String::Equals(w->Substring(i, len), unit)) { same = false; break; }
                if (same) return true;                                       // "lalala", "asdasd"
            }
            int vowels = 0, cons = 0, maxCons = 0, vow = 0, maxVow = 0;
            for (int i = 0; i < w->Length; i++)
            {
                wchar_t c = w[i];
                bool v = (c == L'a' || c == L'e' || c == L'i' || c == L'o' || c == L'u');
                bool y = (c == L'y');
                if (v) vowels++;
                if (v || y) { cons = 0; vow = v ? vow + 1 : 0; if (vow > maxVow) maxVow = vow; }
                else { cons++; vow = 0; if (cons > maxCons) maxCons = cons; }
            }
            if (maxCons >= 5 || maxVow >= 5) return true;
            double ratio = (double)vowels / (double)w->Length;
            if (w->Length >= 5 && ratio < 0.12) return true;
            return false;
        }

        static bool HasTripleRepeat(String^ w)
        {
            String^ v = w->ToLowerInvariant();
            for (int i = 2; i < v->Length; i++)
                if (v[i] == v[i - 1] && v[i] == v[i - 2]) return true;
            return false;
        }

        // ------------------------------------------------------------
        //  E-posta ve sifre
        // ------------------------------------------------------------
        static bool IsValidEmail(String^ email)
        {
            if (String::IsNullOrWhiteSpace(email)) return false;
            return System::Text::RegularExpressions::Regex::IsMatch(email->Trim(),
                L"^[^@\\s]+@[^@\\s]+\\.[^@\\s]+$");
        }

        static bool IsUniversityEmail(String^ email)
        {
            if (!IsValidEmail(email)) return false;
            return email->Trim()->ToLowerInvariant()->EndsWith(L"@" + GetDomain());
        }

        // ------------------------------------------------------------
        //  Okul numarasi = kullanici adi (IMU OBS'de oldugu gibi)
        // ------------------------------------------------------------
        static bool IsAllDigits(String^ s)
        {
            if (String::IsNullOrEmpty(s)) return false;
            for (int i = 0; i < s->Length; i++)
                if (s[i] < L'0' || s[i] > L'9') return false;
            return true;
        }

        static bool IsStudentNumber(String^ s)
        {
            if (String::IsNullOrWhiteSpace(s)) return false;
            String^ t = s->Trim();
            return t->Length >= 5 && t->Length <= 14 && IsAllDigits(t);
        }

        // "okulno" -> "okulno@alanadi"; e-posta ise kucuk harfe cevrilir
        static String^ LoginToEmail(String^ input)
        {
            if (input == nullptr) return L"";
            String^ s = input->Trim()->ToLowerInvariant();
            if (IsStudentNumber(s)) return s + L"@" + GetDomain();
            return s;
        }

        // Universite e-postasinin @ oncesi rakamlardan olusuyorsa okul numarasidir
        static String^ NumberInEmail(String^ email)
        {
            if (!IsUniversityEmail(email)) return nullptr;
            String^ e = email->Trim();
            String^ local = e->Substring(0, e->IndexOf(L'@'));
            if (IsStudentNumber(local)) return local;
            return nullptr;
        }

        // T.C. kimlik numarasi bicimi: 11 hane, ilk hane 0 degil, 10. ve 11. hane kontrolu.
        // Numara hicbir yere yazilmaz; sifre olarak kullanilirsa yalnizca tuzlu ozeti saklanir.
        static bool IsTcFormat(String^ s)
        {
            if (s == nullptr || s->Length != 11 || !IsAllDigits(s)) return false;
            cli::array<int>^ d = gcnew cli::array<int>(11);
            for (int i = 0; i < 11; i++) d[i] = (int)(s[i] - L'0');
            if (d[0] == 0) return false;
            int odd = d[0] + d[2] + d[4] + d[6] + d[8];
            int even = d[1] + d[3] + d[5] + d[7];
            int d10 = ((odd * 7 - even) % 10 + 10) % 10;
            if (d10 != d[9]) return false;
            int sum = 0;
            for (int i = 0; i < 10; i++) sum += d[i];
            return (sum % 10) == d[10];
        }

        // ------------------------------------------------------------
        //  Sifre gucu: 0 zayif, 1 orta, 2 guclu
        //  Zayif kabul edilmez. Ogrencide (IMU OBS'deki gibi) gecerli T.C.
        //  kimlik numarasi bicimi de sifre olabilir.
        // ------------------------------------------------------------
        static bool IsCommonPassword(String^ pw)
        {
            String^ p = FoldTurkish(pw)->ToLowerInvariant();
            cli::array<String^>^ common = gcnew cli::array<String^> {
                L"12345678", L"123456789", L"1234567890", L"87654321", L"11111111", L"00000000", L"12121212",
                L"password", L"password1", L"password123", L"passw0rd", L"sifre123", L"sifre1234", L"parola123",
                L"qwerty123", L"qwertyui", L"qwe12345", L"asdf1234", L"abc12345", L"abcd1234", L"a1b2c3d4",
                L"q1w2e3r4", L"1q2w3e4r", L"iloveyou1", L"admin123", L"kampus123", L"kampus2026", L"ogrenci123",
                L"istanbul34", L"galatasaray1", L"fenerbahce1", L"besiktas1903", L"trabzon61", L"medeniyet1" };
            for each (String^ c in common)
                if (String::Equals(p, c)) return true;
            return false;
        }

        // "1234", "abcd", "4321", "aaaa", "qwer" gibi sira / tekrar var mi?
        static bool HasRun(String^ pw)
        {
            String^ p = FoldTurkish(pw)->ToLowerInvariant();
            int up = 1, down = 1, same = 1;
            for (int i = 1; i < p->Length; i++)
            {
                up = (p[i] == p[i - 1] + 1) ? up + 1 : 1;
                down = (p[i] == p[i - 1] - 1) ? down + 1 : 1;
                same = (p[i] == p[i - 1]) ? same + 1 : 1;
                if (up >= 4 || down >= 4 || same >= 4) return true;
            }
            cli::array<String^>^ rows = gcnew cli::array<String^> { L"qwertyuiop", L"asdfghjkl", L"zxcvbnm" };
            for each (String^ row in rows)
                for (int i = 0; i + 4 <= row->Length; i++)
                    if (p->Contains(row->Substring(i, 4))) return true;
            return false;
        }

        static int PasswordStrength(String^ pw, String^ fullName, String^ studentNo)
        {
            if (String::IsNullOrEmpty(pw) || pw->Length < 8) return 0;
            if (IsCommonPassword(pw)) return 0;
            bool lower = false, upper = false, digit = false, symbol = false;
            for (int i = 0; i < pw->Length; i++)
            {
                wchar_t c = pw[i];
                if (Char::IsLower(c)) lower = true;
                else if (Char::IsUpper(c)) upper = true;
                else if (Char::IsDigit(c)) digit = true;
                else if (!Char::IsWhiteSpace(c)) symbol = true;
            }
            int kinds = (lower ? 1 : 0) + (upper ? 1 : 0) + (digit ? 1 : 0) + (symbol ? 1 : 0);
            if (kinds < 2) return 0;
            int score = 1 + (pw->Length >= 12 ? 1 : 0) + (kinds - 1);
            if (HasRun(pw)) score--;
            // Adini ya da okul numarani icermesin
            String^ p = FoldTurkish(pw)->ToLowerInvariant();
            if (!String::IsNullOrWhiteSpace(fullName))
            {
                for each (String^ part in FoldTurkish(fullName)->ToLowerInvariant()->Split(gcnew cli::array<wchar_t> { L' ', L'-' }))
                    if (part->Length >= 3 && p->Contains(part)) { score--; break; }
            }
            if (!String::IsNullOrWhiteSpace(studentNo) && studentNo->Trim()->Length >= 4 && p->Contains(studentNo->Trim())) score--;
            if (score <= 1) return 0;
            if (score <= 3) return 1;
            return 2;
        }

        static String^ StrengthText(int s)
        {
            if (s >= 2) return L"Güçlü";
            if (s == 1) return L"Orta";
            return L"Zayıf";
        }

        static System::Drawing::Color StrengthColor(int s)
        {
            if (s >= 2) return System::Drawing::Color::FromArgb(94, 140, 97);     // ada cayi yesili
            if (s == 1) return System::Drawing::Color::FromArgb(201, 146, 70);    // kehribar
            return System::Drawing::Color::FromArgb(186, 84, 72);                 // kiremit kirmizisi
        }

        static bool ValidatePassword(String^ pw, bool allowTc, String^ fullName, String^ studentNo, String^% error)
        {
            error = nullptr;
            if (allowTc && IsTcFormat(pw)) return true;
            if (pw != nullptr && pw->Length == 11 && IsAllDigits(pw))
            {
                if (allowTc) error = L"Bu 11 haneli numara geçerli bir T.C. kimlik numarası değil. Kontrol edip tekrar yaz.";
                else error = L"Yalnızca rakamdan oluşan şifre zayıftır. (T.C. kimlik numarası yalnızca öğrenci hesaplarında şifre olabilir.)";
                return false;
            }
            if (pw == nullptr || pw->Length < 8) { error = L"Şifre en az 8 karakter olmalı."; return false; }
            if (PasswordStrength(pw, fullName, studentNo) == 0)
            {
                error = L"Bu şifre zayıf, kabul edilmiyor. Harf ile rakam (ya da simge) karışık olsun; "
                    L"1234, abcd, qwerty gibi sıralar, sık kullanılan şifreler, adın ya da okul numaran olmasın. "
                    L"Orta ya da güçlü bir şifre seç.";
                return false;
            }
            return true;
        }

        static bool ValidatePassword(String^ pw, String^% error)
        {
            return ValidatePassword(pw, true, nullptr, nullptr, error);
        }

        static bool ValidatePasswordOld(String^ pw, String^% error)
        {
            error = nullptr;
            // IMU OBS'deki gibi T.C. kimlik numarasi da sifre olabilir
            if (IsTcFormat(pw)) return true;
            if (pw != nullptr && pw->Length == 11 && IsAllDigits(pw))
            { error = L"Bu 11 haneli numara ge\u00e7erli bir T.C. kimlik numaras\u0131 de\u011fil. Kontrol edip tekrar yaz."; return false; }
            if (pw == nullptr || pw->Length < 8) { error = L"\u015eifre en az 8 karakter olmal\u0131."; return false; }
            bool letter = false, digit = false;
            for (int i = 0; i < pw->Length; i++)
            {
                if (Char::IsLetter(pw[i])) letter = true;
                if (Char::IsDigit(pw[i])) digit = true;
            }
            if (!letter || !digit) { error = L"\u015eifre en az bir harf ve bir rakam i\u00e7ermeli (ya da \u0130M\u00dc'deki gibi T.C. kimlik numaran olabilir)."; return false; }
            return true;
        }

        static String^ NewSalt()
        {
            cli::array<System::Byte>^ b = gcnew cli::array<System::Byte>(16);
            System::Security::Cryptography::RandomNumberGenerator::Create()->GetBytes(b);
            return Convert::ToBase64String(b);
        }

        static String^ HashPassword(String^ password, String^ salt)
        {
            System::Security::Cryptography::Rfc2898DeriveBytes^ k =
                gcnew System::Security::Cryptography::Rfc2898DeriveBytes(password, Convert::FromBase64String(salt), 10000);
            String^ result = Convert::ToBase64String(k->GetBytes(32));
            delete k;
            return result;
        }

        static bool CheckPassword(AccountInfo^ acc, String^ password)
        {
            if (acc == nullptr || password == nullptr) return false;
            return String::Equals(HashPassword(password, acc->Salt), acc->Hash);
        }

        // ------------------------------------------------------------
        //  Ogrenci kaydi (Ogrenci Isleri ornegi): data/student_registry.csv
        //  Universite e-postasi olan ogrenci adini YAZMAZ; ad buradan gelir.
        // ------------------------------------------------------------
        static String^ RegistryPath() { return System::IO::Path::Combine(DataDir(), L"student_registry.csv"); }

        static void EnsureRegistry()
        {
            String^ p = RegistryPath();
            if (System::IO::File::Exists(p)) return;
            String^ d = L"@" + GetDomain();
            cli::array<String^>^ lines = gcnew cli::array<String^> {
                L"eposta;ogrenciNo;adSoyad;bolum",
                L"eylul.ucar" + d + L";2026001;Eyl\u00fcl U\u00e7ar;Bilgisayar M\u00fchendisli\u011fi",
                L"ahmet.yilmaz" + d + L";2026002;Ahmet Y\u0131lmaz;Elektrik-Elektronik M\u00fchendisli\u011fi",
                L"zeynep.kaya" + d + L";2026003;Zeynep Kaya;End\u00fcstri M\u00fchendisli\u011fi",
                L"mert.demir" + d + L";2026004;Mert Demir;Mimarl\u0131k",
                L"selin.aydin" + d + L";2026005;Selin Ayd\u0131n;Bilgisayar M\u00fchendisli\u011fi" };
            System::IO::File::WriteAllLines(p, lines, System::Text::Encoding::UTF8);
        }

        // Okul numarasi ya da e-postayla Ogrenci Isleri kaydini bulur.
        // email: kayittaki resmi e-posta (okul no ile aranirsa farkli olabilir)
        static bool LookupStudentBy(String^ idOrEmail, String^% email, String^% fullName, String^% department, String^% studentNo)
        {
            email = nullptr; fullName = nullptr; department = nullptr; studentNo = nullptr;
            if (String::IsNullOrWhiteSpace(idOrEmail)) return false;
            String^ e = LoginToEmail(idOrEmail);
            if (!IsValidEmail(e)) return false;
            String^ no = IsStudentNumber(idOrEmail) ? idOrEmail->Trim() : NumberInEmail(e);
            try
            {
                EnsureRegistry();
                for each (String^ line in System::IO::File::ReadAllLines(RegistryPath(), System::Text::Encoding::UTF8))
                {
                    cli::array<String^>^ c = line->Split(gcnew cli::array<wchar_t> { L';' });
                    if (c->Length < 4) continue;
                    bool hit = String::Equals(c[0]->Trim()->ToLowerInvariant(), e)
                        || (no != nullptr && String::Equals(c[1]->Trim(), no));
                    if (hit)
                    {
                        email = c[0]->Trim()->ToLowerInvariant();
                        studentNo = c[1]->Trim();
                        fullName = c[2]->Trim();
                        department = c[3]->Trim();
                        return true;
                    }
                }
            }
            catch (Exception^) {}
            return false;
        }

        static bool LookupStudent(String^ email, String^% fullName, String^% department, String^% studentNo)
        {
            String^ regEmail = nullptr;
            return LookupStudentBy(email, regEmail, fullName, department, studentNo);
        }

        // ------------------------------------------------------------
        //  Ogrenci listesi yonetimi (Rektorluk / Ogrenci Isleri girer)
        //  Satir: eposta;ogrenciNo;adSoyad;bolum
        // ------------------------------------------------------------
        static bool RegistryCheckOn() { return GetSettingBool(L"registryCheck", true); }

        static List<cli::array<String^>^>^ ReadRegistry()
        {
            List<cli::array<String^>^>^ rows = gcnew List<cli::array<String^>^>();
            try
            {
                EnsureRegistry();
                cli::array<String^>^ lines = System::IO::File::ReadAllLines(RegistryPath(), System::Text::Encoding::UTF8);
                for (int i = 1; i < lines->Length; i++)
                {
                    cli::array<String^>^ c = lines[i]->Split(gcnew cli::array<wchar_t> { L';' });
                    if (c->Length < 4) continue;
                    rows->Add(gcnew cli::array<String^> { c[0]->Trim(), c[1]->Trim(), c[2]->Trim(), c[3]->Trim() });
                }
            }
            catch (Exception^) {}
            return rows;
        }

        static void SaveRegistry(List<cli::array<String^>^>^ rows)
        {
            List<String^>^ lines = gcnew List<String^>();
            lines->Add(L"eposta;ogrenciNo;adSoyad;bolum");
            for each (cli::array<String^>^ r in rows)
            {
                if (r == nullptr || r->Length < 4) continue;
                String^ no = Clean(r[1]);
                String^ email = Clean(r[0])->ToLowerInvariant();
                if (email->Length == 0 && IsStudentNumber(no)) email = no + L"@" + GetDomain();
                if (no->Length == 0 && email->Length == 0) continue;
                lines->Add(String::Join(L";", gcnew cli::array<String^> { email, no, NormalizeName(Clean(r[2])), Clean(r[3]) }));
            }
            System::IO::File::WriteAllLines(RegistryPath(), lines->ToArray(), System::Text::Encoding::UTF8);
        }

        // CSV / Excel'den kaydedilmis liste: ; ya da , ile ayrilmis. Basliga bakarak sutunlari bulur.
        static int ImportRegistry(String^ path, String^% error)
        {
            error = nullptr;
            try
            {
                cli::array<String^>^ lines = System::IO::File::ReadAllLines(path, System::Text::Encoding::UTF8);
                if (lines->Length == 0) { error = L"Dosya boş."; return 0; }
                wchar_t sep = lines[0]->Contains(L";") ? L';' : L',';
                cli::array<String^>^ head = lines[0]->Split(gcnew cli::array<wchar_t> { sep });
                int iMail = -1, iNo = -1, iName = -1, iDept = -1;
                for (int i = 0; i < head->Length; i++)
                {
                    String^ h = FoldTurkish(head[i])->ToLowerInvariant()->Replace(L" ", L"")->Replace(L"-", L"");
                    if (h->Contains(L"posta") || h->Contains(L"mail")) iMail = i;
                    else if (h->Contains(L"no") || h->Contains(L"numara")) iNo = i;
                    else if (h->Contains(L"ad") || h->Contains(L"isim")) iName = i;
                    else if (h->Contains(L"bolum") || h->Contains(L"fakulte") || h->Contains(L"program")) iDept = i;
                }
                int start = 1;
                if (iNo < 0 && iName < 0) { iMail = 0; iNo = 1; iName = 2; iDept = 3; start = 0; }   // basliksiz: bizim sira
                List<cli::array<String^>^>^ rows = ReadRegistry();
                int added = 0;
                for (int k = start; k < lines->Length; k++)
                {
                    cli::array<String^>^ c = lines[k]->Split(gcnew cli::array<wchar_t> { sep });
                    String^ no = (iNo >= 0 && iNo < c->Length) ? c[iNo]->Trim() : String::Empty;
                    String^ mail = (iMail >= 0 && iMail < c->Length) ? c[iMail]->Trim() : String::Empty;
                    String^ name = (iName >= 0 && iName < c->Length) ? c[iName]->Trim() : String::Empty;
                    String^ dept = (iDept >= 0 && iDept < c->Length) ? c[iDept]->Trim() : String::Empty;
                    if (no->Length == 0 && mail->Length == 0) continue;
                    bool exists = false;
                    for each (cli::array<String^>^ r in rows)
                        if ((no->Length > 0 && String::Equals(r[1], no)) || (mail->Length > 0 && String::Equals(r[0], mail->ToLowerInvariant())))
                        { exists = true; break; }
                    if (exists) continue;
                    rows->Add(gcnew cli::array<String^> { mail, no, name, dept });
                    added++;
                }
                SaveRegistry(rows);
                return added;
            }
            catch (Exception^ ex) { error = ex->Message; return 0; }
        }

        // Kayit ekraninda bolum onerileri: ogrenci kaydindaki bolumler + IMU fakulteleri
        static cli::array<String^>^ DepartmentChoices()
        {
            List<String^>^ list = gcnew List<String^>();
            try
            {
                EnsureRegistry();
                cli::array<String^>^ lines = System::IO::File::ReadAllLines(RegistryPath(), System::Text::Encoding::UTF8);
                for (int i = 1; i < lines->Length; i++)
                {
                    cli::array<String^>^ c = lines[i]->Split(gcnew cli::array<wchar_t> { L';' });
                    if (c->Length >= 4 && c[3]->Trim()->Length > 0 && !list->Contains(c[3]->Trim())) list->Add(c[3]->Trim());
                }
            }
            catch (Exception^) {}
            cli::array<String^>^ faculties = gcnew cli::array<String^> {
                L"Di\u015f Hekimli\u011fi Fak\u00fcltesi", L"Edebiyat Fak\u00fcltesi", L"E\u011fitim Bilimleri Fak\u00fcltesi",
                L"Hukuk Fak\u00fcltesi", L"\u0130lahiyat Fak\u00fcltesi", L"M\u00fchendislik ve Do\u011fa Bilimleri Fak\u00fcltesi",
                L"Sa\u011fl\u0131k Bilimleri Fak\u00fcltesi", L"Sanat, Tasar\u0131m ve Mimarl\u0131k Fak\u00fcltesi",
                L"Siyasal Bilgiler Fak\u00fcltesi", L"T\u0131p Fak\u00fcltesi", L"Turizm Fak\u00fcltesi" };
            for each (String^ f in faculties)
                if (!list->Contains(f)) list->Add(f);
            list->Sort(StringComparer::Create(Turkish(), true));
            return list->ToArray();
        }

        // ------------------------------------------------------------
        //  Hesaplar: data/accounts.csv  (eposta;ad;bolum;rol;no;tuz;ozet)
        // ------------------------------------------------------------
        static String^ AccountsPath() { return System::IO::Path::Combine(DataDir(), L"accounts.csv"); }

        static AccountInfo^ ParseAccount(cli::array<String^>^ c)
        {
            AccountInfo^ a = gcnew AccountInfo();
            a->Email = c[0]; a->FullName = c[1]; a->Department = c[2]; a->Role = c[3];
            a->StudentNo = c[4]; a->Salt = c[5]; a->Hash = c[6];
            return a;
        }

        static AccountInfo^ FindAccount(String^ email)
        {
            String^ p = AccountsPath();
            if (email == nullptr || !System::IO::File::Exists(p)) return nullptr;
            String^ e = email->Trim()->ToLowerInvariant();
            for each (String^ line in System::IO::File::ReadAllLines(p, System::Text::Encoding::UTF8))
            {
                cli::array<String^>^ c = line->Split(gcnew cli::array<wchar_t> { L';' });
                if (c->Length >= 7 && String::Equals(c[0], e)) return ParseAccount(c);
            }
            return nullptr;
        }

        // Giris ekrani: okul numarasi ya da e-postayla hesap bulur
        static AccountInfo^ FindAccountByLogin(String^ input)
        {
            if (String::IsNullOrWhiteSpace(input)) return nullptr;
            String^ s = input->Trim()->ToLowerInvariant();
            AccountInfo^ a = FindAccount(LoginToEmail(s));
            if (a != nullptr) return a;
            String^ no = IsStudentNumber(s) ? s : NumberInEmail(s);
            String^ p = AccountsPath();
            if (no == nullptr || !System::IO::File::Exists(p)) return nullptr;
            for each (String^ line in System::IO::File::ReadAllLines(p, System::Text::Encoding::UTF8))
            {
                cli::array<String^>^ c = line->Split(gcnew cli::array<wchar_t> { L';' });
                if (c->Length >= 7 && String::Equals(c[4]->Trim(), no)) return ParseAccount(c);
            }
            return nullptr;
        }

        // Ana ekran icin kullanici kimligi: kayittaki no > hesaptaki no > e-postadaki no
        static String^ StudentNoOf(String^ email)
        {
            String^ regEmail = nullptr; String^ n = nullptr; String^ d = nullptr; String^ no = nullptr;
            if (LookupStudentBy(email, regEmail, n, d, no) && !String::IsNullOrEmpty(no)) return no;
            AccountInfo^ a = FindAccount(email);
            if (a != nullptr && IsStudentNumber(a->StudentNo)) return a->StudentNo->Trim();
            return NumberInEmail(email);
        }

        static void SaveAccount(AccountInfo^ a)
        {
            String^ p = AccountsPath();
            List<String^>^ lines = gcnew List<String^>();
            if (System::IO::File::Exists(p))
            {
                for each (String^ line in System::IO::File::ReadAllLines(p, System::Text::Encoding::UTF8))
                {
                    cli::array<String^>^ c = line->Split(gcnew cli::array<wchar_t> { L';' });
                    if (c->Length >= 1 && String::Equals(c[0], a->Email)) continue;
                    if (line->Trim()->Length > 0) lines->Add(line);
                }
            }
            lines->Add(String::Join(L";", gcnew cli::array<String^> {
                a->Email, a->FullName, a->Department, a->Role, a->StudentNo, a->Salt, a->Hash }));
            System::IO::File::WriteAllLines(p, lines->ToArray(), System::Text::Encoding::UTF8);
        }

        // ------------------------------------------------------------
        //  Kurum yoneticisi (profesor / satin alan kurum): ozel e-postalar
        //  Bu e-postayla giris yapilinca ana ekranda Yonetim paneli acilir.
        // ------------------------------------------------------------
        static cli::array<String^>^ AdminEmails()
        {
            List<String^>^ list = gcnew List<String^>();
            String^ s = GetSetting(L"adminEmails", L"");
            for each (String^ p in s->Split(gcnew cli::array<wchar_t> { L',', L' ', L';' }, StringSplitOptions::RemoveEmptyEntries))
                if (IsValidEmail(p)) list->Add(p->Trim()->ToLowerInvariant());
            return list->ToArray();
        }

        static bool HasAdmin() { return AdminEmails()->Length > 0; }

        static bool IsAdminEmail(String^ email)
        {
            if (String::IsNullOrWhiteSpace(email)) return false;
            String^ e = email->Trim()->ToLowerInvariant();
            for each (String^ a in AdminEmails())
                if (String::Equals(a, e)) return true;
            return false;
        }

        static void SetAdminEmails(String^ text)
        {
            List<String^>^ list = gcnew List<String^>();
            for each (String^ p in text->Split(gcnew cli::array<wchar_t> { L',', L' ', L';', L'\n', L'\r' }, StringSplitOptions::RemoveEmptyEntries))
            {
                String^ e = p->Trim()->ToLowerInvariant();
                if (IsValidEmail(e) && !list->Contains(e)) list->Add(e);
            }
            SetSetting(L"adminEmails", String::Join(L",", list->ToArray()));
        }

        // "eylul.ucar@ismu.edu.tr" -> "ey***@ismu.edu.tr"
        static String^ MaskEmail(String^ e)
        {
            if (String::IsNullOrEmpty(e)) return L"";
            int at = e->IndexOf(L'@');
            if (at <= 0) return e;
            int keep = Math::Min(2, at);
            return e->Substring(0, keep) + L"***" + e->Substring(at);
        }

        // ------------------------------------------------------------
        //  Kayit defteri: data/kayit_defteri.csv (Excel'de acilir)
        //  Her kayit denemesi (acilan ya da reddedilen) bir satir.
        //  Sifre hicbir zaman yazilmaz.
        // ------------------------------------------------------------
        static String^ Clean(String^ s)
        {
            if (s == nullptr) return L"";
            return s->Replace(L";", L",")->Replace(L"\r", L" ")->Replace(L"\n", L" ")->Trim();
        }

        static String^ RegistrationLogPath() { return System::IO::Path::Combine(DataDir(), L"kayit_defteri.csv"); }

        static void LogRegistration(String^ result, String^ role, String^ studentNo, String^ email, String^ fullName, String^ department, String^ note)
        {
            try
            {
                String^ p = RegistrationLogPath();
                bool isNew = !System::IO::File::Exists(p);
                System::IO::StreamWriter^ w = gcnew System::IO::StreamWriter(p, true, gcnew System::Text::UTF8Encoding(true));
                if (isNew) w->WriteLine(L"Tarih;Saat;Sonuç;Rol;Okul no;E-posta;Ad Soyad;Bölüm;Not");
                DateTime n = DateTime::Now;
                w->WriteLine(String::Join(L";", gcnew cli::array<String^> {
                    n.ToString(L"dd.MM.yyyy"), n.ToString(L"HH:mm:ss"), Clean(result), Clean(role), Clean(studentNo),
                    Clean(email), Clean(fullName), Clean(department), Clean(note) }));
                w->Close();
            }
            catch (Exception^) {}
        }

        static List<cli::array<String^>^>^ ReadRegistrationLog()
        {
            List<cli::array<String^>^>^ rows = gcnew List<cli::array<String^>^>();
            try
            {
                String^ p = RegistrationLogPath();
                if (!System::IO::File::Exists(p)) return rows;
                cli::array<String^>^ lines = System::IO::File::ReadAllLines(p, System::Text::Encoding::UTF8);
                for (int i = 1; i < lines->Length; i++)
                {
                    cli::array<String^>^ c = lines[i]->Split(gcnew cli::array<wchar_t> { L';' });
                    if (c->Length >= 9) rows->Add(c);
                }
            }
            catch (Exception^) {}
            return rows;
        }

        static String^ RoleText(String^ role)
        {
            if (String::Equals(role, L"yonetici")) return L"Yönetici";
            if (String::Equals(role, L"misafir")) return L"Misafir";
            return L"Öğrenci";
        }

        // ------------------------------------------------------------
        //  E-posta dogrulama kodu (demo: kod ekranda gosterilir)
        // ------------------------------------------------------------
        static String^ NewCode()
        {
            cli::array<System::Byte>^ b = gcnew cli::array<System::Byte>(4);
            System::Security::Cryptography::RandomNumberGenerator::Create()->GetBytes(b);
            int v = Math::Abs(BitConverter::ToInt32(b, 0) % 900000) + 100000;
            return Convert::ToString(v);
        }

        static String^ Prompt(System::Windows::Forms::IWin32Window^ owner, String^ title, String^ message)
        {
            System::Windows::Forms::Form^ f = gcnew System::Windows::Forms::Form();
            f->Text = title;
            f->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            f->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
            f->MinimizeBox = false;
            f->MaximizeBox = false;
            f->ShowInTaskbar = false;
            f->ClientSize = System::Drawing::Size(380, 160);
            f->BackColor = UiTheme::Argb(255, 251, 244);
            f->Font = gcnew System::Drawing::Font(L"Segoe UI", 10.0f);

            System::Windows::Forms::Label^ l = gcnew System::Windows::Forms::Label();
            l->Text = message;
            l->Location = System::Drawing::Point(18, 14);
            l->Size = System::Drawing::Size(344, 48);
            l->ForeColor = UiTheme::Argb(24, 39, 71);
            f->Controls->Add(l);

            System::Windows::Forms::TextBox^ t = gcnew System::Windows::Forms::TextBox();
            t->Location = System::Drawing::Point(18, 68);
            t->Width = 344;
            t->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            f->Controls->Add(t);

            System::Windows::Forms::Button^ ok = gcnew System::Windows::Forms::Button();
            ok->Text = L"Onayla";
            ok->DialogResult = System::Windows::Forms::DialogResult::OK;
            ok->Location = System::Drawing::Point(262, 110);
            ok->Size = System::Drawing::Size(100, 34);
            ok->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            ok->FlatAppearance->BorderSize = 0;
            ok->BackColor = UiTheme::Argb(13, 118, 108);
            ok->ForeColor = System::Drawing::Color::White;
            f->Controls->Add(ok);

            System::Windows::Forms::Button^ cancel = gcnew System::Windows::Forms::Button();
            cancel->Text = L"Vazge\u00e7";
            cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            cancel->Location = System::Drawing::Point(154, 110);
            cancel->Size = System::Drawing::Size(100, 34);
            cancel->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            cancel->FlatAppearance->BorderSize = 0;
            cancel->BackColor = UiTheme::Argb(237, 233, 254);
            cancel->ForeColor = UiTheme::Argb(92, 78, 200);
            f->Controls->Add(cancel);

            f->AcceptButton = ok;
            f->CancelButton = cancel;

            String^ result = nullptr;
            if (f->ShowDialog(owner) == System::Windows::Forms::DialogResult::OK) result = t->Text->Trim();
            delete f;
            return result;
        }

        // Bolum secimi: aramali renkli liste (UiDialogs.h). Vazgecilirse nullptr doner.
        static String^ ChooseDepartment(System::Windows::Forms::IWin32Window^ owner)
        {
            PickDialog^ d = gcnew PickDialog(L"B\u00f6l\u00fcm\u00fcn\u00fc se\u00e7", L"\u00d6\u011frenci \u0130\u015fleri kayd\u0131nda bulunamad\u0131n",
                L"B\u00f6l\u00fcm\u00fcn\u00fc ya da fak\u00fclteni se\u00e7. Listede yoksa yaz\u0131p ekleyebilirsin.", DepartmentChoices());
            String^ result = nullptr;
            if (d->ShowDialog(owner) == System::Windows::Forms::DialogResult::OK) result = d->Result;
            delete d;
            return result;
        }

        // Kodu "gonderir" (demo: pencerede gosterir), 6 kutulu giris, 3 deneme hakki
        static bool VerifyEmailByCode(System::Windows::Forms::IWin32Window^ owner, String^ email)
        {
            return UiDialogs::VerifyCode(owner, email, L"E-posta do\u011frulama");
        }

        static String^ GuestRulesText()
        {
            return L"Misafir hesab\u0131n a\u00e7\u0131ld\u0131. Kurallar:\r\n\r\n"
                L"\u2022 Eri\u015fim: k\u00fct\u00fcphane, spor sahalar\u0131 ve yemekhane (derslik, otopark ve takas \u00f6\u011frencilere \u00f6zel).\r\n"
                L"\u2022 S\u0131nav haftalar\u0131nda k\u00fct\u00fcphane yaln\u0131zca \u00f6\u011frencilere a\u00e7\u0131kt\u0131r.\r\n"
                L"\u2022 Ba\u015fkalar\u0131na ad\u0131n k\u0131salt\u0131lm\u0131\u015f g\u00f6r\u00fcn\u00fcr (\u00f6r. Ay\u015fe K.).\r\n"
                L"\u2022 Kamp\u00fcs giri\u015finde kimlik g\u00f6sterilmesi istenebilir.\r\n"
                L"\u2022 Hesap 30 g\u00fcn ge\u00e7erlidir, gelmedi\u011fin her rezervasyonda g\u00fcven puan\u0131n d\u00fc\u015fer.";
        }
    };
}
