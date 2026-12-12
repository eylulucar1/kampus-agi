#pragma once

namespace CampusReservationNetwork {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	// Kampus Kurulumu: okul kendi kampus planini, binalarini, yollarini ve
	// masa / oda sayilarini buradan girer (Yonetim panelindeki dugmeyle acilir).
	// Calisma ani kodu CampusSetupForm.cpp dosyasindadir.
	public ref class CampusSetupForm : public System::Windows::Forms::Form
	{
	public:
		CampusSetupForm(void)
		{
			InitializeComponent();
			SetupEditor();
		}

		// Kaydet ile kapatildiysa true
		bool Saved;

	protected:
		~CampusSetupForm()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::Windows::Forms::Panel^  panelCanvasHost;
		System::Windows::Forms::Panel^  panelProps;
		System::Windows::Forms::Panel^  panelTools;
		System::Windows::Forms::Panel^  panelBottom;
		System::Windows::Forms::Panel^  panelTop;
		System::Windows::Forms::Label^  lblSetupTitle;
		System::Windows::Forms::Label^  lblInstitution;
		System::Windows::Forms::TextBox^  txtInstitution;
		System::Windows::Forms::Label^  lblCampus;
		System::Windows::Forms::TextBox^  txtCampus;
		System::Windows::Forms::Button^  btnTemplateDemo;
		System::Windows::Forms::Button^  btnTemplateImu;
		System::Windows::Forms::CheckBox^  chkDemoData;
		System::Windows::Forms::Label^  lblSummary;
		System::Windows::Forms::Button^  btnSave;
		System::Windows::Forms::Button^  btnClose;
		System::Windows::Forms::Label^  lblStep1;
		System::Windows::Forms::Button^  btnLoadImage;
		System::Windows::Forms::Button^  btnClearImage;
		System::Windows::Forms::Label^  lblStep2;
		System::Windows::Forms::RadioButton^  rdoToolSelect;
		System::Windows::Forms::RadioButton^  rdoToolBuilding;
		System::Windows::Forms::RadioButton^  rdoToolGate;
		System::Windows::Forms::RadioButton^  rdoToolLocker;
		System::Windows::Forms::Label^  lblStep3;
		System::Windows::Forms::RadioButton^  rdoToolRoad;
		System::Windows::Forms::RadioButton^  rdoToolStairs;
		System::Windows::Forms::RadioButton^  rdoToolDelete;
		System::Windows::Forms::Label^  lblStep4;
		System::Windows::Forms::RadioButton^  rdoToolScale;
		System::Windows::Forms::Label^  lblScale;
		System::Windows::Forms::Label^  lblToolHint;
		System::Windows::Forms::Label^  lblPropsTitle;
		System::Windows::Forms::Label^  lblName;
		System::Windows::Forms::TextBox^  txtName;
		System::Windows::Forms::Label^  lblCategory;
		System::Windows::Forms::ComboBox^  cmbCategory;
		System::Windows::Forms::Label^  lblSpaces;
		System::Windows::Forms::Label^  lblSpacesHint;
		System::Windows::Forms::DataGridView^  dgvSpaces;
		Control^ editorCanvas;   // calisma aninda CampusEditorCanvas olur
		Object^ config;          // calisma aninda CampusConfig olur
		Object^ shownPoint;      // alan tablosunda gosterilen bina
		bool loadingProps;
		bool dirty;

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
            this->panelCanvasHost = (gcnew System::Windows::Forms::Panel());
            this->panelProps = (gcnew System::Windows::Forms::Panel());
            this->panelTools = (gcnew System::Windows::Forms::Panel());
            this->panelBottom = (gcnew System::Windows::Forms::Panel());
            this->panelTop = (gcnew System::Windows::Forms::Panel());
            this->lblSetupTitle = (gcnew System::Windows::Forms::Label());
            this->lblInstitution = (gcnew System::Windows::Forms::Label());
            this->txtInstitution = (gcnew System::Windows::Forms::TextBox());
            this->lblCampus = (gcnew System::Windows::Forms::Label());
            this->txtCampus = (gcnew System::Windows::Forms::TextBox());
            this->btnTemplateDemo = (gcnew System::Windows::Forms::Button());
            this->btnTemplateImu = (gcnew System::Windows::Forms::Button());
            this->chkDemoData = (gcnew System::Windows::Forms::CheckBox());
            this->lblSummary = (gcnew System::Windows::Forms::Label());
            this->btnSave = (gcnew System::Windows::Forms::Button());
            this->btnClose = (gcnew System::Windows::Forms::Button());
            this->lblStep1 = (gcnew System::Windows::Forms::Label());
            this->btnLoadImage = (gcnew System::Windows::Forms::Button());
            this->btnClearImage = (gcnew System::Windows::Forms::Button());
            this->lblStep2 = (gcnew System::Windows::Forms::Label());
            this->rdoToolSelect = (gcnew System::Windows::Forms::RadioButton());
            this->rdoToolBuilding = (gcnew System::Windows::Forms::RadioButton());
            this->rdoToolGate = (gcnew System::Windows::Forms::RadioButton());
            this->rdoToolLocker = (gcnew System::Windows::Forms::RadioButton());
            this->lblStep3 = (gcnew System::Windows::Forms::Label());
            this->rdoToolRoad = (gcnew System::Windows::Forms::RadioButton());
            this->rdoToolStairs = (gcnew System::Windows::Forms::RadioButton());
            this->rdoToolDelete = (gcnew System::Windows::Forms::RadioButton());
            this->lblStep4 = (gcnew System::Windows::Forms::Label());
            this->rdoToolScale = (gcnew System::Windows::Forms::RadioButton());
            this->lblScale = (gcnew System::Windows::Forms::Label());
            this->lblToolHint = (gcnew System::Windows::Forms::Label());
            this->lblPropsTitle = (gcnew System::Windows::Forms::Label());
            this->lblName = (gcnew System::Windows::Forms::Label());
            this->txtName = (gcnew System::Windows::Forms::TextBox());
            this->lblCategory = (gcnew System::Windows::Forms::Label());
            this->cmbCategory = (gcnew System::Windows::Forms::ComboBox());
            this->lblSpaces = (gcnew System::Windows::Forms::Label());
            this->lblSpacesHint = (gcnew System::Windows::Forms::Label());
            this->dgvSpaces = (gcnew System::Windows::Forms::DataGridView());
            this->panelCanvasHost->SuspendLayout();
            this->panelProps->SuspendLayout();
            this->panelTools->SuspendLayout();
            this->panelBottom->SuspendLayout();
            this->panelTop->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvSpaces))->BeginInit();
            this->SuspendLayout();
            // 
            // panelCanvasHost
            // 
            this->panelCanvasHost->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(246)), static_cast<System::Int32>(static_cast<System::Byte>(244)),
                static_cast<System::Int32>(static_cast<System::Byte>(252)));
            this->panelCanvasHost->Dock = System::Windows::Forms::DockStyle::Fill;
            this->panelCanvasHost->Name = L"panelCanvasHost";
            this->panelCanvasHost->TabIndex = 0;
            // 
            // panelProps
            // 
            this->panelProps->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->panelProps->Controls->Add(this->lblPropsTitle);
            this->panelProps->Controls->Add(this->lblName);
            this->panelProps->Controls->Add(this->txtName);
            this->panelProps->Controls->Add(this->lblCategory);
            this->panelProps->Controls->Add(this->cmbCategory);
            this->panelProps->Controls->Add(this->lblSpaces);
            this->panelProps->Controls->Add(this->lblSpacesHint);
            this->panelProps->Controls->Add(this->dgvSpaces);
            this->panelProps->Dock = System::Windows::Forms::DockStyle::Right;
            this->panelProps->Name = L"panelProps";
            this->panelProps->Size = System::Drawing::Size(430, 708);
            this->panelProps->TabIndex = 1;
            // 
            // panelTools
            // 
            this->panelTools->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->panelTools->Controls->Add(this->lblStep1);
            this->panelTools->Controls->Add(this->btnLoadImage);
            this->panelTools->Controls->Add(this->btnClearImage);
            this->panelTools->Controls->Add(this->lblStep2);
            this->panelTools->Controls->Add(this->rdoToolSelect);
            this->panelTools->Controls->Add(this->rdoToolBuilding);
            this->panelTools->Controls->Add(this->rdoToolGate);
            this->panelTools->Controls->Add(this->rdoToolLocker);
            this->panelTools->Controls->Add(this->lblStep3);
            this->panelTools->Controls->Add(this->rdoToolRoad);
            this->panelTools->Controls->Add(this->rdoToolStairs);
            this->panelTools->Controls->Add(this->rdoToolDelete);
            this->panelTools->Controls->Add(this->lblStep4);
            this->panelTools->Controls->Add(this->rdoToolScale);
            this->panelTools->Controls->Add(this->lblScale);
            this->panelTools->Controls->Add(this->lblToolHint);
            this->panelTools->Dock = System::Windows::Forms::DockStyle::Left;
            this->panelTools->Name = L"panelTools";
            this->panelTools->Size = System::Drawing::Size(260, 708);
            this->panelTools->TabIndex = 2;
            // 
            // panelBottom
            // 
            this->panelBottom->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->panelBottom->Controls->Add(this->chkDemoData);
            this->panelBottom->Controls->Add(this->lblSummary);
            this->panelBottom->Controls->Add(this->btnSave);
            this->panelBottom->Controls->Add(this->btnClose);
            this->panelBottom->Dock = System::Windows::Forms::DockStyle::Bottom;
            this->panelBottom->Name = L"panelBottom";
            this->panelBottom->Size = System::Drawing::Size(1400, 72);
            this->panelBottom->TabIndex = 3;
            // 
            // panelTop
            // 
            this->panelTop->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->panelTop->Controls->Add(this->lblSetupTitle);
            this->panelTop->Controls->Add(this->lblInstitution);
            this->panelTop->Controls->Add(this->txtInstitution);
            this->panelTop->Controls->Add(this->lblCampus);
            this->panelTop->Controls->Add(this->txtCampus);
            this->panelTop->Controls->Add(this->btnTemplateDemo);
            this->panelTop->Controls->Add(this->btnTemplateImu);
            this->panelTop->Dock = System::Windows::Forms::DockStyle::Top;
            this->panelTop->Name = L"panelTop";
            this->panelTop->Size = System::Drawing::Size(1400, 80);
            this->panelTop->TabIndex = 4;
            // 
            // lblSetupTitle
            // 
            this->lblSetupTitle->AutoSize = true;
            this->lblSetupTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 16, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblSetupTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblSetupTitle->Location = System::Drawing::Point(24, 22);
            this->lblSetupTitle->Name = L"lblSetupTitle";
            this->lblSetupTitle->TabIndex = 5;
            this->lblSetupTitle->Text = L"Kampüs Kurulumu";
            // 
            // lblInstitution
            // 
            this->lblInstitution->AutoSize = true;
            this->lblInstitution->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblInstitution->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(100)), static_cast<System::Int32>(static_cast<System::Byte>(108)),
                static_cast<System::Int32>(static_cast<System::Byte>(140)));
            this->lblInstitution->Location = System::Drawing::Point(330, 10);
            this->lblInstitution->Name = L"lblInstitution";
            this->lblInstitution->TabIndex = 6;
            this->lblInstitution->Text = L"Kurum adı";
            // 
            // txtInstitution
            // 
            this->txtInstitution->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->txtInstitution->Location = System::Drawing::Point(330, 34);
            this->txtInstitution->Name = L"txtInstitution";
            this->txtInstitution->Size = System::Drawing::Size(360, 30);
            this->txtInstitution->TabIndex = 7;
            // 
            // lblCampus
            // 
            this->lblCampus->AutoSize = true;
            this->lblCampus->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblCampus->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(100)), static_cast<System::Int32>(static_cast<System::Byte>(108)),
                static_cast<System::Int32>(static_cast<System::Byte>(140)));
            this->lblCampus->Location = System::Drawing::Point(710, 10);
            this->lblCampus->Name = L"lblCampus";
            this->lblCampus->TabIndex = 8;
            this->lblCampus->Text = L"Kampüs";
            // 
            // txtCampus
            // 
            this->txtCampus->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->txtCampus->Location = System::Drawing::Point(710, 34);
            this->txtCampus->Name = L"txtCampus";
            this->txtCampus->Size = System::Drawing::Size(260, 30);
            this->txtCampus->TabIndex = 9;
            // 
            // btnTemplateDemo
            // 
            this->btnTemplateDemo->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
            this->btnTemplateDemo->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(238)), static_cast<System::Int32>(static_cast<System::Byte>(235)),
                static_cast<System::Int32>(static_cast<System::Byte>(250)));
            this->btnTemplateDemo->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnTemplateDemo->FlatAppearance->BorderSize = 0;
            this->btnTemplateDemo->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnTemplateDemo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnTemplateDemo->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->btnTemplateDemo->Location = System::Drawing::Point(1000, 22);
            this->btnTemplateDemo->Name = L"btnTemplateDemo";
            this->btnTemplateDemo->Size = System::Drawing::Size(180, 40);
            this->btnTemplateDemo->TabIndex = 10;
            this->btnTemplateDemo->Text = L"Örnek kampüsü aç";
            this->btnTemplateDemo->UseVisualStyleBackColor = false;
            // 
            // btnTemplateImu
            // 
            this->btnTemplateImu->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
            this->btnTemplateImu->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(238)), static_cast<System::Int32>(static_cast<System::Byte>(235)),
                static_cast<System::Int32>(static_cast<System::Byte>(250)));
            this->btnTemplateImu->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnTemplateImu->FlatAppearance->BorderSize = 0;
            this->btnTemplateImu->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnTemplateImu->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnTemplateImu->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->btnTemplateImu->Location = System::Drawing::Point(1196, 22);
            this->btnTemplateImu->Name = L"btnTemplateImu";
            this->btnTemplateImu->Size = System::Drawing::Size(180, 40);
            this->btnTemplateImu->TabIndex = 11;
            this->btnTemplateImu->Text = L"İMÜ şablonu";
            this->btnTemplateImu->UseVisualStyleBackColor = false;
            // 
            // chkDemoData
            // 
            this->chkDemoData->AutoSize = true;
            this->chkDemoData->Cursor = System::Windows::Forms::Cursors::Hand;
            this->chkDemoData->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->chkDemoData->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->chkDemoData->Location = System::Drawing::Point(24, 12);
            this->chkDemoData->Name = L"chkDemoData";
            this->chkDemoData->TabIndex = 12;
            this->chkDemoData->Text = L"Sunum için demo verisini kullan (okul verisi yerine)";
            this->chkDemoData->UseVisualStyleBackColor = true;
            // 
            // lblSummary
            // 
            this->lblSummary->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblSummary->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(100)), static_cast<System::Int32>(static_cast<System::Byte>(108)),
                static_cast<System::Int32>(static_cast<System::Byte>(140)));
            this->lblSummary->Location = System::Drawing::Point(24, 42);
            this->lblSummary->Name = L"lblSummary";
            this->lblSummary->Size = System::Drawing::Size(1000, 22);
            this->lblSummary->TabIndex = 13;
            this->lblSummary->Text = L"Henüz nokta yok.";
            // 
            // btnSave
            // 
            this->btnSave->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
            this->btnSave->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)), static_cast<System::Int32>(static_cast<System::Byte>(118)),
                static_cast<System::Int32>(static_cast<System::Byte>(108)));
            this->btnSave->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnSave->FlatAppearance->BorderSize = 0;
            this->btnSave->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnSave->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnSave->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnSave->Location = System::Drawing::Point(1110, 14);
            this->btnSave->Name = L"btnSave";
            this->btnSave->Size = System::Drawing::Size(130, 44);
            this->btnSave->TabIndex = 14;
            this->btnSave->Text = L"Kaydet";
            this->btnSave->UseVisualStyleBackColor = false;
            // 
            // btnClose
            // 
            this->btnClose->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
            this->btnClose->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(238)), static_cast<System::Int32>(static_cast<System::Byte>(235)),
                static_cast<System::Int32>(static_cast<System::Byte>(250)));
            this->btnClose->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnClose->FlatAppearance->BorderSize = 0;
            this->btnClose->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnClose->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnClose->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->btnClose->Location = System::Drawing::Point(1252, 14);
            this->btnClose->Name = L"btnClose";
            this->btnClose->Size = System::Drawing::Size(130, 44);
            this->btnClose->TabIndex = 15;
            this->btnClose->Text = L"Kapat";
            this->btnClose->UseVisualStyleBackColor = false;
            // 
            // lblStep1
            // 
            this->lblStep1->AutoSize = true;
            this->lblStep1->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblStep1->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblStep1->Location = System::Drawing::Point(20, 16);
            this->lblStep1->Name = L"lblStep1";
            this->lblStep1->TabIndex = 16;
            this->lblStep1->Text = L"1. Kampüs planı";
            // 
            // btnLoadImage
            // 
            this->btnLoadImage->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(108)), static_cast<System::Int32>(static_cast<System::Byte>(92)),
                static_cast<System::Int32>(static_cast<System::Byte>(196)));
            this->btnLoadImage->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnLoadImage->FlatAppearance->BorderSize = 0;
            this->btnLoadImage->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnLoadImage->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnLoadImage->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnLoadImage->Location = System::Drawing::Point(20, 44);
            this->btnLoadImage->Name = L"btnLoadImage";
            this->btnLoadImage->Size = System::Drawing::Size(220, 40);
            this->btnLoadImage->TabIndex = 17;
            this->btnLoadImage->Text = L"Plan resmi yükle";
            this->btnLoadImage->UseVisualStyleBackColor = false;
            // 
            // btnClearImage
            // 
            this->btnClearImage->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(238)), static_cast<System::Int32>(static_cast<System::Byte>(235)),
                static_cast<System::Int32>(static_cast<System::Byte>(250)));
            this->btnClearImage->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnClearImage->FlatAppearance->BorderSize = 0;
            this->btnClearImage->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnClearImage->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnClearImage->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->btnClearImage->Location = System::Drawing::Point(20, 90);
            this->btnClearImage->Name = L"btnClearImage";
            this->btnClearImage->Size = System::Drawing::Size(220, 34);
            this->btnClearImage->TabIndex = 18;
            this->btnClearImage->Text = L"Resmi kaldır";
            this->btnClearImage->UseVisualStyleBackColor = false;
            // 
            // lblStep2
            // 
            this->lblStep2->AutoSize = true;
            this->lblStep2->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblStep2->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblStep2->Location = System::Drawing::Point(20, 140);
            this->lblStep2->Name = L"lblStep2";
            this->lblStep2->TabIndex = 19;
            this->lblStep2->Text = L"2. Noktaları yerleştir";
            // 
            // rdoToolSelect
            // 
            this->rdoToolSelect->AutoSize = true;
            this->rdoToolSelect->Checked = true;
            this->rdoToolSelect->Cursor = System::Windows::Forms::Cursors::Hand;
            this->rdoToolSelect->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->rdoToolSelect->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->rdoToolSelect->Location = System::Drawing::Point(22, 168);
            this->rdoToolSelect->Name = L"rdoToolSelect";
            this->rdoToolSelect->TabIndex = 20;
            this->rdoToolSelect->Text = L"Seç / taşı";
            this->rdoToolSelect->UseVisualStyleBackColor = true;
            // 
            // rdoToolBuilding
            // 
            this->rdoToolBuilding->AutoSize = true;
            this->rdoToolBuilding->Cursor = System::Windows::Forms::Cursors::Hand;
            this->rdoToolBuilding->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->rdoToolBuilding->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->rdoToolBuilding->Location = System::Drawing::Point(22, 198);
            this->rdoToolBuilding->Name = L"rdoToolBuilding";
            this->rdoToolBuilding->TabIndex = 21;
            this->rdoToolBuilding->Text = L"Bina ekle";
            this->rdoToolBuilding->UseVisualStyleBackColor = true;
            // 
            // rdoToolGate
            // 
            this->rdoToolGate->AutoSize = true;
            this->rdoToolGate->Cursor = System::Windows::Forms::Cursors::Hand;
            this->rdoToolGate->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->rdoToolGate->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->rdoToolGate->Location = System::Drawing::Point(22, 228);
            this->rdoToolGate->Name = L"rdoToolGate";
            this->rdoToolGate->TabIndex = 22;
            this->rdoToolGate->Text = L"Giriş kapısı ekle";
            this->rdoToolGate->UseVisualStyleBackColor = true;
            // 
            // rdoToolLocker
            // 
            this->rdoToolLocker->AutoSize = true;
            this->rdoToolLocker->Cursor = System::Windows::Forms::Cursors::Hand;
            this->rdoToolLocker->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->rdoToolLocker->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->rdoToolLocker->Location = System::Drawing::Point(22, 258);
            this->rdoToolLocker->Name = L"rdoToolLocker";
            this->rdoToolLocker->TabIndex = 23;
            this->rdoToolLocker->Text = L"Takas dolabı ekle";
            this->rdoToolLocker->UseVisualStyleBackColor = true;
            // 
            // lblStep3
            // 
            this->lblStep3->AutoSize = true;
            this->lblStep3->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblStep3->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblStep3->Location = System::Drawing::Point(20, 298);
            this->lblStep3->Name = L"lblStep3";
            this->lblStep3->TabIndex = 24;
            this->lblStep3->Text = L"3. Yolları çiz";
            // 
            // rdoToolRoad
            // 
            this->rdoToolRoad->AutoSize = true;
            this->rdoToolRoad->Cursor = System::Windows::Forms::Cursors::Hand;
            this->rdoToolRoad->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->rdoToolRoad->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->rdoToolRoad->Location = System::Drawing::Point(22, 326);
            this->rdoToolRoad->Name = L"rdoToolRoad";
            this->rdoToolRoad->TabIndex = 25;
            this->rdoToolRoad->Text = L"Yol çiz";
            this->rdoToolRoad->UseVisualStyleBackColor = true;
            // 
            // rdoToolStairs
            // 
            this->rdoToolStairs->AutoSize = true;
            this->rdoToolStairs->Cursor = System::Windows::Forms::Cursors::Hand;
            this->rdoToolStairs->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->rdoToolStairs->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->rdoToolStairs->Location = System::Drawing::Point(22, 356);
            this->rdoToolStairs->Name = L"rdoToolStairs";
            this->rdoToolStairs->TabIndex = 26;
            this->rdoToolStairs->Text = L"Merdivenli yol çiz";
            this->rdoToolStairs->UseVisualStyleBackColor = true;
            // 
            // rdoToolDelete
            // 
            this->rdoToolDelete->AutoSize = true;
            this->rdoToolDelete->Cursor = System::Windows::Forms::Cursors::Hand;
            this->rdoToolDelete->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->rdoToolDelete->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->rdoToolDelete->Location = System::Drawing::Point(22, 386);
            this->rdoToolDelete->Name = L"rdoToolDelete";
            this->rdoToolDelete->TabIndex = 27;
            this->rdoToolDelete->Text = L"Sil";
            this->rdoToolDelete->UseVisualStyleBackColor = true;
            // 
            // lblStep4
            // 
            this->lblStep4->AutoSize = true;
            this->lblStep4->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblStep4->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblStep4->Location = System::Drawing::Point(20, 426);
            this->lblStep4->Name = L"lblStep4";
            this->lblStep4->TabIndex = 28;
            this->lblStep4->Text = L"4. Ölçek";
            // 
            // rdoToolScale
            // 
            this->rdoToolScale->AutoSize = true;
            this->rdoToolScale->Cursor = System::Windows::Forms::Cursors::Hand;
            this->rdoToolScale->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->rdoToolScale->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->rdoToolScale->Location = System::Drawing::Point(22, 454);
            this->rdoToolScale->Name = L"rdoToolScale";
            this->rdoToolScale->TabIndex = 29;
            this->rdoToolScale->Text = L"İki nokta seç, mesafeyi yaz";
            this->rdoToolScale->UseVisualStyleBackColor = true;
            // 
            // lblScale
            // 
            this->lblScale->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblScale->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(100)), static_cast<System::Int32>(static_cast<System::Byte>(108)),
                static_cast<System::Int32>(static_cast<System::Byte>(140)));
            this->lblScale->Location = System::Drawing::Point(20, 486);
            this->lblScale->Name = L"lblScale";
            this->lblScale->Size = System::Drawing::Size(220, 24);
            this->lblScale->TabIndex = 30;
            this->lblScale->Text = L"1 birim = 0,50 m";
            // 
            // lblToolHint
            // 
            this->lblToolHint->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblToolHint->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(100)), static_cast<System::Int32>(static_cast<System::Byte>(108)),
                static_cast<System::Int32>(static_cast<System::Byte>(140)));
            this->lblToolHint->Location = System::Drawing::Point(20, 524);
            this->lblToolHint->Name = L"lblToolHint";
            this->lblToolHint->Size = System::Drawing::Size(220, 200);
            this->lblToolHint->TabIndex = 31;
            this->lblToolHint->Text = L"Bir noktaya tıklayıp sürükleyerek taşıyabilirsin.";
            // 
            // lblPropsTitle
            // 
            this->lblPropsTitle->AutoSize = true;
            this->lblPropsTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblPropsTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblPropsTitle->Location = System::Drawing::Point(20, 16);
            this->lblPropsTitle->Name = L"lblPropsTitle";
            this->lblPropsTitle->TabIndex = 32;
            this->lblPropsTitle->Text = L"Seçili nokta";
            // 
            // lblName
            // 
            this->lblName->AutoSize = true;
            this->lblName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblName->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(100)), static_cast<System::Int32>(static_cast<System::Byte>(108)),
                static_cast<System::Int32>(static_cast<System::Byte>(140)));
            this->lblName->Location = System::Drawing::Point(20, 54);
            this->lblName->Name = L"lblName";
            this->lblName->TabIndex = 33;
            this->lblName->Text = L"Ad";
            // 
            // txtName
            // 
            this->txtName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->txtName->Location = System::Drawing::Point(20, 78);
            this->txtName->Name = L"txtName";
            this->txtName->Size = System::Drawing::Size(390, 30);
            this->txtName->TabIndex = 34;
            // 
            // lblCategory
            // 
            this->lblCategory->AutoSize = true;
            this->lblCategory->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblCategory->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(100)), static_cast<System::Int32>(static_cast<System::Byte>(108)),
                static_cast<System::Int32>(static_cast<System::Byte>(140)));
            this->lblCategory->Location = System::Drawing::Point(20, 120);
            this->lblCategory->Name = L"lblCategory";
            this->lblCategory->TabIndex = 35;
            this->lblCategory->Text = L"Bina türü";
            // 
            // cmbCategory
            // 
            this->cmbCategory->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cmbCategory->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->cmbCategory->FormattingEnabled = true;
            this->cmbCategory->Items->AddRange(gcnew cli::array< System::Object^  >(7) {
                L"Fakülte / derslik binası", L"Kütüphane", L"Yemekhane", L"Spor alanı", L"Otopark", L"Dolap binası", L"Diğer"
            });
            this->cmbCategory->Location = System::Drawing::Point(20, 144);
            this->cmbCategory->Name = L"cmbCategory";
            this->cmbCategory->Size = System::Drawing::Size(390, 31);
            this->cmbCategory->TabIndex = 36;
            // 
            // lblSpaces
            // 
            this->lblSpaces->AutoSize = true;
            this->lblSpaces->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblSpaces->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblSpaces->Location = System::Drawing::Point(20, 192);
            this->lblSpaces->Name = L"lblSpaces";
            this->lblSpaces->TabIndex = 37;
            this->lblSpaces->Text = L"Bu binadaki alanlar";
            // 
            // lblSpacesHint
            // 
            this->lblSpacesHint->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblSpacesHint->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(100)), static_cast<System::Int32>(static_cast<System::Byte>(108)),
                static_cast<System::Int32>(static_cast<System::Byte>(140)));
            this->lblSpacesHint->Location = System::Drawing::Point(20, 216);
            this->lblSpacesHint->Name = L"lblSpacesHint";
            this->lblSpacesHint->Size = System::Drawing::Size(390, 44);
            this->lblSpacesHint->TabIndex = 38;
            this->lblSpacesHint->Text = L"Her satır bir kat ve alan türü. Örnek: Kat 2 · Sessiz masa · 80 adet";
            // 
            // dgvSpaces
            // 
            this->dgvSpaces->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left | System::Windows::Forms::AnchorStyles::Right));
            this->dgvSpaces->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->dgvSpaces->Location = System::Drawing::Point(20, 264);
            this->dgvSpaces->Name = L"dgvSpaces";
            this->dgvSpaces->RowHeadersWidth = 51;
            this->dgvSpaces->Size = System::Drawing::Size(390, 430);
            this->dgvSpaces->TabIndex = 39;
            // 
            // CampusSetupForm
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(120, 120);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Dpi;
            this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(246)), static_cast<System::Int32>(static_cast<System::Byte>(244)),
                static_cast<System::Int32>(static_cast<System::Byte>(252)));
            this->ClientSize = System::Drawing::Size(1400, 860);
            this->Controls->Add(this->panelCanvasHost);
            this->Controls->Add(this->panelProps);
            this->Controls->Add(this->panelTools);
            this->Controls->Add(this->panelBottom);
            this->Controls->Add(this->panelTop);
            this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
            this->MinimumSize = System::Drawing::Size(1100, 700);
            this->Name = L"CampusSetupForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
            this->Text = L"Kampüs Kurulumu";
            this->panelCanvasHost->ResumeLayout(false);
            this->panelCanvasHost->PerformLayout();
            this->panelProps->ResumeLayout(false);
            this->panelProps->PerformLayout();
            this->panelTools->ResumeLayout(false);
            this->panelTools->PerformLayout();
            this->panelBottom->ResumeLayout(false);
            this->panelBottom->PerformLayout();
            this->panelTop->ResumeLayout(false);
            this->panelTop->PerformLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvSpaces))->EndInit();
            this->ResumeLayout(false);

		}
