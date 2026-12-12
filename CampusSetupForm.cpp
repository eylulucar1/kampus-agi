// =====================================================================
//  CampusSetupForm.cpp - Kampus Kurulumu ekraninin calisma ani kodu
//  Okul yoneticisi: plan resmini yukler, binalari / girisleri / dolaplari
//  tiklayarak koyar, yollari cizer, her binanin masa ve oda sayilarini
//  yazar ve kaydeder. Bilgiler data/kurum/ altina CSV olarak yazilir.
// =====================================================================
#include "CampusSetupForm.h"
#include "CampusConfig.h"
#include "CampusEditorCanvas.h"
#include "AccountRules.h"
#include "UiSkin.h"   // gul kurusu tema + yumusak gorunum

namespace CampusReservationNetwork {

    using namespace System;
    using namespace System::IO;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;
    using namespace System::Collections::Generic;

    static CampusConfig^ Cfg(Object^ o) { return dynamic_cast<CampusConfig^>(o); }
    static CampusEditorCanvas^ Canvas(Control^ c) { return dynamic_cast<CampusEditorCanvas^>(c); }

    static String^ CellText(DataGridViewCell^ cell)
    {
        if (cell == nullptr || cell->Value == nullptr) return L"";
        return cell->Value->ToString()->Trim();
    }

    static bool CellBool(DataGridViewCell^ cell)
    {
        if (cell == nullptr || cell->Value == nullptr) return false;
        try { return Convert::ToBoolean(cell->Value); }
        catch (Exception^) { return false; }
    }

    static DataGridViewTextBoxColumn^ TextColumn(String^ header, float weight)
    {
        DataGridViewTextBoxColumn^ c = gcnew DataGridViewTextBoxColumn();
        c->HeaderText = header;
        c->FillWeight = weight;
        c->SortMode = DataGridViewColumnSortMode::NotSortable;
        return c;
    }

    static DataGridViewCheckBoxColumn^ CheckColumn(String^ header, float weight)
    {
        DataGridViewCheckBoxColumn^ c = gcnew DataGridViewCheckBoxColumn();
        c->HeaderText = header;
        c->FillWeight = weight;
        return c;
    }

