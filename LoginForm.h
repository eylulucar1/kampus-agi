#pragma once
#include "UiTheme.h"

namespace CampusReservationNetwork {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// LoginForm için özet
	/// </summary>
	public ref class LoginForm : public System::Windows::Forms::Form
	{
	public:
		LoginForm(void)
		{
			InitializeComponent();
			SetupLoginUI();
		}

	protected:
		/// <summary>
		/// Kullanýlan tüm kaynaklarý temizleyin.
		/// </summary>
		~LoginForm()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::Panel^ panelLeft;
	protected:
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Panel^ panelRight;
	private: System::Windows::Forms::PictureBox^ picCampusHero;
	private: System::Windows::Forms::Label^ labelSlogan;
	private: System::Windows::Forms::LinkLabel^ lnkUniversitySetup;
	private: System::Windows::Forms::Panel^ panelAuth;
	private: System::Windows::Forms::Panel^ panelTabs;

	private: System::Windows::Forms::Button^ btnTabLogin;
	private: System::Windows::Forms::Label^ lblPassword;

	private: System::Windows::Forms::Label^ lblFullName;
	private: System::Windows::Forms::TextBox^ txtFullName;
	private: System::Windows::Forms::TextBox^ txtEmail;
	private: System::Windows::Forms::Label^ lblRoleHint;
	private: System::Windows::Forms::Label^ lblEmail;
	private: System::Windows::Forms::LinkLabel^ lnkForgot;
	private: System::Windows::Forms::Button^ btnAuthSubmit;
	private: System::Windows::Forms::TextBox^ txtPassword;
	private: System::Windows::Forms::Button^ btnTabRegister;

	private:
		/// <summary>
		/// Gerekli tasarýmcý deðiþkeni.
		/// </summary>
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Tasarýmcý desteði için gerekli metot - bu metodun
		/// içeriðini kod düzenleyici ile deðiþtirmeyin.
		/// </summary>
		void InitializeComponent(void)
		{
			this->panelLeft = (gcnew System::Windows::Forms::Panel());
			this->picCampusHero = (gcnew System::Windows::Forms::PictureBox());
			this->labelSlogan = (gcnew System::Windows::Forms::Label());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->panelRight = (gcnew System::Windows::Forms::Panel());
			this->lnkUniversitySetup = (gcnew System::Windows::Forms::LinkLabel());
			this->panelAuth = (gcnew System::Windows::Forms::Panel());
			this->lnkForgot = (gcnew System::Windows::Forms::LinkLabel());
			this->lblPassword = (gcnew System::Windows::Forms::Label());
			this->txtEmail = (gcnew System::Windows::Forms::TextBox());
			this->txtFullName = (gcnew System::Windows::Forms::TextBox());
			this->lblFullName = (gcnew System::Windows::Forms::Label());
			this->txtPassword = (gcnew System::Windows::Forms::TextBox());
			this->lblEmail = (gcnew System::Windows::Forms::Label());
			this->btnAuthSubmit = (gcnew System::Windows::Forms::Button());
			this->lblRoleHint = (gcnew System::Windows::Forms::Label());
			this->panelTabs = (gcnew System::Windows::Forms::Panel());
			this->btnTabRegister = (gcnew System::Windows::Forms::Button());
			this->btnTabLogin = (gcnew System::Windows::Forms::Button());
			this->panelLeft->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picCampusHero))->BeginInit();
			this->panelRight->SuspendLayout();
			this->panelAuth->SuspendLayout();
			this->panelTabs->SuspendLayout();
			this->SuspendLayout();
			// 
			// panelLeft
			// 
			this->panelLeft->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(237)), static_cast<System::Int32>(static_cast<System::Byte>(233)),
				static_cast<System::Int32>(static_cast<System::Byte>(254)));
			this->panelLeft->Controls->Add(this->picCampusHero);
			this->panelLeft->Controls->Add(this->labelSlogan);
			this->panelLeft->Controls->Add(this->label1);
			this->panelLeft->Dock = System::Windows::Forms::DockStyle::Left;
			this->panelLeft->Location = System::Drawing::Point(0, 0);
			this->panelLeft->Name = L"panelLeft";
			this->panelLeft->Size = System::Drawing::Size(440, 573);
			this->panelLeft->TabIndex = 0;
			// 
			// picCampusHero
			// 
			this->picCampusHero->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->picCampusHero->Location = System::Drawing::Point(0, 333);
			this->picCampusHero->Name = L"picCampusHero";
			this->picCampusHero->Size = System::Drawing::Size(440, 240);
			this->picCampusHero->TabIndex = 2;
			this->picCampusHero->TabStop = false;
			// 
			// labelSlogan
			// 
			this->labelSlogan->Font = (gcnew System::Drawing::Font(L"Segoe UI", 20, System::Drawing::FontStyle::Bold));
			this->labelSlogan->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
				static_cast<System::Int32>(static_cast<System::Byte>(71)));
			this->labelSlogan->Location = System::Drawing::Point(40, 100);
			this->labelSlogan->Name = L"labelSlogan";
			this->labelSlogan->Size = System::Drawing::Size(360, 130);
			this->labelSlogan->TabIndex = 1;
			this->labelSlogan->Text = L"Kampüs yaþamýný tek dokunuþla kolaylaþtýr";
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold));
			this->label1->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)), static_cast<System::Int32>(static_cast<System::Byte>(118)),
				static_cast<System::Int32>(static_cast<System::Byte>(108)));
			this->label1->Location = System::Drawing::Point(40, 40);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(187, 41);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Kampüs Aðý";
			this->label1->Click += gcnew System::EventHandler(this, &LoginForm::label1_Click);
			// 
			// panelRight
			// 
			this->panelRight->Controls->Add(this->lnkUniversitySetup);
			this->panelRight->Controls->Add(this->panelAuth);
			this->panelRight->Dock = System::Windows::Forms::DockStyle::Fill;
			this->panelRight->Location = System::Drawing::Point(440, 0);
			this->panelRight->Name = L"panelRight";
			this->panelRight->Size = System::Drawing::Size(542, 573);
			this->panelRight->TabIndex = 1;
			this->panelRight->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &LoginForm::panelRight_Paint);
			// 
			// lnkUniversitySetup
			// 
			this->lnkUniversitySetup->AutoSize = false;
			this->lnkUniversitySetup->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			this->lnkUniversitySetup->LinkColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(107)),
				static_cast<System::Int32>(static_cast<System::Byte>(114)), static_cast<System::Int32>(static_cast<System::Byte>(128)));
			this->lnkUniversitySetup->Location = System::Drawing::Point(95, 470);
			this->lnkUniversitySetup->Name = L"lnkUniversitySetup";
			this->lnkUniversitySetup->Size = System::Drawing::Size(380, 24);
			this->lnkUniversitySetup->TabIndex = 1;
			this->lnkUniversitySetup->TabStop = true;
			this->lnkUniversitySetup->Text = L"Üniversite / Kurum Ayarlarý (Rektörlük)";
			this->lnkUniversitySetup->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// panelAuth
			// 
			this->panelAuth->Controls->Add(this->lnkForgot);
			this->panelAuth->Controls->Add(this->lblPassword);
			this->panelAuth->Controls->Add(this->txtEmail);
			this->panelAuth->Controls->Add(this->txtFullName);
			this->panelAuth->Controls->Add(this->lblFullName);
			this->panelAuth->Controls->Add(this->txtPassword);
			this->panelAuth->Controls->Add(this->lblEmail);
			this->panelAuth->Controls->Add(this->btnAuthSubmit);
			this->panelAuth->Controls->Add(this->lblRoleHint);
			this->panelAuth->Controls->Add(this->panelTabs);
			this->panelAuth->Location = System::Drawing::Point(95, 79);
			this->panelAuth->Name = L"panelAuth";
			this->panelAuth->Size = System::Drawing::Size(380, 385);
			this->panelAuth->TabIndex = 0;
			// 
			// lnkForgot
			// 
			this->lnkForgot->LinkColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(124)), static_cast<System::Int32>(static_cast<System::Byte>(107)),
				static_cast<System::Int32>(static_cast<System::Byte>(232)));
			this->lnkForgot->Location = System::Drawing::Point(0, 350);
			this->lnkForgot->Name = L"lnkForgot";
			this->lnkForgot->Size = System::Drawing::Size(380, 24);
			this->lnkForgot->TabIndex = 7;
			this->lnkForgot->TabStop = true;
			this->lnkForgot->Text = L"Þifreni mi unuttun\?";
			this->lnkForgot->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// lblPassword
			// 
			this->lblPassword->AutoSize = true;
			this->lblPassword->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Bold));
			this->lblPassword->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
				static_cast<System::Int32>(static_cast<System::Byte>(71)));
			this->lblPassword->Location = System::Drawing::Point(0, 218);
			this->lblPassword->Name = L"lblPassword";
			this->lblPassword->Size = System::Drawing::Size(41, 20);
			this->lblPassword->TabIndex = 4;
			this->lblPassword->Text = L"Þifre";
			this->lblPassword->Click += gcnew System::EventHandler(this, &LoginForm::label2_Click);
			// 
			// txtEmail
			// 
			this->txtEmail->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtEmail->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
			this->txtEmail->Location = System::Drawing::Point(0, 90);
			this->txtEmail->Name = L"txtEmail";
			this->txtEmail->Size = System::Drawing::Size(380, 32);
			this->txtEmail->TabIndex = 3;
			// 
			// txtFullName
			// 
			this->txtFullName->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtFullName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
			this->txtFullName->Location = System::Drawing::Point(0, 178);
			this->txtFullName->Name = L"txtFullName";
			this->txtFullName->Size = System::Drawing::Size(380, 32);
			this->txtFullName->TabIndex = 2;
			// 
			// lblFullName
			// 
			this->lblFullName->AutoSize = true;
			this->lblFullName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Bold));
			this->lblFullName->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
				static_cast<System::Int32>(static_cast<System::Byte>(71)));
			this->lblFullName->Location = System::Drawing::Point(0, 156);
			this->lblFullName->Name = L"lblFullName";
			this->lblFullName->Size = System::Drawing::Size(75, 20);
			this->lblFullName->TabIndex = 3;
			this->lblFullName->Text = L"Ad Soyad";
			this->lblFullName->Visible = false;
			// 
			// txtPassword
			// 
			this->txtPassword->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->txtPassword->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11));
			this->txtPassword->Location = System::Drawing::Point(0, 240);
			this->txtPassword->Name = L"txtPassword";
			this->txtPassword->Size = System::Drawing::Size(380, 32);
			this->txtPassword->TabIndex = 5;
			this->txtPassword->UseSystemPasswordChar = true;
			// 
			// lblEmail
			// 
			this->lblEmail->AutoSize = true;
			this->lblEmail->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Bold));
			this->lblEmail->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
				static_cast<System::Int32>(static_cast<System::Byte>(71)));
			this->lblEmail->Location = System::Drawing::Point(0, 68);
			this->lblEmail->Name = L"lblEmail";
			this->lblEmail->Size = System::Drawing::Size(219, 20);
			this->lblEmail->TabIndex = 1;
			this->lblEmail->Text = L"Okul numarasý veya e-posta";
			// 
			// btnAuthSubmit
			// 
			this->btnAuthSubmit->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)), static_cast<System::Int32>(static_cast<System::Byte>(118)),
				static_cast<System::Int32>(static_cast<System::Byte>(108)));
			this->btnAuthSubmit->FlatAppearance->BorderSize = 0;
			this->btnAuthSubmit->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnAuthSubmit->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold));
			this->btnAuthSubmit->ForeColor = System::Drawing::Color::White;
			this->btnAuthSubmit->Location = System::Drawing::Point(0, 290);
			this->btnAuthSubmit->Name = L"btnAuthSubmit";
			this->btnAuthSubmit->Size = System::Drawing::Size(380, 46);
			this->btnAuthSubmit->TabIndex = 6;
			this->btnAuthSubmit->Text = L"Giriþ Yap";
			this->btnAuthSubmit->UseVisualStyleBackColor = false;
			// 
			// lblRoleHint
			// 
			this->lblRoleHint->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9));
			this->lblRoleHint->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(107)), static_cast<System::Int32>(static_cast<System::Byte>(114)),
				static_cast<System::Int32>(static_cast<System::Byte>(128)));
			this->lblRoleHint->Location = System::Drawing::Point(0, 122);
			this->lblRoleHint->Name = L"lblRoleHint";
			this->lblRoleHint->Size = System::Drawing::Size(380, 20);
			this->lblRoleHint->TabIndex = 2;
			this->lblRoleHint->Text = L"Okul no ya da @ismu.edu.tr: tam eriþim · diðer: misafir";
			// 
			// panelTabs
			// 
			this->panelTabs->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(237)), static_cast<System::Int32>(static_cast<System::Byte>(233)),
				static_cast<System::Int32>(static_cast<System::Byte>(254)));
			this->panelTabs->Controls->Add(this->btnTabRegister);
			this->panelTabs->Controls->Add(this->btnTabLogin);
			this->panelTabs->Location = System::Drawing::Point(0, 0);
			this->panelTabs->Name = L"panelTabs";
			this->panelTabs->Size = System::Drawing::Size(380, 46);
			this->panelTabs->TabIndex = 0;
			// 
			// btnTabRegister
			// 
			this->btnTabRegister->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(237)), static_cast<System::Int32>(static_cast<System::Byte>(233)),
				static_cast<System::Int32>(static_cast<System::Byte>(254)));
			this->btnTabRegister->FlatAppearance->BorderSize = 0;
			this->btnTabRegister->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnTabRegister->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->btnTabRegister->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(107)), static_cast<System::Int32>(static_cast<System::Byte>(114)),
				static_cast<System::Int32>(static_cast<System::Byte>(128)));
			this->btnTabRegister->Location = System::Drawing::Point(192, 4);
			this->btnTabRegister->Name = L"btnTabRegister";
			this->btnTabRegister->Size = System::Drawing::Size(184, 38);
			this->btnTabRegister->TabIndex = 1;
			this->btnTabRegister->Text = L"Kayýt Ol";
			this->btnTabRegister->UseVisualStyleBackColor = false;
			this->btnTabRegister->Click += gcnew System::EventHandler(this, &LoginForm::btnTabRegister_Click);
			// 
			// btnTabLogin
			// 
			this->btnTabLogin->BackColor = System::Drawing::Color::White;
			this->btnTabLogin->FlatAppearance->BorderSize = 0;
			this->btnTabLogin->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->btnTabLogin->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold));
			this->btnTabLogin->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
				static_cast<System::Int32>(static_cast<System::Byte>(71)));
			this->btnTabLogin->Location = System::Drawing::Point(4, 4);
			this->btnTabLogin->Name = L"btnTabLogin";
			this->btnTabLogin->Size = System::Drawing::Size(184, 38);
			this->btnTabLogin->TabIndex = 0;
			this->btnTabLogin->Text = L"Giriþ Yap";
			this->btnTabLogin->UseVisualStyleBackColor = false;
			this->btnTabLogin->Click += gcnew System::EventHandler(this, &LoginForm::btnTabLogin_Click);
			// 
			// LoginForm
			// 
			this->AcceptButton = this->btnAuthSubmit;
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::None;
			this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(251)),
				static_cast<System::Int32>(static_cast<System::Byte>(244)));
			this->ClientSize = System::Drawing::Size(982, 573);
			this->Controls->Add(this->panelRight);
			this->Controls->Add(this->panelLeft);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->MinimizeBox = false;
			this->Name = L"LoginForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Kampüs Aðý - Giriþ";
			this->Load += gcnew System::EventHandler(this, &LoginForm::LoginForm_Load);
			this->panelLeft->ResumeLayout(false);
			this->panelLeft->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picCampusHero))->EndInit();
			this->panelRight->ResumeLayout(false);
			this->panelRight->PerformLayout();
			this->panelAuth->ResumeLayout(false);
			this->panelAuth->PerformLayout();
			this->panelTabs->ResumeLayout(false);
			this->ResumeLayout(false);

		}