#pragma endregion

		// =====================================================
		//  Calisma ani kodu CampusSetupForm.cpp dosyasindadir.
		// =====================================================
		void SetupEditor();
		void LoadConfigToUi();
		void UpdateSummary();
		void UpdateProps();
		void StoreSpaces();
		void LoadSpaces();
		void UseImage(System::String^ fileName);
		void OnToolChanged(Object^ sender, EventArgs^ e);
		void OnSelectionChanged(Object^ sender, EventArgs^ e);
		void OnConfigChanged(Object^ sender, EventArgs^ e);
		void OnScaleMeasured(Object^ sender, EventArgs^ e);
		void OnNameChanged(Object^ sender, EventArgs^ e);
		void OnCategoryChanged(Object^ sender, EventArgs^ e);
		void OnGridCellEndEdit(Object^ sender, DataGridViewCellEventArgs^ e);
		void OnGridDirty(Object^ sender, EventArgs^ e);
		void OnGridDataError(Object^ sender, DataGridViewDataErrorEventArgs^ e);
		void OnGridRowsRemoved(Object^ sender, DataGridViewRowsRemovedEventArgs^ e);
		void OnGridDefaultValues(Object^ sender, DataGridViewRowEventArgs^ e);
		void OnLoadImage(Object^ sender, EventArgs^ e);
		void OnClearImage(Object^ sender, EventArgs^ e);
		void OnTemplateDemo(Object^ sender, EventArgs^ e);
		void OnTemplateImu(Object^ sender, EventArgs^ e);
		void OnSave(Object^ sender, EventArgs^ e);
		void OnCloseClick(Object^ sender, EventArgs^ e);
		void OnFormClosingCheck(Object^ sender, FormClosingEventArgs^ e);
	};
}
