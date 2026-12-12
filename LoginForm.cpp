// =====================================================================
//  LoginForm.cpp  -  Giris / Kayit mantigi
//  Tasarim LoginForm.h icinde (tasarim ekraninda duzenlenebilir).
//  Kurallar:
//   - Kullanici adi: okul numarasi (IMU OBS gibi) ya da e-posta.
//     Okul no yazilirsa  no@alanadi  universite e-postasi sayilir.
//   - Universite e-postasi / okul no: ogrenci. Ogrenci Isleri listesinde
//     (Rektorlugun girdigi liste) YOKSA hesap acilmaz: sahte numara engellenir.
//     Listede varsa ad soyad ve bolum oradan gelir (degistirilemez).
//   - Kisisel e-posta: misafir. Gercek ad soyad zorunlu (rastgele harf,
//     "asdf", "test" gibi adlar reddedilir) + e-posta dogrulama kodu.
//   - Kurum yoneticisi e-postasi (Kurum ayarlarinda kayitli): giriste
//     dogrudan Yonetim paneli acilir.
//   - Sifre: zayif sifre kabul edilmez (orta ya da guclu). Ogrencide IMU
//     OBS'deki gibi T.C. kimlik numarasi bicimi de olur.
//   - Her kayit denemesi data/kayit_defteri.csv'ye yazilir (sifre yazilmaz).
//   - Sifre hicbir yerde acik saklanmaz (PBKDF2 + tuz).
// =====================================================================
#include "LoginForm.h"
#include "AccountRules.h"
#include "UiSkin.h"
#include "AdminDialogs.h"     // yonetici hesabi (e-posta + sifre)

namespace CampusReservationNetwork {

    // Uyarilar da modern pencerede (UiDialogs.h)
    static void Warn(System::Windows::Forms::IWin32Window^ owner, String^ message)
    {
        UiDialogs::Show(owner, L"Kamp\u00fcs A\u011f\u0131", message, 2);
    }

    static void LockName(System::Windows::Forms::TextBox^ t, bool locked)
    {
        t->ReadOnly = locked;
        if (locked) t->BackColor = UiTheme::Argb(243, 241, 250);
        else t->BackColor = System::Drawing::Color::White;
    }

    // ------------------------------------------------------------
    //  Gorunum: renkler, yuvarlak kutular, sifre gucu, (i) bilgileri
    // ------------------------------------------------------------
    void LoginForm::MapDesignerColors()
    {
        UiSkin::MapTree(this);
    }