#pragma endregion

	private:
		// ---------- Durum ----------
		bool isRegisterMode;   // true: Kayit Ol gorunumu
		int  shiftPx;          // Ad Soyad kapaninca alttakilerin kayacagi mesafe

	public:
		// ---------- Giris sonucu (main.cpp okur) ----------
		System::String^ ResultFullName;
		System::String^ ResultEmail;
		System::String^ ResultDepartment;
		bool ResultIsGuest;
		bool ResultIsAdmin;     // kurum yoneticisi: ana ekranda Yonetim paneli acilir

	private:
		// ---------- Giris / kayit olaylari (LoginForm.cpp) ----------
		void OnAuthSubmit(System::Object^ sender, System::EventArgs^ e);
		void OnEmailChanged(System::Object^ sender, System::EventArgs^ e);
		void OnForgotClicked(System::Object^ sender, System::Windows::Forms::LinkLabelLinkClickedEventArgs^ e);
		void OnUniversitySetupClicked(System::Object^ sender, System::Windows::Forms::LinkLabelLinkClickedEventArgs^ e);

		// ---------- Gorunum: tema, yuvarlak kutular, sifre gucu (LoginForm.cpp) ----------
		void MapDesignerColors();
		void SkinLogin();
		void SwitchMode(bool registerMode);
		void UpdateStrength();
		void OnPasswordTyped(System::Object^ sender, System::EventArgs^ e);
		System::Windows::Forms::Label^ lblStrength;
		System::Windows::Forms::Control^ infoPassword;

		// ---------- Kurulum (kurucudan 1 kez cagrilir) ----------
		void SetupLoginUI()
		{
			// Tasarimdaki canli renkler oldugu gibi kalir (UiTheme.h)
			MapDesignerColors();

			// Tasarim ekraninda Kayit Ol gorunumu acik duruyor
			isRegisterMode = true;
			shiftPx = lblPassword->Top - lblFullName->Top;

			// Yuvarlak koseler
			// (dugmeler artik kendileri puruzsuz yuvarlak ciziliyor: UiSkin.h)
			MakeRounded(panelTabs, 14);

			// Butonlarin ustunde el isareti
			btnTabLogin->Cursor = System::Windows::Forms::Cursors::Hand;
			btnTabRegister->Cursor = System::Windows::Forms::Cursors::Hand;
			btnAuthSubmit->Cursor = System::Windows::Forms::Cursors::Hand;

			// Olaylari bagla
			this->picCampusHero->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &LoginForm::picCampusHero_Paint);
			this->panelRight->Resize += gcnew System::EventHandler(this, &LoginForm::panelRight_Resize);

			// Giris / kayit mantigi (govdeler LoginForm.cpp icinde)
			this->btnAuthSubmit->Click += gcnew System::EventHandler(this, &LoginForm::OnAuthSubmit);
			this->txtEmail->TextChanged += gcnew System::EventHandler(this, &LoginForm::OnEmailChanged);
			this->lnkForgot->LinkClicked += gcnew System::Windows::Forms::LinkLabelLinkClickedEventHandler(this, &LoginForm::OnForgotClicked);
			this->lnkUniversitySetup->LinkClicked += gcnew System::Windows::Forms::LinkLabelLinkClickedEventHandler(this, &LoginForm::OnUniversitySetupClicked);
			this->AcceptButton = btnAuthSubmit;
			this->btnAuthSubmit->DialogResult = System::Windows::Forms::DialogResult::None;

			// Kurum ayarlari baglantisi: form kartinin tam ortasinda, ayni genislikte
			lnkUniversitySetup->AutoSize = false;
			lnkUniversitySetup->Size = System::Drawing::Size(panelAuth->Width, 24);
			lnkUniversitySetup->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;

			// Acilista "Giris Yap" gorunumu
			SetAuthMode(false);
			OnEmailChanged(nullptr, nullptr);

			// Yumusak gorunum: yuvarlak kutular, acilir listeler, sifre gucu, (i) bilgileri
			SkinLogin();
		}

		// ---------- Giris / Kayit gorunumu ----------
		void SetAuthMode(bool registerMode)
		{
			if (registerMode != isRegisterMode)
			{
				int dy = registerMode ? shiftPx : -shiftPx;
				lblPassword->Top += dy;
				txtPassword->Top += dy;
				btnAuthSubmit->Top += dy;
				lnkForgot->Top += dy;
				panelAuth->Height += dy;
				isRegisterMode = registerMode;
			}

			lblFullName->Visible = registerMode;
			txtFullName->Visible = registerMode;

			System::Drawing::Color white = System::Drawing::Color::White;
			System::Drawing::Color lavender = UiTheme::Argb(237, 233, 254);
			System::Drawing::Color navy = UiTheme::Argb(24, 39, 71);
			System::Drawing::Color grayText = UiTheme::Argb(107, 114, 128);

			if (registerMode)
			{
				btnTabLogin->BackColor = lavender;
				btnTabLogin->ForeColor = grayText;
				btnTabRegister->BackColor = white;
				btnTabRegister->ForeColor = navy;
				btnAuthSubmit->Text = L"Kayýt Ol";
			}
			else
			{
				btnTabLogin->BackColor = white;
				btnTabLogin->ForeColor = navy;
				btnTabRegister->BackColor = lavender;
				btnTabRegister->ForeColor = grayText;
				btnAuthSubmit->Text = L"Giriþ Yap";
			}

			CenterAuthPanel();
		}

		// Form karti + altindaki kurum baglantisi birlikte dikey ortalanir;
		// baglanti kartla ayni genislikte ve yazisi ortali (Kayit Ol'da da kaymaz)
		void CenterAuthPanel()
		{
			int gap = 12;
			int total = panelAuth->Height + gap + lnkUniversitySetup->Height;
			int top = (panelRight->Height - total) / 2;
			if (top < 8) top = 8;
			panelAuth->Left = (panelRight->Width - panelAuth->Width) / 2;
			panelAuth->Top = top;
			lnkUniversitySetup->Width = panelAuth->Width;
			lnkUniversitySetup->Left = panelAuth->Left;
			lnkUniversitySetup->Top = panelAuth->Bottom + gap;
		}

		System::Void panelRight_Resize(System::Object^ sender, System::EventArgs^ e)
		{
			CenterAuthPanel();
		}

		// ---------- Yuvarlak kose yardimcilari ----------
		System::Drawing::Drawing2D::GraphicsPath^ RoundedPath(System::Drawing::Rectangle r, int radius)
		{
			System::Drawing::Drawing2D::GraphicsPath^ p = gcnew System::Drawing::Drawing2D::GraphicsPath();
			int d = radius * 2;
			p->AddArc(r.X, r.Y, d, d, 180.0f, 90.0f);
			p->AddArc(r.Right - d, r.Y, d, d, 270.0f, 90.0f);
			p->AddArc(r.Right - d, r.Bottom - d, d, d, 0.0f, 90.0f);
			p->AddArc(r.X, r.Bottom - d, d, d, 90.0f, 90.0f);
			p->CloseFigure();
			return p;
		}

		void MakeRounded(System::Windows::Forms::Control^ c, int radius)
		{
			System::Drawing::Drawing2D::GraphicsPath^ p =
				RoundedPath(System::Drawing::Rectangle(0, 0, c->Width, c->Height), radius);
			c->Region = gcnew System::Drawing::Region(p);
			delete p;
		}

		void FillRound(System::Drawing::Graphics^ g, System::Drawing::Color col, int x, int y, int w, int h, int r)
		{
			System::Drawing::SolidBrush^ b = gcnew System::Drawing::SolidBrush(col);
			System::Drawing::Drawing2D::GraphicsPath^ p = RoundedPath(System::Drawing::Rectangle(x, y, w, h), r);
			g->FillPath(b, p);
			delete p;
			delete b;
		}

		void Building(System::Drawing::Graphics^ g, int x, int y, int w, int h,
			System::Drawing::Color bodyCol, System::Drawing::Color stripCol, System::String^ word)
		{
			FillRound(g, stripCol, x, y + 8, w, h, 12);   // koyu alt serit
			FillRound(g, bodyCol, x, y, w, h, 12);        // ana govde
			// Kutunun icinde kelime: Kesfet - Planla - Odaklan - Rahatla
			System::Drawing::Font^ f = gcnew System::Drawing::Font(L"Segoe UI Semibold", 12.5f);
			System::Windows::Forms::TextRenderer::DrawText(g, word, f, System::Drawing::Rectangle(x, y, w, h), UiTheme::TextOn(bodyCol),
				System::Windows::Forms::TextFormatFlags::HorizontalCenter | System::Windows::Forms::TextFormatFlags::VerticalCenter |
				System::Windows::Forms::TextFormatFlags::SingleLine);
			delete f;
		}

		// ---------- Sol alttaki kampus illustrasyonu ----------
		System::Void picCampusHero_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e)
		{
			System::Drawing::Graphics^ g = e->Graphics;
			g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;

			int W = picCampusHero->Width;
			int H = picCampusHero->Height;
			int cx = W / 2;

			// Nane yesili harita zemini (alttan tasiyor, boylece kesilmis gorunur)
			FillRound(g, UiTheme::Argb(188, 234, 213), 20, 24, W - 40, H + 40, 28);

			// Yollar (krem)
			System::Drawing::SolidBrush^ road = gcnew System::Drawing::SolidBrush(UiTheme::Argb(255, 251, 244));
			g->FillRectangle(road, cx - 11, 24, 22, H);       // dikey yol
			g->FillRectangle(road, 20, 114, W - 40, 22);      // yatay yol
			delete road;

			// Binalar: zumrut, mercan, sari, mor
			Building(g, cx - 176, 44, 142, 56, UiTheme::Argb(13, 118, 108), UiTheme::Argb(7, 76, 69), L"Ke\u015ffet");
			Building(g, cx + 34, 44, 142, 56, UiTheme::Argb(255, 134, 94), UiTheme::Argb(220, 106, 72), L"Planla");
			Building(g, cx - 176, 150, 142, 56, UiTheme::Argb(255, 211, 105), UiTheme::Argb(221, 176, 69), L"Odaklan");
			Building(g, cx + 34, 150, 142, 56, UiTheme::Argb(124, 107, 232), UiTheme::Argb(100, 87, 200), L"Rahatla");

			// Agaclar
			System::Drawing::SolidBrush^ tree = gcnew System::Drawing::SolidBrush(UiTheme::Argb(76, 175, 130));
			g->FillEllipse(tree, cx - 32, 50, 20, 20);
			g->FillEllipse(tree, cx + 11, 156, 20, 20);
			g->FillEllipse(tree, W - 40, 60, 16, 16);
			delete tree;
		}

		// ---------- Olay Isleyiciler (Events) ----------
	private: System::Void LoginForm_Load(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void label1_Click(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void label2_Click(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void btnTabLogin_Click(System::Object^ sender, System::EventArgs^ e) {
		SwitchMode(false);
	}
	private: System::Void btnTabRegister_Click(System::Object^ sender, System::EventArgs^ e) {
		SwitchMode(true);
	}
	private: System::Void panelRight_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
	}
	};
}