    // -----------------------------------------------------------------
    //  Kurulum
    // -----------------------------------------------------------------
    void CampusSetupForm::SetupEditor()
    {
        Saved = false;
        dirty = false;
        loadingProps = true;
        UiSkin::MapTree(this);   // tasarimdaki renkler temaya

        CampusEditorCanvas^ canvas = gcnew CampusEditorCanvas();
        canvas->Dock = DockStyle::Fill;
        panelCanvasHost->Controls->Add(canvas);
        editorCanvas = canvas;

        // Alan tablosu: Kat | Alan turu | Adet | Kisi | Sessiz | Priz | Pencere | Ad / not
        dgvSpaces->AllowUserToAddRows = true;
        dgvSpaces->AllowUserToResizeRows = false;
        dgvSpaces->RowHeadersVisible = false;
        dgvSpaces->BackgroundColor = Color::White;
        dgvSpaces->BorderStyle = System::Windows::Forms::BorderStyle::None;
        dgvSpaces->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
        dgvSpaces->EditMode = DataGridViewEditMode::EditOnEnter;
        dgvSpaces->Columns->Add(TextColumn(L"Kat", 40));
        DataGridViewComboBoxColumn^ kind = gcnew DataGridViewComboBoxColumn();
        kind->HeaderText = L"Alan t\u00fcr\u00fc";
        kind->FillWeight = 120;
        kind->DisplayStyle = DataGridViewComboBoxDisplayStyle::DropDownButton;
        for each (String^ n in CampusConfig::SpaceNames()) kind->Items->Add(n);
        dgvSpaces->Columns->Add(kind);
        dgvSpaces->Columns->Add(TextColumn(L"Adet", 42));
        dgvSpaces->Columns->Add(TextColumn(L"Ki\u015fi", 38));
        dgvSpaces->Columns->Add(CheckColumn(L"Sessiz", 46));
        dgvSpaces->Columns->Add(CheckColumn(L"Priz", 38));
        dgvSpaces->Columns->Add(CheckColumn(L"Pencere", 52));
        dgvSpaces->Columns->Add(TextColumn(L"Ad / not", 96));   // "Hasan Polatkan", "Hali saha"; # ile ders etiketi

        // Olaylar
        EventHandler^ tool = gcnew EventHandler(this, &CampusSetupForm::OnToolChanged);
        rdoToolSelect->CheckedChanged += tool;
        rdoToolBuilding->CheckedChanged += tool;
        rdoToolGate->CheckedChanged += tool;
        rdoToolLocker->CheckedChanged += tool;
        rdoToolRoad->CheckedChanged += tool;
        rdoToolStairs->CheckedChanged += tool;
        rdoToolDelete->CheckedChanged += tool;
        rdoToolScale->CheckedChanged += tool;
        canvas->SelectionChanged += gcnew EventHandler(this, &CampusSetupForm::OnSelectionChanged);
        canvas->ConfigChanged += gcnew EventHandler(this, &CampusSetupForm::OnConfigChanged);
        canvas->ScaleMeasured += gcnew EventHandler(this, &CampusSetupForm::OnScaleMeasured);
        txtName->TextChanged += gcnew EventHandler(this, &CampusSetupForm::OnNameChanged);
        cmbCategory->SelectedIndexChanged += gcnew EventHandler(this, &CampusSetupForm::OnCategoryChanged);
        txtInstitution->TextChanged += gcnew EventHandler(this, &CampusSetupForm::OnConfigChanged);
        txtCampus->TextChanged += gcnew EventHandler(this, &CampusSetupForm::OnConfigChanged);
        chkDemoData->CheckedChanged += gcnew EventHandler(this, &CampusSetupForm::OnConfigChanged);
        dgvSpaces->CellEndEdit += gcnew DataGridViewCellEventHandler(this, &CampusSetupForm::OnGridCellEndEdit);
        dgvSpaces->CellValueChanged += gcnew DataGridViewCellEventHandler(this, &CampusSetupForm::OnGridCellEndEdit);
        dgvSpaces->CurrentCellDirtyStateChanged += gcnew EventHandler(this, &CampusSetupForm::OnGridDirty);
        dgvSpaces->DataError += gcnew DataGridViewDataErrorEventHandler(this, &CampusSetupForm::OnGridDataError);
        dgvSpaces->RowsRemoved += gcnew DataGridViewRowsRemovedEventHandler(this, &CampusSetupForm::OnGridRowsRemoved);
        dgvSpaces->DefaultValuesNeeded += gcnew DataGridViewRowEventHandler(this, &CampusSetupForm::OnGridDefaultValues);
        btnLoadImage->Click += gcnew EventHandler(this, &CampusSetupForm::OnLoadImage);
        btnClearImage->Click += gcnew EventHandler(this, &CampusSetupForm::OnClearImage);
        btnTemplateDemo->Click += gcnew EventHandler(this, &CampusSetupForm::OnTemplateDemo);
        btnTemplateImu->Click += gcnew EventHandler(this, &CampusSetupForm::OnTemplateImu);
        btnSave->Click += gcnew EventHandler(this, &CampusSetupForm::OnSave);
        btnClose->Click += gcnew EventHandler(this, &CampusSetupForm::OnCloseClick);
        this->FormClosing += gcnew FormClosingEventHandler(this, &CampusSetupForm::OnFormClosingCheck);

        // Kayitli kurulum varsa onu ac, yoksa bos baslat
        bool exists = CampusConfig::Exists();
        if (exists) config = CampusConfig::Load();
        else config = gcnew CampusConfig();
        chkDemoData->Checked = exists && AccountRules::GetSettingBool(L"demoMode", false);

        loadingProps = false;
        LoadConfigToUi();
        OnToolChanged(rdoToolSelect, EventArgs::Empty);
        UiSkin::Apply(this);     // yuvarlak dugmeler, tek oklu acilir listeler, yuvarlak kutular
        dirty = false;
    }

    void CampusSetupForm::LoadConfigToUi()
    {
        CampusConfig^ c = Cfg(config);
        loadingProps = true;
        txtInstitution->Text = c->Institution;
        txtCampus->Text = c->Campus;
        loadingProps = false;
        shownPoint = nullptr;                       // eski kurulumun tablosu yazilmasin
        dgvSpaces->Rows->Clear();
        Canvas(editorCanvas)->SetConfig(c, c->LoadMapImage());
        lblScale->Text = String::Format(L"1 birim = {0:0.###} m", c->MetersPerUnit);
        UpdateProps();
        UpdateSummary();
    }