    void LoginForm::SkinLogin()
    {
        // Pencere simgesi: exe'nin simgesi (app.rc · app.ico)
        try { this->Icon = System::Drawing::Icon::ExtractAssociatedIcon(System::Windows::Forms::Application::ExecutablePath); }
        catch (System::Exception^) {}
        // Sekme kutusu: puruzsuz yuvarlak kose (kenar yumusatma UiSkin'de)
        panelTabs->Region = nullptr;
        UiFx::Round(panelTabs, 16);
        // Ana renk: turkuaz (canlı tema rengi)
        btnAuthSubmit->BackColor = UiStyle::Accent();
        btnAuthSubmit->ForeColor = System::Drawing::Color::White;
        btnAuthSubmit->FlatAppearance->MouseOverBackColor = UiTheme::Mix(UiTheme::ForWhiteText(UiStyle::Accent()), UiTheme::RoseInk(), 0.12f);
        label1->ForeColor = UiStyle::AccentText();
        UiSkin::Apply(this);

        // Sifre gucu: "Sifre" basliginin sag ucunda
        lblStrength = gcnew System::Windows::Forms::Label();
        lblStrength->AutoSize = false;
        lblStrength->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
        lblStrength->Font = gcnew System::Drawing::Font(L"Segoe UI Semibold", 9.0f);
        lblStrength->BackColor = System::Drawing::Color::Transparent;
        lblStrength->Size = System::Drawing::Size(220, lblPassword->Height);
        lblStrength->Location = System::Drawing::Point(panelAuth->Width - 220, lblPassword->Top);
        lblStrength->Visible = false;
        panelAuth->Controls->Add(lblStrength);
        txtPassword->TextChanged += gcnew System::EventHandler(this, &LoginForm::OnPasswordTyped);
        txtFullName->TextChanged += gcnew System::EventHandler(this, &LoginForm::OnPasswordTyped);

        // (i) bilgi noktalari
        UiSkin::AddInfo(lblEmail,
            String::Format(L"Okul numaran\u0131 (\u00f6rn. 2026001) ya da @{0} e-postan\u0131 yazarsan \u00f6\u011frenci hesab\u0131 a\u00e7\u0131l\u0131r. "
                L"Numaran \u00d6\u011frenci \u0130\u015fleri listesinde olmal\u0131; ad\u0131n ve b\u00f6l\u00fcm\u00fcn oradan gelir.\r\n"
                L"Ki\u015fisel e-postayla (gmail vb.) misafir hesab\u0131 a\u00e7\u0131l\u0131r: ger\u00e7ek ad\u0131n ve e-posta do\u011frulamas\u0131 gerekir.",
                AccountRules::GetDomain()), 6);
        infoPassword = UiSkin::AddInfo(lblPassword,
            L"Zay\u0131f \u015fifre kabul edilmez; orta ya da g\u00fc\u00e7l\u00fc olmal\u0131.\r\n"
            L"\u2022 En az 8 karakter, harf ile rakam (ya da simge) kar\u0131\u015f\u0131k\r\n"
            L"\u2022 12345678, abcd1234, qwerty gibi s\u0131ralar ve \u00e7ok bilinen \u015fifreler olmaz\r\n"
            L"\u2022 Ad\u0131n ya da okul numaran \u015fifrede ge\u00e7mesin\r\n"
            L"\u00d6\u011frenciler \u0130M\u00dc OBS'deki gibi T.C. kimlik numaras\u0131n\u0131 da \u015fifre yapabilir.", 6);
        UpdateStrength();
    }

    void LoginForm::OnPasswordTyped(System::Object^ sender, System::EventArgs^ e)
    {
        UpdateStrength();
    }

    void LoginForm::UpdateStrength()
    {
        if (lblStrength == nullptr) return;
        lblStrength->Top = lblPassword->Top;
        if (infoPassword != nullptr)
            infoPassword->Top = lblPassword->Top + (lblPassword->Height - infoPassword->Height) / 2;
        SoftFrame^ frame = UiSkin::FrameOf(txtPassword);
        String^ pw = txtPassword->Text;
        if (!isRegisterMode || pw->Length == 0)
        {
            lblStrength->Visible = false;
            if (frame != nullptr) frame->Meter = 0.0f;
            return;
        }
        String^ raw = txtEmail->Text->Trim();
        String^ email = AccountRules::LoginToEmail(raw);
        bool student = AccountRules::IsUniversityEmail(email) && !AccountRules::IsAdminEmail(email);
        String^ text;
        System::Drawing::Color col;
        float meter;
        if (student && AccountRules::IsTcFormat(pw))
        {
            text = L"T.C. kimlik no (OBS gibi)";
            col = AccountRules::StrengthColor(1);
            meter = 0.66f;
        }
        else
        {
            String^ no = AccountRules::IsStudentNumber(raw) ? raw : AccountRules::NumberInEmail(email);
            int s = AccountRules::PasswordStrength(pw, txtFullName->Text, no);
            text = L"\u015eifre g\u00fcc\u00fc: " + AccountRules::StrengthText(s);
            col = AccountRules::StrengthColor(s);
            meter = (s == 0) ? 0.33f : ((s == 1) ? 0.66f : 1.0f);
        }
        lblStrength->Text = text;
        lblStrength->ForeColor = col;
        lblStrength->Visible = true;
        lblStrength->BringToFront();
        if (frame != nullptr)
        {
            frame->MeterColor = col;
            frame->Meter = meter;
        }
    }

    // Giris Yap / Kayit Ol arasi yumusak gecis
    void LoginForm::SwitchMode(bool registerMode)
    {
        if (registerMode == isRegisterMode)
        {
            OnEmailChanged(nullptr, nullptr);
            return;
        }
        UiSkin::BeginFade(panelAuth);
        SetAuthMode(registerMode);
        OnEmailChanged(nullptr, nullptr);
        UpdateStrength();
        UiSkin::EndFade(panelAuth, 260);
    }

