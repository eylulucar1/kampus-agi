#pragma once
// =====================================================================
//  AdminDialogs.h  -  Kurum yoneticisi (Rektorluk) pencereleri
//   - Ogrenci listesi : Ogrenci Isleri kaydi; tablo gibi duzenlenir,
//                       CSV / Excel'den eklenebilir. Kayitta okul no ya da
//                       okul e-postasi bu listede yoksa hesap acilmaz.
//   - Kayit defteri   : her kayit denemesi (acilan / reddedilen), Excel'de acilir
//   - Yonetici e-postasi: bu e-postalarla girilince Yonetim paneli acilir
// =====================================================================

#include "UiSkin.h"
#include "AccountRules.h"

namespace CampusReservationNetwork {

    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;
    using namespace System::Collections::Generic;

    // Tablolu modern pencere
    public ref class GridDialog : public ModernDialog
    {
    public:
        DataGridView^ Grid;

        GridDialog(String^ title, String^ subtitle, wchar_t glyph, int width, int bodyHeight, cli::array<String^>^ columns, bool editable)
            : ModernDialog(title, subtitle, glyph, UiStyle::Accent(), width, bodyHeight)
        {
            Grid = gcnew DataGridView();
            Grid->Location = Point(24, BodyTop - 6);
            Grid->Size = System::Drawing::Size(width - 48, bodyHeight - 8);
            Grid->Anchor = AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right | AnchorStyles::Bottom;
            Grid->BackgroundColor = Color::White;
            Grid->BorderStyle = System::Windows::Forms::BorderStyle::None;
            Grid->RowHeadersVisible = false;
            Grid->AllowUserToResizeRows = false;
            Grid->AllowUserToAddRows = editable;
            Grid->AllowUserToDeleteRows = editable;
            Grid->ReadOnly = !editable;
            Grid->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            Grid->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            Grid->EnableHeadersVisualStyles = false;
            Grid->ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle::None;
            Grid->ColumnHeadersHeight = 34;
            Grid->ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
            Grid->ColumnHeadersDefaultCellStyle->BackColor = UiTheme::Blush();
            Grid->ColumnHeadersDefaultCellStyle->ForeColor = UiTheme::RoseInk();
            Grid->ColumnHeadersDefaultCellStyle->SelectionBackColor = UiTheme::Blush();
            Grid->ColumnHeadersDefaultCellStyle->Font = gcnew System::Drawing::Font(L"Segoe UI Semibold", 9.5f);
            Grid->CellBorderStyle = DataGridViewCellBorderStyle::SingleHorizontal;
            Grid->GridColor = UiTheme::Petal();
            Grid->RowTemplate->Height = 32;
            Grid->DefaultCellStyle->Font = gcnew System::Drawing::Font(L"Segoe UI", 9.5f);
            Grid->DefaultCellStyle->ForeColor = UiTheme::RoseInk();
            Grid->DefaultCellStyle->SelectionBackColor = UiStyle::AccentTint(0.82f);
            Grid->DefaultCellStyle->SelectionForeColor = UiTheme::RoseInk();
            Grid->DefaultCellStyle->Padding = System::Windows::Forms::Padding(4, 0, 4, 0);
            for each (String^ c in columns)
            {
                int i = Grid->Columns->Add(c, c);
                Grid->Columns[i]->SortMode = DataGridViewColumnSortMode::Automatic;
            }
            Controls->Add(Grid);
            Grid->BringToFront();
        }

        void AddRow(cli::array<String^>^ values)
        {
            cli::array<Object^>^ o = gcnew cli::array<Object^>(values->Length);
            for (int i = 0; i < values->Length; i++) o[i] = values[i];
            Grid->Rows->Add(o);
        }

        List<cli::array<String^>^>^ Rows()
        {
            List<cli::array<String^>^>^ list = gcnew List<cli::array<String^>^>();
            for each (DataGridViewRow^ r in Grid->Rows)
            {
                if (r->IsNewRow) continue;
                cli::array<String^>^ v = gcnew cli::array<String^>(Grid->Columns->Count);
                bool any = false;
                for (int i = 0; i < v->Length; i++)
                {
                    Object^ o = r->Cells[i]->Value;
                    v[i] = String::Empty;
                    if (o != nullptr) v[i] = o->ToString()->Trim();
                    if (v[i]->Length > 0) any = true;
                }
                if (any) list->Add(v);
            }
            return list;
        }
    };