    // -----------------------------------------------------------------
    //  Secili nokta ve alan tablosu
    // -----------------------------------------------------------------
    void CampusSetupForm::UpdateProps()
    {
        CampusPoint^ p = Canvas(editorCanvas)->Selected;
        loadingProps = true;
        if (p == nullptr)
        {
            lblPropsTitle->Text = L"Se\u00e7ili nokta yok";
            txtName->Text = L"";
            txtName->Enabled = false;
            cmbCategory->SelectedIndex = -1;
            cmbCategory->Enabled = false;
            dgvSpaces->Enabled = false;
            lblSpacesHint->Text = L"Haritada bir binaya t\u0131kla; masa ve oda say\u0131lar\u0131n\u0131 buraya yaz.";
        }
        else
        {
            bool building = p->Kind == PointKind::Building;
            if (building) lblPropsTitle->Text = L"Bina";
            else if (p->Kind == PointKind::Gate) lblPropsTitle->Text = L"Giri\u015f kap\u0131s\u0131";
            else if (p->Kind == PointKind::Locker) lblPropsTitle->Text = L"Takas dolab\u0131";
            else lblPropsTitle->Text = L"Yol noktas\u0131";
            txtName->Enabled = p->Kind != PointKind::Junction;
            txtName->Text = p->Name;
            cmbCategory->Enabled = building;
            if (building) cmbCategory->SelectedIndex = (int)p->Category;
            else cmbCategory->SelectedIndex = -1;
            dgvSpaces->Enabled = building;
            if (building) lblSpacesHint->Text = L"Her sat\u0131r bir kat ve alan t\u00fcr\u00fc. \u00d6rnek: Kat 2 \u00b7 Sessiz masa \u00b7 80 adet";
            else lblSpacesHint->Text = L"Masa ve oda say\u0131lar\u0131 yaln\u0131zca binalar i\u00e7in girilir.";
        }
        loadingProps = false;
    }

    void CampusSetupForm::StoreSpaces()
    {
        CampusConfig^ c = Cfg(config);
        CampusPoint^ p = dynamic_cast<CampusPoint^>(shownPoint);
        if (c == nullptr || p == nullptr || p->Kind != PointKind::Building) return;
        if (!c->Points->Contains(p)) return;        // bina silinmis
        for (int i = c->Spaces->Count - 1; i >= 0; i--)
            if (String::Equals(c->Spaces[i]->Building, p->Id)) c->Spaces->RemoveAt(i);

        cli::array<String^>^ names = CampusConfig::SpaceNames();
        for each (DataGridViewRow^ row in dgvSpaces->Rows)
        {
            if (row->IsNewRow) continue;
            int kind = Array::IndexOf(names, CellText(row->Cells[1]));
            if (kind < 0) continue;
            CampusSpace^ s = gcnew CampusSpace();
            s->Building = p->Id;
            s->Floor = CellText(row->Cells[0]);
            s->Kind = (SpaceKind)kind;
            s->Count = Math::Max(0, CampusConfig::ParseI(CellText(row->Cells[2]), 0));
            s->Seats = Math::Max(1, CampusConfig::ParseI(CellText(row->Cells[3]), 1));
            s->Quiet = CellBool(row->Cells[4]);
            s->Outlet = CellBool(row->Cells[5]);
            s->Window = CellBool(row->Cells[6]);
            if (row->Cells->Count > 7) s->Tag = CampusConfig::Clean(CellText(row->Cells[7]));
            c->Spaces->Add(s);
        }
    }

    void CampusSetupForm::LoadSpaces()
    {
        loadingProps = true;
        dgvSpaces->Rows->Clear();
        CampusPoint^ p = dynamic_cast<CampusPoint^>(shownPoint);
        if (p != nullptr && p->Kind == PointKind::Building)
        {
            for each (CampusSpace^ s in Cfg(config)->Spaces)
            {
                if (!String::Equals(s->Building, p->Id)) continue;
                dgvSpaces->Rows->Add(s->Floor, CampusConfig::SpaceName(s->Kind), Convert::ToString(s->Count),
                    Convert::ToString(s->Seats), s->Quiet, s->Outlet, s->Window, s->Tag);
            }
        }
        loadingProps = false;
    }