    // Okul no / e-posta yazildikca rol ipucunu ve Ad Soyad kutusunu ayarla
    void LoginForm::OnEmailChanged(System::Object^ sender, System::EventArgs^ e)
    {
        String^ raw = txtEmail->Text->Trim();
        String^ domain = AccountRules::GetDomain();
        String^ email = AccountRules::LoginToEmail(raw);

        if (AccountRules::IsAdminEmail(email))
        {
            lblRoleHint->Text = L"Kurum y\u00f6neticisi \u00b7 giri\u015fte Y\u00f6netim paneli a\u00e7\u0131l\u0131r";
            if (txtFullName->ReadOnly) txtFullName->Text = L"";
            LockName(txtFullName, false);
        }
        else if (AccountRules::IsUniversityEmail(email))
        {
            String^ regEmail = nullptr;
            String^ name = nullptr;
            String^ dept = nullptr;
            String^ no = nullptr;
            if (AccountRules::LookupStudentBy(raw, regEmail, name, dept, no))
            {
                lblRoleHint->Text = String::Format(L"\u00d6\u011frenci \u00b7 {0} \u00b7 ad\u0131n okul kayd\u0131ndan gelir", no);
                if (isRegisterMode) txtFullName->Text = name;
                LockName(txtFullName, true);
            }
            else
            {
                if (isRegisterMode && AccountRules::RegistryCheckOn() && raw->Length >= 5)
                    lblRoleHint->Text = L"Bu numara / e-posta okul listesinde yok";
                else if (isRegisterMode)
                    lblRoleHint->Text = String::Format(L"\u00d6\u011frenci \u00b7 {0} \u00b7 ad\u0131n\u0131 soyad\u0131n\u0131 yaz", email);
                else
                    lblRoleHint->Text = String::Format(L"\u00d6\u011frenci giri\u015fi \u00b7 {0}", email);
                // Kayittan gelen ad kaldiysa temizle, kutuyu ac
                if (txtFullName->ReadOnly) txtFullName->Text = L"";
                LockName(txtFullName, false);
            }
        }
        else
        {
            if (txtFullName->ReadOnly) txtFullName->Text = L"";
            LockName(txtFullName, false);
            if (raw->Contains(L"@"))
                lblRoleHint->Text = L"Misafir hesab\u0131 \u00b7 tam ad\u0131n ve e-posta do\u011frulamas\u0131 gerekir";
            else
                lblRoleHint->Text = String::Format(L"Okul no ya da @{0}: tam eri\u015fim \u00b7 di\u011fer: misafir", domain);
        }
        UpdateStrength();
    }