    public ref class AdminDialogs abstract sealed
    {
    private:
        static GridDialog^ registryDlg;
        static Label^ registryInfo;

        static void FillRegistry(GridDialog^ d)
        {
            d->Grid->Rows->Clear();
            for each (cli::array<String^>^ r in AccountRules::ReadRegistry())
                d->AddRow(gcnew cli::array<String^> { r[1], r[2], r[3], r[0] });
        }

        static void OnImportClick(Object^ sender, EventArgs^ e)
        {
            OpenFileDialog^ f = gcnew OpenFileDialog();
            f->Title = L"Öğrenci listesi (CSV)";
            f->Filter = L"CSV dosyası (*.csv;*.txt)|*.csv;*.txt|Tüm dosyalar|*.*";
            if (f->ShowDialog(registryDlg) != System::Windows::Forms::DialogResult::OK) return;
            // Once ekrandaki duzenlemeler kaydedilir, sonra dosyadakiler eklenir
            SaveFromGrid(registryDlg);
            String^ err = nullptr;
            int added = AccountRules::ImportRegistry(f->FileName, err);
            FillRegistry(registryDlg);
            if (err != nullptr) UiDialogs::Show(registryDlg, L"Öğrenci listesi", L"Dosya okunamadı: " + err, 3);
            else UiDialogs::Show(registryDlg, L"Öğrenci listesi", String::Format(L"{0} yeni öğrenci eklendi.", added), 1);
        }

        static void SaveFromGrid(GridDialog^ d)
        {
            List<cli::array<String^>^>^ rows = gcnew List<cli::array<String^>^>();
            for each (cli::array<String^>^ v in d->Rows())
                rows->Add(gcnew cli::array<String^> { v[3], v[0], v[1], v[2] });   // eposta;no;ad;bolum
            AccountRules::SaveRegistry(rows);
        }

        static void OnOpenLogClick(Object^ sender, EventArgs^ e)
        {
            try
            {
                String^ p = System::IO::Path::GetFullPath(AccountRules::RegistrationLogPath());
                if (!System::IO::File::Exists(p)) AccountRules::LogRegistration(L"-", L"", L"", L"", L"", L"", L"Defter oluşturuldu");
                System::Diagnostics::Process::Start(p);
            }
            catch (Exception^ ex)
            {
                UiDialogs::Show(nullptr, L"Kayıt defteri", L"Dosya açılamadı: " + ex->Message, 3);
            }
        }

    public:
        // Yonetici hesabi: e-posta + ad soyad + sifre. Sifre tuzlu ozet (PBKDF2) olarak saklanir.
        // Hesap hazir olunca bu e-posta yonetici listesine de eklenir.
        static bool SetupAdminAccount(IWin32Window^ owner, String^ email)
        {
            String^ e = email->Trim()->ToLowerInvariant();
            AccountInfo^ old = AccountRules::FindAccount(e);
            String^ oldName = L"";
            if (old != nullptr) oldName = old->FullName;

            // 1) Ad soyad
            TextDialog^ nd = gcnew TextDialog(L"Yönetici hesabı", e, L"Yöneticinin adı soyadı", oldName,
                (wchar_t)0xE77B, (wchar_t)0xE77B, L"Devam");
            String^ name = nullptr;
            while (true)
            {
                if (nd->ShowDialog(owner) != System::Windows::Forms::DialogResult::OK) { delete nd; return false; }
                String^ err = nullptr;
                if (AccountRules::ValidateFullName(nd->Value, err)) { name = AccountRules::NormalizeName(nd->Value); break; }
                nd->ErrorText = err;
            }
            delete nd;

            // 2) Sifre (iki kez, guc kurallarina uymali)
            PasswordDialog^ pd = gcnew PasswordDialog(L"Yönetici şifresi", e);
            String^ pw = nullptr;
            while (true)
            {
                if (pd->ShowDialog(owner) != System::Windows::Forms::DialogResult::OK) { delete pd; return false; }
                String^ err = nullptr;
                if (!String::Equals(pd->Password, pd->Confirm)) err = L"İki şifre aynı değil.";
                else AccountRules::ValidatePassword(pd->Password, false, name, L"", err);
                if (err == nullptr) { pw = pd->Password; break; }
                pd->ErrorText = err;
            }
            delete pd;

            AccountInfo^ acc = gcnew AccountInfo();
            acc->Email = e;
            acc->FullName = name;
            acc->Department = L"Kurum yönetimi";
            acc->Role = L"yonetici";
            acc->StudentNo = L"";
            acc->Salt = AccountRules::NewSalt();
            acc->Hash = AccountRules::HashPassword(pw, acc->Salt);
            AccountRules::SaveAccount(acc);

            List<String^>^ admins = gcnew List<String^>(AccountRules::AdminEmails());
            if (!admins->Contains(e)) admins->Add(e);
            AccountRules::SetAdminEmails(String::Join(L",", admins->ToArray()));
            AccountRules::LogRegistration(L"Açıldı", AccountRules::RoleText(L"yonetici"), L"", e, name, L"Kurum yönetimi", L"Yönetici hesabı");
            return true;
        }

        // Ogrenci listesi (Ogrenci Isleri): tablo gibi duzenlenir
        static void ShowRegistry(IWin32Window^ owner)
        {
            GridDialog^ d = gcnew GridDialog(L"Öğrenci listesi",
                L"Öğrenci İşleri kaydı · listede olmayan okul numarasıyla hesap açılamaz",
                (wchar_t)0xE716, 820, 420, gcnew cli::array<String^> { L"Okul no", L"Ad Soyad", L"Bölüm", L"E-posta" }, true);
            registryDlg = d;
            FillRegistry(d);
            Label^ hint = d->AddText(L"Satıra tıklayıp düzenleyebilir, en alttaki boş satıra yeni öğrenci yazabilir, "
                L"satırı seçip Delete ile silebilirsin. E-posta boşsa okulno@alanadı kullanılır.",
                24, d->ClientSize.Height - 64 - 46, d->ClientSize.Width - 48, 40, 9.0f, false, UiStyle::Gray());
            hint->Anchor = AnchorStyles::Left | AnchorStyles::Right | AnchorStyles::Bottom;
            d->Grid->Height -= 46;
            PillButton^ save = d->AddButton(L"Kaydet", true, System::Windows::Forms::DialogResult::OK);
            PillButton^ imp = d->AddButton(L"CSV'den ekle", false, System::Windows::Forms::DialogResult::None);
            imp->Click += gcnew EventHandler(&AdminDialogs::OnImportClick);
            d->AddButton(L"Vazgeç", false, System::Windows::Forms::DialogResult::Cancel);
            d->AcceptButton = nullptr;
            if (d->ShowDialog(owner) == System::Windows::Forms::DialogResult::OK)
            {
                SaveFromGrid(d);
                UiDialogs::Show(owner, L"Öğrenci listesi", String::Format(L"Liste kaydedildi · {0} öğrenci.",
                    AccountRules::ReadRegistry()->Count), 1);
            }
            registryDlg = nullptr;
            delete d;
        }

        // Kayit defteri: her kayit denemesi
        static void ShowLog(IWin32Window^ owner)
        {
            GridDialog^ d = gcnew GridDialog(L"Kayıt defteri",
                L"Her kayıt denemesi: açılan ve reddedilen hesaplar (şifreler yazılmaz)",
                (wchar_t)0xE81C, 980, 440,
                gcnew cli::array<String^> { L"Tarih", L"Saat", L"Sonuç", L"Rol", L"Okul no", L"E-posta", L"Ad Soyad", L"Bölüm", L"Not" }, false);
            List<cli::array<String^>^>^ rows = AccountRules::ReadRegistrationLog();
            for (int i = rows->Count - 1; i >= 0; i--)   // en yenisi ustte
                d->AddRow(rows[i]);
            d->Grid->Columns[0]->FillWeight = 70;
            d->Grid->Columns[1]->FillWeight = 55;
            d->Grid->Columns[2]->FillWeight = 85;
            d->Grid->Columns[3]->FillWeight = 60;
            d->Grid->Columns[8]->FillWeight = 140;
            for each (DataGridViewRow^ r in d->Grid->Rows)
            {
                Object^ v = r->Cells[2]->Value;
                if (v != nullptr && v->ToString()->StartsWith(L"Red"))
                    r->Cells[2]->Style->ForeColor = UiTheme::Clay();
            }
            PillButton^ close = d->AddButton(L"Kapat", true, System::Windows::Forms::DialogResult::OK);
            PillButton^ excel = d->AddButton(L"Excel'de aç", false, System::Windows::Forms::DialogResult::None);
            excel->Click += gcnew EventHandler(&AdminDialogs::OnOpenLogClick);
            d->AcceptButton = close;
            d->CancelButton = close;
            d->ShowDialog(owner);
            delete d;
        }

        // Yonetici e-postalari (virgulle birden fazla)
        static void EditAdmins(IWin32Window^ owner)
        {
            TextDialog^ t = gcnew TextDialog(L"Yönetici e-postası",
                L"Bu e-postalarla giriş yapınca Yönetim paneli açılır",
                L"E-posta (birden fazlaysa virgülle ayır)", String::Join(L", ", AccountRules::AdminEmails()),
                (wchar_t)0xE77B, (wchar_t)0xE715, L"Kaydet");
            while (true)
            {
                if (t->ShowDialog(owner) != System::Windows::Forms::DialogResult::OK) break;
                String^ v = t->Value;
                bool ok = v->Length > 0;
                for each (String^ p in v->Split(gcnew cli::array<wchar_t> { L',', L' ', L';' }, StringSplitOptions::RemoveEmptyEntries))
                    if (!AccountRules::IsValidEmail(p->Trim())) ok = false;
                if (!ok) { t->ErrorText = L"Geçerli bir e-posta yaz (örnek: rektorluk@" + AccountRules::GetDomain() + L")."; continue; }
                AccountRules::SetAdminEmails(v);
                // Hesabi (sifresi) olmayan yoneticiler icin ad ve sifre belirlenir
                int made = 0;
                for each (String^ a in AccountRules::AdminEmails())
                {
                    if (AccountRules::FindAccount(a) != nullptr) continue;
                    if (SetupAdminAccount(owner, a)) made++;
                }
                UiDialogs::Show(owner, L"Yönetici e-postası", L"Kaydedildi. Bu e-posta ve şifresiyle giriş yapınca Yönetim paneli doğrudan açılır.", 1);
                break;
            }
            delete t;
        }
    };
}