    void CampusSetupForm::UpdateSummary()
    {
        CampusConfig^ c = Cfg(config);
        if (c == nullptr) return;
        int desks = 0, rooms = 0, classrooms = 0, fields = 0, parking = 0, halls = 0;
        for each (CampusSpace^ s in c->Spaces)
        {
            switch (s->Kind)
            {
            case SpaceKind::QuietDesk:
            case SpaceKind::ComputerDesk: desks += s->Count; break;
            case SpaceKind::GroupRoom: rooms += s->Count; break;
            case SpaceKind::Classroom: classrooms += s->Count; break;
            case SpaceKind::SportsField: fields += s->Count; break;
            case SpaceKind::ParkingSpot: parking += s->Count; break;
            case SpaceKind::Hall: halls += s->Count; break;
            default: break;
            }
        }
        String^ text = String::Format(L"{0} bina \u00b7 {1} giri\u015f \u00b7 {2} dolap \u00b7 {3} yol   |   {4} masa \u00b7 {5} grup odas\u0131 \u00b7 {6} derslik \u00b7 {7} salon \u00b7 {8} saha \u00b7 {9} park yeri",
            gcnew cli::array<Object^> { c->CountOf(PointKind::Building), c->CountOf(PointKind::Gate), c->CountOf(PointKind::Locker), c->Roads->Count,
            desks, rooms, classrooms, halls, fields, parking });
        List<String^>^ lost = c->UnreachableBuildings();
        if (lost->Count > 0)
        {
            text = text + L"   |   Yola ba\u011fl\u0131 de\u011fil: " + String::Join(L", ", lost->ToArray());
            lblSummary->ForeColor = UiTheme::Argb(201, 79, 42);
        }
        else lblSummary->ForeColor = UiTheme::Argb(100, 108, 140);
        lblSummary->Text = text;
    }

    // -----------------------------------------------------------------
    //  Araclar ve harita olaylari
    // -----------------------------------------------------------------
    void CampusSetupForm::OnToolChanged(Object^ sender, EventArgs^ e)
    {
        RadioButton^ r = dynamic_cast<RadioButton^>(sender);
        if (r != nullptr && !r->Checked) return;    // isaret kalkan dugmeyi yok say
        EditorTool t = EditorTool::Select;
        String^ hint = L"Bir noktaya t\u0131klay\u0131p s\u00fcr\u00fckleyerek ta\u015f\u0131. Se\u00e7ili noktay\u0131 Delete tu\u015fuyla silebilirsin.";
        if (rdoToolBuilding->Checked)
        {
            t = EditorTool::Building;
            hint = L"Binan\u0131n giri\u015fine t\u0131kla. Sonra sa\u011fdan ad\u0131n\u0131, t\u00fcr\u00fcn\u00fc ve masa / oda say\u0131lar\u0131n\u0131 yaz.";
        }
        else if (rdoToolGate->Checked)
        {
            t = EditorTool::Gate;
            hint = L"Kamp\u00fcs\u00fcn giri\u015f kap\u0131lar\u0131na t\u0131kla. Misafirlerin rotas\u0131 buradan ba\u015flar.";
        }
        else if (rdoToolLocker->Checked)
        {
            t = EditorTool::Locker;
            hint = L"Ak\u0131ll\u0131 takas dolaplar\u0131n\u0131n yerine t\u0131kla. Takasta herkese en yak\u0131n dolap se\u00e7ilir.";
        }
        else if (rdoToolRoad->Checked)
        {
            t = EditorTool::Road;
            hint = L"Bir noktaya, sonra bir sonrakine t\u0131kla: aralar\u0131na yol \u00e7izilir. Bo\u015f yere t\u0131klarsan orada yol noktas\u0131 olu\u015fur. Bitirmek i\u00e7in sa\u011f t\u0131k.";
        }
        else if (rdoToolStairs->Checked)
        {
            t = EditorTool::Stairs;
            hint = L"Merdivenli yollar, engelsiz rota isteyenlere hi\u00e7 \u00f6nerilmez. \u00c7izimi yol \u00e7izimiyle ayn\u0131.";
        }
        else if (rdoToolDelete->Checked)
        {
            t = EditorTool::Delete;
            hint = L"Silmek istedi\u011fin noktaya ya da yola t\u0131kla.";
        }
        else if (rdoToolScale->Checked)
        {
            t = EditorTool::Scale;
            hint = L"Planda uzunlu\u011funu bildi\u011fin iki noktaya t\u0131kla (\u00f6r. Google Haritalar'da \u00f6l\u00e7t\u00fc\u011f\u00fcn bir yol). Sonra ka\u00e7 metre oldu\u011funu yaz.";
        }
        Canvas(editorCanvas)->SetTool(t);
        lblToolHint->Text = hint;
    }