    void LoginForm::OnAuthSubmit(System::Object^ sender, System::EventArgs^ e)
    {
        String^ raw = txtEmail->Text->Trim();
        String^ email = AccountRules::LoginToEmail(raw);
        String^ password = txtPassword->Text;
        bool byNumber = AccountRules::IsStudentNumber(raw);

        if (!AccountRules::IsValidEmail(email))
        {
            Warn(this, L"Okul numaran\u0131 ya da ge\u00e7erli bir e-posta adresi yaz.");
            txtEmail->Focus();
            return;
        }

        bool admin = AccountRules::IsAdminEmail(email);
        bool student = AccountRules::IsUniversityEmail(email) && !admin;
        if (!student && !admin && !AccountRules::GetSettingBool(L"guestAccess", true))
        {
            Warn(this, L"Kurum \u015fu an misafir hesaplar\u0131na izin vermiyor. Okul numaranla ya da \u00fcniversite e-postanla giri\u015f yap.");
            return;
        }

        // ---------------- GIRIS ----------------
        if (!isRegisterMode)
        {
            AccountInfo^ acc = AccountRules::FindAccountByLogin(raw);
            if (acc == nullptr)
            {
                if (byNumber)
                    Warn(this, L"Bu okul numaras\u0131yla bir hesap yok. \u00d6nce \"Kay\u0131t Ol\" sekmesinden hesap a\u00e7.");
                else
                    Warn(this, L"Bu e-postayla bir hesap yok. \u00d6nce \"Kay\u0131t Ol\" sekmesinden hesap a\u00e7.");
                return;
            }
            if (!AccountRules::CheckPassword(acc, password))
            {
                Warn(this, L"\u015eifre hatal\u0131.");
                txtPassword->SelectAll();
                txtPassword->Focus();
                return;
            }
            ResultFullName = acc->FullName;
            ResultEmail = acc->Email;
            ResultDepartment = acc->Department;
            ResultIsGuest = String::Equals(acc->Role, L"misafir");
            ResultIsAdmin = AccountRules::IsAdminEmail(acc->Email) || String::Equals(acc->Role, L"yonetici");
            if (ResultIsAdmin) ResultIsGuest = false;
            this->DialogResult = System::Windows::Forms::DialogResult::OK;
            this->Close();
            return;
        }

        // ---------------- KAYIT ----------------
        String^ role = L"misafir";
        if (admin) role = L"yonetici";
        else if (student) role = L"ogrenci";
        String^ typedName = txtFullName->Text;
        String^ regEmail = nullptr;
        String^ regName = nullptr;
        String^ regDept = nullptr;
        String^ regNo = nullptr;
        bool inRegistry = student && AccountRules::LookupStudentBy(raw, regEmail, regName, regDept, regNo);
        if (inRegistry) email = regEmail;   // kayittaki resmi e-posta
        String^ noForLog = inRegistry ? regNo : (byNumber ? raw : AccountRules::NumberInEmail(email));

        // Okul kaydi kontrolu: listede olmayan okul numarasi / e-postasi kabul edilmez
        if (student && !inRegistry && AccountRules::RegistryCheckOn())
        {
            AccountRules::LogRegistration(L"Reddedildi", AccountRules::RoleText(role), noForLog, email, typedName, L"", L"Okul listesinde yok");
            Warn(this, L"Bu okul numaras\u0131 / e-posta \u00d6\u011frenci \u0130\u015fleri listesinde bulunamad\u0131, hesap a\u00e7\u0131lamaz.\r\n\r\n"
                L"Bu okulun \u00f6\u011frencisiysen numaran\u0131 kontrol et ya da \u00d6\u011frenci \u0130\u015fleri'ne ba\u015fvur. "
                L"\u00d6\u011frenci de\u011filsen ki\u015fisel e-postanla misafir hesab\u0131 a\u00e7abilirsin.");
            txtEmail->Focus();
            return;
        }

        AccountInfo^ existing = AccountRules::FindAccountByLogin(raw);
        if (existing == nullptr && inRegistry) existing = AccountRules::FindAccountByLogin(regEmail);
        if (existing == nullptr && inRegistry && AccountRules::IsStudentNumber(regNo)) existing = AccountRules::FindAccountByLogin(regNo);
        if (existing != nullptr)
        {
            AccountRules::LogRegistration(L"Reddedildi", AccountRules::RoleText(role), noForLog, email, typedName, L"", L"Hesap zaten var");
            Warn(this, L"Bu okul numaras\u0131 / e-postayla zaten bir hesap var. \"Giri\u015f Yap\" sekmesini kullan.");
            return;
        }

        AccountInfo^ acc = gcnew AccountInfo();
        acc->Email = email;
        if (student && inRegistry)
        {
            acc->FullName = regName;
            acc->Department = regDept;
            acc->StudentNo = regNo;
            acc->Role = L"ogrenci";
        }
        else
        {
            String^ nameError = nullptr;
            if (!AccountRules::ValidateFullName(typedName, nameError))
            {
                AccountRules::LogRegistration(L"Reddedildi", AccountRules::RoleText(role), noForLog, email, typedName, L"", L"Ad soyad kabul edilmedi");
                Warn(this, nameError);
                txtFullName->Focus();
                return;
            }
            acc->FullName = AccountRules::NormalizeName(typedName);

            if (admin)
            {
                acc->Department = L"Kurum y\u00f6netimi";
                acc->StudentNo = L"";
                acc->Role = L"yonetici";
            }
            else if (student)
            {
                // Okul listesi kontrolu kapaliysa: bolumunu kendisi secer
                String^ dept = AccountRules::ChooseDepartment(this);
                if (dept == nullptr) return;
                String^ no = AccountRules::NumberInEmail(email);
                acc->Department = dept;
                acc->StudentNo = no == nullptr ? String::Empty : no;
                acc->Role = L"ogrenci";
            }
            else
            {
                acc->Department = L"Misafir";
                acc->StudentNo = L"";
                acc->Role = L"misafir";
            }
        }

        // Sifre: zayif olan kabul edilmez (ogrencide T.C. kimlik no bicimi olur)
        String^ pwError = nullptr;
        if (!AccountRules::ValidatePassword(password, student, acc->FullName, acc->StudentNo, pwError))
        {
            AccountRules::LogRegistration(L"Reddedildi", AccountRules::RoleText(role), noForLog, email, acc->FullName, acc->Department, L"Zay\u0131f \u015fifre");
            Warn(this, pwError);
            txtPassword->Focus();
            return;
        }

        // E-posta sahipligi: dogrulama kodu
        if (!AccountRules::VerifyEmailByCode(this, email))
        {
            AccountRules::LogRegistration(L"Reddedildi", AccountRules::RoleText(role), noForLog, email, acc->FullName, acc->Department, L"E-posta do\u011frulanmad\u0131");
            return;
        }

        acc->Salt = AccountRules::NewSalt();
        acc->Hash = AccountRules::HashPassword(password, acc->Salt);
        AccountRules::SaveAccount(acc);
        AccountRules::LogRegistration(L"Kay\u0131t a\u00e7\u0131ld\u0131", AccountRules::RoleText(acc->Role), acc->StudentNo, acc->Email, acc->FullName, acc->Department, L"");

        if (!student && !admin)
            UiDialogs::Show(this, L"Misafir hesab\u0131", AccountRules::GuestRulesText(), 0);

        ResultFullName = acc->FullName;
        ResultEmail = acc->Email;
        ResultDepartment = acc->Department;
        ResultIsGuest = !student && !admin;
        ResultIsAdmin = admin;
        this->DialogResult = System::Windows::Forms::DialogResult::OK;
        this->Close();
    }

    // Sifremi unuttum: hesap bul -> kod -> yeni sifre (yalnizca tuzlu ozeti saklanir)
    void LoginForm::OnForgotClicked(System::Object^ sender, System::Windows::Forms::LinkLabelLinkClickedEventArgs^ e)
    {
        // 1) Hesabi bul
        TextDialog^ findDlg = gcnew TextDialog(L"\u015eifreni s\u0131f\u0131rla", L"\u00d6nce hesab\u0131n\u0131 bulal\u0131m",
            L"Okul numaran ya da e-postan", txtEmail->Text->Trim(), (wchar_t)0xE72E, (wchar_t)0xE77B, L"Kod g\u00f6nder");
        AccountInfo^ acc = nullptr;
        String^ login = nullptr;
        while (true)
        {
            if (findDlg->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) { delete findDlg; return; }
            login = findDlg->Value;
            if (login->Length == 0) { findDlg->ErrorText = L"Okul numaran\u0131 ya da e-postan\u0131 yaz."; continue; }
            acc = AccountRules::FindAccountByLogin(login);
            if (acc != nullptr) break;
            findDlg->ErrorText = L"Bu okul numaras\u0131 / e-postayla bir hesap bulunamad\u0131. \u00d6nce \"Kay\u0131t Ol\" sekmesinden hesap a\u00e7.";
        }
        delete findDlg;

        // 2) E-postaya gelen kod
        if (!UiDialogs::VerifyCode(this, acc->Email, L"\u015eifre s\u0131f\u0131rlama")) return;

        // 3) Yeni sifre (zayif olan kabul edilmez)
        bool isStudent = String::Equals(acc->Role, L"ogrenci");
        PasswordDialog^ pd = gcnew PasswordDialog(L"Yeni \u015fifre", acc->Email);
        String^ pw = nullptr;
        while (true)
        {
            if (pd->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) { delete pd; return; }
            String^ err = nullptr;
            if (!String::Equals(pd->Password, pd->Confirm)) err = L"\u0130ki \u015fifre ayn\u0131 de\u011fil.";
            else AccountRules::ValidatePassword(pd->Password, isStudent, acc->FullName, acc->StudentNo, err);
            if (err == nullptr) { pw = pd->Password; break; }
            pd->ErrorText = err;
        }
        delete pd;

        acc->Salt = AccountRules::NewSalt();
        acc->Hash = AccountRules::HashPassword(pw, acc->Salt);
        AccountRules::SaveAccount(acc);

        UiDialogs::Show(this, L"\u015eifren yenilendi", L"Yeni \u015fifrenle hemen giri\u015f yapabilirsin.", 1);
        if (isRegisterMode) SwitchMode(false);
        txtEmail->Text = login;
        txtPassword->Text = L"";
        OnEmailChanged(nullptr, nullptr);
        txtPassword->Focus();
    }