    void CampusSetupForm::OnSelectionChanged(Object^ sender, EventArgs^ e)
    {
        StoreSpaces();
        shownPoint = Canvas(editorCanvas)->Selected;
        LoadSpaces();
        UpdateProps();
        UpdateSummary();
    }

    void CampusSetupForm::OnConfigChanged(Object^ sender, EventArgs^ e)
    {
        if (loadingProps) return;
        dirty = true;
        UpdateSummary();
    }

    void CampusSetupForm::OnScaleMeasured(Object^ sender, EventArgs^ e)
    {
        CampusConfig^ c = Cfg(config);
        float units = Canvas(editorCanvas)->MeasuredUnits;
        String^ answer = AccountRules::Prompt(this, L"\u00d6l\u00e7ek",
            String::Format(L"Se\u00e7ti\u011fin iki nokta aras\u0131 ger\u00e7ekte ka\u00e7 metre? (haritada {0:0} birim)", units));
        if (String::IsNullOrWhiteSpace(answer)) return;
        float m = CampusConfig::ParseF(answer, 0);
        if (m <= 0 || units <= 0)
        {
            MessageBox::Show(this, L"Ge\u00e7erli bir mesafe yaz (\u00f6rnek: 120).", L"\u00d6l\u00e7ek", MessageBoxButtons::OK, MessageBoxIcon::Information);
            return;
        }
        c->MetersPerUnit = m / units;
        lblScale->Text = String::Format(L"1 birim = {0:0.###} m", c->MetersPerUnit);
        dirty = true;
        UpdateSummary();
    }

    void CampusSetupForm::OnNameChanged(Object^ sender, EventArgs^ e)
    {
        if (loadingProps) return;
        CampusPoint^ p = Canvas(editorCanvas)->Selected;
        if (p == nullptr || p->Kind == PointKind::Junction) return;
        p->Name = CampusConfig::Clean(txtName->Text);
        Canvas(editorCanvas)->RefreshView();
        dirty = true;
    }

    void CampusSetupForm::OnCategoryChanged(Object^ sender, EventArgs^ e)
    {
        if (loadingProps) return;
        CampusPoint^ p = Canvas(editorCanvas)->Selected;
        if (p == nullptr || p->Kind != PointKind::Building || cmbCategory->SelectedIndex < 0) return;
        p->Category = (BuildingKind)cmbCategory->SelectedIndex;
        Canvas(editorCanvas)->RefreshView();
        dirty = true;
    }

    // -----------------------------------------------------------------
    //  Alan tablosu olaylari
    // -----------------------------------------------------------------
    void CampusSetupForm::OnGridCellEndEdit(Object^ sender, DataGridViewCellEventArgs^ e)
    {
        if (loadingProps) return;
        StoreSpaces();
        dirty = true;
        UpdateSummary();
    }

    void CampusSetupForm::OnGridDirty(Object^ sender, EventArgs^ e)
    {
        // Onay kutusu ve acilir liste degisince hemen islensin
        if (!dgvSpaces->IsCurrentCellDirty) return;
        DataGridViewCell^ cell = dgvSpaces->CurrentCell;
        if (dynamic_cast<DataGridViewCheckBoxCell^>(cell) != nullptr || dynamic_cast<DataGridViewComboBoxCell^>(cell) != nullptr)
            dgvSpaces->CommitEdit(DataGridViewDataErrorContexts::Commit);
    }

    void CampusSetupForm::OnGridDataError(Object^ sender, DataGridViewDataErrorEventArgs^ e)
    {
        e->ThrowException = false;   // hatali deger: sessizce yok say
    }

    void CampusSetupForm::OnGridRowsRemoved(Object^ sender, DataGridViewRowsRemovedEventArgs^ e)
    {
        if (loadingProps) return;
        StoreSpaces();
        dirty = true;
        UpdateSummary();
    }