    // Universite / Kurum ayarlari: kurum yoneticisinin e-postasi
    //  - Henuz yonetici yoksa: e-postasi burada kaydedilir (ilk kurulum)
    //  - Varsa: yonetici o e-postayla giris yapinca Yonetim paneli acilir
    void LoginForm::OnUniversitySetupClicked(System::Object^ sender, System::Windows::Forms::LinkLabelLinkClickedEventArgs^ e)
    {
        if (!AccountRules::HasAdmin())
        {
            TextDialog^ t = gcnew TextDialog(L"Kurum y\u00f6neticisi", L"\u0130lk kurulum \u00b7 rekt\u00f6rl\u00fck, profes\u00f6r ya da sat\u0131n alan kurum",
                L"Y\u00f6neticinin e-postas\u0131", L"", (wchar_t)0xE77B, (wchar_t)0xE715, L"Kaydet");
            String^ adminEmail = nullptr;
            while (true)
            {
                if (t->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) { delete t; return; }
                String^ v = t->Value->ToLowerInvariant();
                if (!AccountRules::IsValidEmail(v)) { t->ErrorText = L"Ge\u00e7erli bir e-posta yaz (\u00f6rnek: rektorluk@" + AccountRules::GetDomain() + L")."; continue; }
                adminEmail = v;
                break;
            }
            delete t;
            // Yonetici hesabi: ad soyad + sifre (sifre ozetlenerek saklanir)
            if (!AdminDialogs::SetupAdminAccount(this, adminEmail)) return;
            UiDialogs::Show(this, L"Kurum y\u00f6neticisi haz\u0131r",
                String::Format(L"{0} art\u0131k kurum y\u00f6neticisi ve hesab\u0131 a\u00e7\u0131ld\u0131.\r\n\r\nBu e-posta ve belirledi\u011fin \u015fifreyle \"Giri\u015f Yap\". "
                    L"Ana ekranda do\u011frudan Y\u00f6netim paneli a\u00e7\u0131l\u0131r: kurum ayarlar\u0131, \u00f6\u011frenci listesi, kay\u0131t defteri, "
                    L"duyurular ve kamp\u00fcs haritas\u0131.", adminEmail), 1);
            SwitchMode(false);
            txtEmail->Text = adminEmail;
            txtPassword->Text = L"";
            txtPassword->Focus();
            return;
        }

        cli::array<String^>^ list = AccountRules::AdminEmails();
        System::Text::StringBuilder^ masked = gcnew System::Text::StringBuilder();
        for each (String^ a in list)
        {
            if (masked->Length > 0) masked->Append(L", ");
            masked->Append(AccountRules::MaskEmail(a));
        }
        UiDialogs::Show(this, L"Kurum ayarlar\u0131",
            String::Format(L"Kurum ayarlar\u0131 yaln\u0131zca y\u00f6neticiye a\u00e7\u0131kt\u0131r.\r\n\r\nY\u00f6netici e-postas\u0131yla ({0}) giri\u015f yapt\u0131\u011f\u0131nda "
                L"ana ekranda do\u011frudan Y\u00f6netim paneli a\u00e7\u0131l\u0131r. Y\u00f6netici yeni y\u00f6netici e-postalar\u0131n\u0131 panelden ekleyebilir.\r\n\r\n"
                L"\u015eu anki alan ad\u0131: @{1}", masked->ToString(), AccountRules::GetDomain()), 0);
        if (list->Length == 1)
        {
            if (isRegisterMode && AccountRules::FindAccount(list[0]) != nullptr) SwitchMode(false);
            txtEmail->Text = list[0];
            txtPassword->Focus();
        }
    }
}