    void CampusSetupForm::OnGridDefaultValues(Object^ sender, DataGridViewRowEventArgs^ e)
    {
        e->Row->Cells[0]->Value = L"1";
        e->Row->Cells[1]->Value = CampusConfig::SpaceName(SpaceKind::QuietDesk);
        e->Row->Cells[2]->Value = L"10";
        e->Row->Cells[3]->Value = L"1";
        e->Row->Cells[4]->Value = true;
        e->Row->Cells[5]->Value = true;
        e->Row->Cells[6]->Value = false;
    }

    // -----------------------------------------------------------------
    //  Plan resmi
    // -----------------------------------------------------------------
    void CampusSetupForm::OnLoadImage(Object^ sender, EventArgs^ e)
    {
        OpenFileDialog^ dlg = gcnew OpenFileDialog();
        dlg->Title = L"Kamp\u00fcs plan\u0131 resmini se\u00e7";
        dlg->Filter = L"Resim dosyalar\u0131|*.png;*.jpg;*.jpeg;*.bmp|T\u00fcm dosyalar|*.*";
        if (dlg->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;
        UseImage(dlg->FileName);
    }

    void CampusSetupForm::UseImage(String^ fileName)
    {
        CampusConfig^ c = Cfg(config);
        try
        {
            Directory::CreateDirectory(CampusConfig::Folder());
            String^ name = L"harita" + Path::GetExtension(fileName)->ToLowerInvariant();
            String^ target = Path::Combine(CampusConfig::Folder(), name);
            if (!String::Equals(Path::GetFullPath(fileName), Path::GetFullPath(target), StringComparison::OrdinalIgnoreCase))
                File::Copy(fileName, target, true);
            c->MapImage = name;
            Image^ img = c->LoadMapImage();
            if (img == nullptr)
            {
                c->MapImage = L"";
                MessageBox::Show(this, L"Bu resim a\u00e7\u0131lamad\u0131. PNG ya da JPG dene.", L"Plan resmi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            c->Rescale((float)img->Width, (float)img->Height);
            Canvas(editorCanvas)->SetImage(img);
            lblScale->Text = String::Format(L"1 birim = {0:0.###} m", c->MetersPerUnit);
            lblToolHint->Text = L"Plan y\u00fcklendi. \u015eimdi binalar\u0131 yerle\u015ftir; en sonda 4. ad\u0131mla bir mesafe girerek \u00f6l\u00e7e\u011fi ayarla.";
            dirty = true;
            UpdateSummary();
        }
        catch (Exception^ ex)
        {
            MessageBox::Show(this, L"Resim kopyalanamad\u0131: " + ex->Message, L"Plan resmi", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }
    }

    void CampusSetupForm::OnClearImage(Object^ sender, EventArgs^ e)
    {
        CampusConfig^ c = Cfg(config);
        if (String::IsNullOrEmpty(c->MapImage)) return;
        c->MapImage = L"";
        float h = 1000.0f * c->Height / Math::Max(1.0f, c->Width);
        c->Rescale(1000.0f, h);
        Canvas(editorCanvas)->SetImage(nullptr);
        lblScale->Text = String::Format(L"1 birim = {0:0.###} m", c->MetersPerUnit);
        dirty = true;
        UpdateSummary();
    }

    // -----------------------------------------------------------------
    //  Hazir baslangiclar
    // -----------------------------------------------------------------
    void CampusSetupForm::OnTemplateDemo(Object^ sender, EventArgs^ e)
    {
        if (Cfg(config)->Points->Count > 0 &&
            MessageBox::Show(this, L"\u015eu anki \u00e7izim silinip \u00f6rnek kamp\u00fcs a\u00e7\u0131ls\u0131n m\u0131?", L"\u00d6rnek kamp\u00fcs",
                MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes)
            return;
        config = CampusConfig::Demo();
        LoadConfigToUi();
        dirty = true;
    }

    void CampusSetupForm::OnTemplateImu(Object^ sender, EventArgs^ e)
    {
        if (Cfg(config)->Points->Count > 0 &&
            MessageBox::Show(this, L"\u015eu anki \u00e7izim silinip \u0130M\u00dc \u015fablonu a\u00e7\u0131ls\u0131n m\u0131?", L"\u0130M\u00dc \u015fablonu",
                MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes)
            return;
        config = CampusConfig::ImuTemplate();
        LoadConfigToUi();
        dirty = true;
        MessageBox::Show(this,
            L"\u0130M\u00dc G\u00f6ztepe Kamp\u00fcs\u00fc a\u00e7\u0131ld\u0131: Kuzey (yeni binalar + eski binalar) ve G\u00fcney, ger\u00e7ek konumlar\u0131yla.\r\n\r\n"
            L"Kuzey: K\u00fct\u00fcphane, B, C, K Blok, Yemekhane + Monti Kafe, yer alt\u0131 otopark; eski binalarda D (T\u0131p), E (\u0130lahiyat), H (M\u00fchendislik).\r\n"
            L"G\u00fcney: A Blok (Edebiyat), B Blok (\u00c2\u015f\u0131k Pa\u015fa salonu), hal\u0131 saha, tenis, basketbol, a\u00e7\u0131k otopark.\r\n\r\n"
            L"Tahmin olanlar: k\u00fct\u00fcphane salonlar\u0131ndaki masa say\u0131lar\u0131, yemekhane / kafe / otopark kapasiteleri, "
            L"D, E, H bloklar\u0131n\u0131n eski binalar aras\u0131ndaki yeri. Derslik say\u0131lar\u0131 0.\r\n\r\n"
            L"Yap\u0131lacaklar:\r\n1) Tahmini say\u0131lar\u0131 sa\u011fdaki tabloda d\u00fczelt\r\n"
            L"2) Yanl\u0131\u015f yerdeki bir blo\u011fu s\u00fcr\u00fckleyip do\u011fru binaya b\u0131rak\r\n3) Kaydet",
            L"\u0130M\u00dc \u015fablonu", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    // -----------------------------------------------------------------
    //  Kaydet / kapat
    // -----------------------------------------------------------------
    void CampusSetupForm::OnSave(Object^ sender, EventArgs^ e)
    {
        StoreSpaces();
        CampusConfig^ c = Cfg(config);
        c->Institution = CampusConfig::Clean(txtInstitution->Text);
        c->Campus = CampusConfig::Clean(txtCampus->Text);
        if (c->CountOf(PointKind::Building) == 0)
        {
            MessageBox::Show(this, L"Kaydetmeden \u00f6nce en az bir bina ekle.", L"Kamp\u00fcs Kurulumu", MessageBoxButtons::OK, MessageBoxIcon::Information);
            return;
        }
        List<String^>^ lost = c->UnreachableBuildings();
        if (lost->Count > 0)
        {
            String^ msg = L"\u015eu yerlere giden yol yok, rota \u00e7izilemez:\r\n" + String::Join(L", ", lost->ToArray()) +
                L"\r\n\r\nYine de kaydedilsin mi?";
            if (MessageBox::Show(this, msg, L"Kamp\u00fcs Kurulumu", MessageBoxButtons::YesNo, MessageBoxIcon::Warning) !=
                System::Windows::Forms::DialogResult::Yes)
                return;
        }
        try
        {
            c->Save();
        }
        catch (Exception^ ex)
        {
            MessageBox::Show(this, L"Kaydedilemedi: " + ex->Message, L"Kamp\u00fcs Kurulumu", MessageBoxButtons::OK, MessageBoxIcon::Error);
            return;
        }
        if (chkDemoData->Checked) AccountRules::SetSetting(L"demoMode", L"1");
        else AccountRules::SetSetting(L"demoMode", L"0");
        Saved = true;
        dirty = false;
        this->DialogResult = System::Windows::Forms::DialogResult::OK;
        Close();
    }

    void CampusSetupForm::OnCloseClick(Object^ sender, EventArgs^ e)
    {
        Close();
    }

    void CampusSetupForm::OnFormClosingCheck(Object^ sender, FormClosingEventArgs^ e)
    {
        if (!dirty || Saved) return;
        if (MessageBox::Show(this, L"Kaydedilmemi\u015f de\u011fi\u015fiklikler var. Kaydetmeden \u00e7\u0131k\u0131ls\u0131n m\u0131?", L"Kamp\u00fcs Kurulumu",
            MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes)
            e->Cancel = true;
    }
}
