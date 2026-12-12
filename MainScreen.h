#pragma once

namespace CampusReservationNetwork {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class MainScreen : public System::Windows::Forms::Form
	{
	public:
		MainScreen(void)
		{
			InitializeComponent();
			ApplyStyle();
		}

		// Girisi yapan kullaniciyi ekrana uygular (main.cpp cagirir)
		void SetCurrentUser(System::String^ fullName, System::String^ email, System::String^ department, bool isGuest);

	protected:
		~MainScreen()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::Windows::Forms::TabControl^  tabMain;
		System::Windows::Forms::TabPage^  tabHome;
		System::Windows::Forms::Label^  lblGreeting;
		System::Windows::Forms::Panel^  dotLive;
		System::Windows::Forms::Label^  lblGreetingSub;
		System::Windows::Forms::Panel^  cardClassrooms;
		System::Windows::Forms::Panel^  stripClassrooms;
		System::Windows::Forms::Label^  lblClassroomsTitle;
		System::Windows::Forms::Label^  lblClassroomsSub;
		System::Windows::Forms::Label^  lblClassroomsValue;
		System::Windows::Forms::Panel^  ringClassrooms;
		System::Windows::Forms::Panel^  cardLibrary;
		System::Windows::Forms::Panel^  stripLibrary;
		System::Windows::Forms::Label^  lblLibraryTitle;
		System::Windows::Forms::Label^  lblLibrarySub;
		System::Windows::Forms::Label^  lblLibraryValue;
		System::Windows::Forms::Panel^  ringLibrary;
		System::Windows::Forms::Panel^  cardCafeteria;
		System::Windows::Forms::Panel^  stripCafeteria;
		System::Windows::Forms::Label^  lblCafeteriaTitle;
		System::Windows::Forms::Label^  lblCafeteriaSub;
		System::Windows::Forms::Label^  lblCafeteriaValue;
		System::Windows::Forms::Panel^  ringCafeteria;
		System::Windows::Forms::Panel^  cardSports;
		System::Windows::Forms::Panel^  stripSports;
		System::Windows::Forms::Label^  lblSportsTitle;
		System::Windows::Forms::Label^  lblSportsSub;
		System::Windows::Forms::Label^  lblSportsValue;
		System::Windows::Forms::Panel^  ringSports;
		System::Windows::Forms::Panel^  cardParking;
		System::Windows::Forms::Panel^  stripParking;
		System::Windows::Forms::Label^  lblParkingTitle;
		System::Windows::Forms::Label^  lblParkingSub;
		System::Windows::Forms::Label^  lblParkingValue;
		System::Windows::Forms::Panel^  ringParking;
		System::Windows::Forms::Panel^  cardLockers;
		System::Windows::Forms::Panel^  stripLockers;
		System::Windows::Forms::Label^  lblLockersTitle;
		System::Windows::Forms::Label^  lblLockersSub;
		System::Windows::Forms::Label^  lblLockersValue;
		System::Windows::Forms::Panel^  ringLockers;
		System::Windows::Forms::Panel^  panelUpcoming;
		System::Windows::Forms::Panel^  panelHomeRight;
		System::Windows::Forms::Panel^  cardActiveRes;
		System::Windows::Forms::Label^  lblResTitle;
		System::Windows::Forms::Label^  lblActiveResInfo;
		System::Windows::Forms::Label^  lblCheckIn;
		System::Windows::Forms::Button^  btnCheckInNow;
		System::Windows::Forms::Button^  btnCancelActive;
		System::Windows::Forms::TabPage^  tabMap;
		System::Windows::Forms::Panel^  panelCampusMap;
		System::Windows::Forms::Panel^  panelMapRight;
		System::Windows::Forms::Panel^  cardRoute;
		System::Windows::Forms::Label^  lblRouteTitle;
		System::Windows::Forms::Label^  lblRouteFrom;
		System::Windows::Forms::ComboBox^  cmbStartNode;
		System::Windows::Forms::Label^  lblRouteTo;
		System::Windows::Forms::ComboBox^  cmbEndNode;
		System::Windows::Forms::CheckBox^  chkAccessibleRoute;
		System::Windows::Forms::Label^  lblRouteResult;
		System::Windows::Forms::Panel^  cardNearest;
		System::Windows::Forms::Label^  lblNearestTitle;
		System::Windows::Forms::ComboBox^  cmbNearestType;
		System::Windows::Forms::Button^  btnFindNearest;
		System::Windows::Forms::Label^  lblNearestResult;
		System::Windows::Forms::Button^  btnFindRoute;
		System::Windows::Forms::TabPage^  tabBarter;
		System::Windows::Forms::Label^  lblBarterPageTitle;
		System::Windows::Forms::Label^  lblBarterPageInfo;
		System::Windows::Forms::Panel^  cardNewListing;
		System::Windows::Forms::Label^  lblNewListingTitle;
		System::Windows::Forms::Label^  lblOffer;
		System::Windows::Forms::TextBox^  txtOfferItem;
		System::Windows::Forms::Label^  lblWant;
		System::Windows::Forms::TextBox^  txtWantItem;
		System::Windows::Forms::CheckBox^  chkBarterRules;
		System::Windows::Forms::Button^  btnPublishListing;
		System::Windows::Forms::Panel^  cardCycle;
		System::Windows::Forms::Label^  lblCycleTitle;
		System::Windows::Forms::Label^  lblCycleStatus;
		System::Windows::Forms::Panel^  panelCycleViz;
		System::Windows::Forms::Panel^  panelSteps;
		System::Windows::Forms::Panel^  cardLocker;
		System::Windows::Forms::Label^  lblLockerTitle;
		System::Windows::Forms::Label^  lblLockerName;
		System::Windows::Forms::Label^  lblPinCaption;
		System::Windows::Forms::Label^  lblPin;
		System::Windows::Forms::Label^  lblDeadline;
		System::Windows::Forms::Button^  btnConfirmDrop;
		System::Windows::Forms::Button^  btnConfirmPickup;
		System::Windows::Forms::Panel^  cardMarket;
		System::Windows::Forms::Label^  lblMarketTitle;
		System::Windows::Forms::Label^  lblMarketSub;
		System::Windows::Forms::DataGridView^  dgvListings;
		System::Windows::Forms::DataGridViewTextBoxColumn^  colListOwner;
		System::Windows::Forms::DataGridViewTextBoxColumn^  colListGives;
		System::Windows::Forms::DataGridViewTextBoxColumn^  colListWants;
		System::Windows::Forms::Button^  btnReportListing;
		System::Windows::Forms::TabPage^  tabReservations;
		System::Windows::Forms::Label^  lblResPageTitle;
		System::Windows::Forms::Label^  lblResPageInfo;
		System::Windows::Forms::Panel^  cardNewRes;
		System::Windows::Forms::Label^  lblNewResTitle;
		System::Windows::Forms::Label^  lblResType;
		System::Windows::Forms::ComboBox^  cmbResType;
		System::Windows::Forms::Label^  lblResDate;
		System::Windows::Forms::DateTimePicker^  dtpResDate;
		System::Windows::Forms::Label^  lblResTime;
		System::Windows::Forms::ComboBox^  cmbResStart;
		System::Windows::Forms::ComboBox^  cmbResDuration;
		System::Windows::Forms::Label^  lblNoise;
		System::Windows::Forms::RadioButton^  rdoQuiet;
		System::Windows::Forms::RadioButton^  rdoWhisper;
		System::Windows::Forms::RadioButton^  rdoGroup;
		System::Windows::Forms::CheckBox^  chkResOutlet;
		System::Windows::Forms::CheckBox^  chkResWindow;
		System::Windows::Forms::Button^  btnFindSlots;
		System::Windows::Forms::Panel^  cardMyRes;
		System::Windows::Forms::Label^  lblMyResTitle;
		System::Windows::Forms::RadioButton^  rdoResUpcoming;
		System::Windows::Forms::RadioButton^  rdoResPast;
		System::Windows::Forms::DataGridView^  dgvMyReservations;
		System::Windows::Forms::DataGridViewTextBoxColumn^  colMyPlace;
		System::Windows::Forms::DataGridViewTextBoxColumn^  colMyDay;
		System::Windows::Forms::DataGridViewTextBoxColumn^  colMyTime;
		System::Windows::Forms::DataGridViewTextBoxColumn^  colMyStatus;
		System::Windows::Forms::Panel^  cardCheckIn;
		System::Windows::Forms::Label^  lblCheckInTitle;
		System::Windows::Forms::Label^  lblCheckInPlace;
		System::Windows::Forms::Panel^  panelQr;
		System::Windows::Forms::Label^  lblCheckInPinCaption;
		System::Windows::Forms::Label^  lblCheckInPinValue;
		System::Windows::Forms::Label^  lblCheckInCountdown;
		System::Windows::Forms::Button^  btnDoCheckIn;
		System::Windows::Forms::Button^  btnExtendRes;
		System::Windows::Forms::Button^  btnCancelSelected;
		System::Windows::Forms::Panel^  cardTrust;
		System::Windows::Forms::Label^  lblTrustTitle;
		System::Windows::Forms::Panel^  ringTrust;
		System::Windows::Forms::Label^  lblTrustRules;
		System::Windows::Forms::Panel^  cardWaitlist;
		System::Windows::Forms::Label^  lblWaitlistTitle;
		System::Windows::Forms::Label^  lblWaitlistItem;
		System::Windows::Forms::Label^  lblWaitlistPos;
		System::Windows::Forms::Button^  btnLeaveWaitlist;
		System::Windows::Forms::Panel^  cardGhost;
		System::Windows::Forms::Label^  lblGhostTitle;
		System::Windows::Forms::Label^  lblGhostInfo;
		System::Windows::Forms::TextBox^  txtGhostCode;
		System::Windows::Forms::Button^  btnReportGhost;
		System::Windows::Forms::TabPage^  tabDeveloper;
		System::Windows::Forms::Label^  lblDevTitle;
		System::Windows::Forms::Label^  lblDevInfo;
		System::Windows::Forms::Panel^  cardBigO;
		System::Windows::Forms::Label^  lblBigOTitle;
		System::Windows::Forms::DataGridView^  dgvBigO;
		System::Windows::Forms::DataGridViewTextBoxColumn^  colOp;
		System::Windows::Forms::DataGridViewTextBoxColumn^  colDs;
		System::Windows::Forms::DataGridViewTextBoxColumn^  colAvg;
		System::Windows::Forms::DataGridViewTextBoxColumn^  colWorst;
		System::Windows::Forms::DataGridViewTextBoxColumn^  colSpace;
		System::Windows::Forms::DataGridViewTextBoxColumn^  colMeasured;
		System::Windows::Forms::Panel^  cardRace;
		System::Windows::Forms::Label^  lblRaceTitle;
		System::Windows::Forms::ComboBox^  cmbRaceSize;
		System::Windows::Forms::ComboBox^  cmbRaceData;
		System::Windows::Forms::Button^  btnRunRace;
		System::Windows::Forms::Panel^  panelRaceChart;
		System::Windows::Forms::Panel^  cardDsDemo;
		System::Windows::Forms::Label^  lblDsDemoTitle;
		System::Windows::Forms::Button^  btnAvlTest;
		System::Windows::Forms::Button^  btnTrieTest;
		System::Windows::Forms::Button^  btnDijkstraTest;
		System::Windows::Forms::Label^  lblDsDemoResult;
		System::Windows::Forms::Panel^  cardAdmin;
		System::Windows::Forms::Label^  lblAdminTitle;
		System::Windows::Forms::Label^  lblDomain;
		System::Windows::Forms::TextBox^  txtDomain;
		System::Windows::Forms::Label^  lblCheckinLimit;
		System::Windows::Forms::NumericUpDown^  numCheckinLimit;
		System::Windows::Forms::Label^  lblPenalty;
		System::Windows::Forms::NumericUpDown^  numPenalty;
		System::Windows::Forms::Label^  lblMaxRes;
		System::Windows::Forms::NumericUpDown^  numMaxRes;
		System::Windows::Forms::Label^  lblCycleLimit;
		System::Windows::Forms::NumericUpDown^  numCycleLimit;
		System::Windows::Forms::CheckBox^  chkExamWeek;
		System::Windows::Forms::CheckBox^  chkGuestAccess;
		System::Windows::Forms::CheckBox^  chkShowStatusBar;
		System::Windows::Forms::Button^  btnSaveAdmin;
		System::Windows::Forms::Button^  btnCampusSetup;
		System::Windows::Forms::Label^  lblAdminSaved;
		System::Windows::Forms::Panel^  panelStatus;
		System::Windows::Forms::Label^  lblStatus;
		System::Windows::Forms::Panel^  panelTopNav;
		System::Windows::Forms::Label^  lblAppLogo;
		System::Windows::Forms::Button^  btnNavHome;
		System::Windows::Forms::Button^  btnNavMap;
		System::Windows::Forms::Button^  btnNavBarter;
		System::Windows::Forms::Button^  btnNavReservations;
		System::Windows::Forms::Panel^  panelNavRight;
		System::Windows::Forms::TextBox^  txtGlobalSearch;
		System::Windows::Forms::Button^  btnGlobalSearch;
		System::Windows::Forms::Button^  btnNotifications;
		System::Windows::Forms::PictureBox^  picTopAvatar;
		System::Windows::Forms::Label^  lblUserSummary;
		System::Windows::Forms::Label^  lblUserTrust;
		System::Collections::Generic::List<Button^>^ navButtons;   // MainScreen.cpp doldurur
		Control^ mapCanvas;                                        // calisma aninda MapCanvas olur

		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
            this->tabMain = (gcnew System::Windows::Forms::TabControl());
            this->tabHome = (gcnew System::Windows::Forms::TabPage());
            this->lblGreeting = (gcnew System::Windows::Forms::Label());
            this->dotLive = (gcnew System::Windows::Forms::Panel());
            this->lblGreetingSub = (gcnew System::Windows::Forms::Label());
            this->cardClassrooms = (gcnew System::Windows::Forms::Panel());
            this->stripClassrooms = (gcnew System::Windows::Forms::Panel());
            this->lblClassroomsTitle = (gcnew System::Windows::Forms::Label());
            this->lblClassroomsSub = (gcnew System::Windows::Forms::Label());
            this->lblClassroomsValue = (gcnew System::Windows::Forms::Label());
            this->ringClassrooms = (gcnew System::Windows::Forms::Panel());
            this->cardLibrary = (gcnew System::Windows::Forms::Panel());
            this->stripLibrary = (gcnew System::Windows::Forms::Panel());
            this->lblLibraryTitle = (gcnew System::Windows::Forms::Label());
            this->lblLibrarySub = (gcnew System::Windows::Forms::Label());
            this->lblLibraryValue = (gcnew System::Windows::Forms::Label());
            this->ringLibrary = (gcnew System::Windows::Forms::Panel());
            this->cardCafeteria = (gcnew System::Windows::Forms::Panel());
            this->stripCafeteria = (gcnew System::Windows::Forms::Panel());
            this->lblCafeteriaTitle = (gcnew System::Windows::Forms::Label());
            this->lblCafeteriaSub = (gcnew System::Windows::Forms::Label());
            this->lblCafeteriaValue = (gcnew System::Windows::Forms::Label());
            this->ringCafeteria = (gcnew System::Windows::Forms::Panel());
            this->cardSports = (gcnew System::Windows::Forms::Panel());
            this->stripSports = (gcnew System::Windows::Forms::Panel());
            this->lblSportsTitle = (gcnew System::Windows::Forms::Label());
            this->lblSportsSub = (gcnew System::Windows::Forms::Label());
            this->lblSportsValue = (gcnew System::Windows::Forms::Label());
            this->ringSports = (gcnew System::Windows::Forms::Panel());
            this->cardParking = (gcnew System::Windows::Forms::Panel());
            this->stripParking = (gcnew System::Windows::Forms::Panel());
            this->lblParkingTitle = (gcnew System::Windows::Forms::Label());
            this->lblParkingSub = (gcnew System::Windows::Forms::Label());
            this->lblParkingValue = (gcnew System::Windows::Forms::Label());
            this->ringParking = (gcnew System::Windows::Forms::Panel());
            this->cardLockers = (gcnew System::Windows::Forms::Panel());
            this->stripLockers = (gcnew System::Windows::Forms::Panel());
            this->lblLockersTitle = (gcnew System::Windows::Forms::Label());
            this->lblLockersSub = (gcnew System::Windows::Forms::Label());
            this->lblLockersValue = (gcnew System::Windows::Forms::Label());
            this->ringLockers = (gcnew System::Windows::Forms::Panel());
            this->panelUpcoming = (gcnew System::Windows::Forms::Panel());
            this->panelHomeRight = (gcnew System::Windows::Forms::Panel());
            this->cardActiveRes = (gcnew System::Windows::Forms::Panel());
            this->lblResTitle = (gcnew System::Windows::Forms::Label());
            this->lblActiveResInfo = (gcnew System::Windows::Forms::Label());
            this->lblCheckIn = (gcnew System::Windows::Forms::Label());
            this->btnCheckInNow = (gcnew System::Windows::Forms::Button());
            this->btnCancelActive = (gcnew System::Windows::Forms::Button());
            this->tabMap = (gcnew System::Windows::Forms::TabPage());
            this->panelCampusMap = (gcnew System::Windows::Forms::Panel());
            this->panelMapRight = (gcnew System::Windows::Forms::Panel());
            this->cardRoute = (gcnew System::Windows::Forms::Panel());
            this->lblRouteTitle = (gcnew System::Windows::Forms::Label());
            this->lblRouteFrom = (gcnew System::Windows::Forms::Label());
            this->cmbStartNode = (gcnew System::Windows::Forms::ComboBox());
            this->lblRouteTo = (gcnew System::Windows::Forms::Label());
            this->cmbEndNode = (gcnew System::Windows::Forms::ComboBox());
            this->chkAccessibleRoute = (gcnew System::Windows::Forms::CheckBox());
            this->lblRouteResult = (gcnew System::Windows::Forms::Label());
            this->cardNearest = (gcnew System::Windows::Forms::Panel());
            this->lblNearestTitle = (gcnew System::Windows::Forms::Label());
            this->cmbNearestType = (gcnew System::Windows::Forms::ComboBox());
            this->btnFindNearest = (gcnew System::Windows::Forms::Button());
            this->lblNearestResult = (gcnew System::Windows::Forms::Label());
            this->btnFindRoute = (gcnew System::Windows::Forms::Button());
            this->tabBarter = (gcnew System::Windows::Forms::TabPage());
            this->lblBarterPageTitle = (gcnew System::Windows::Forms::Label());
            this->lblBarterPageInfo = (gcnew System::Windows::Forms::Label());
            this->cardNewListing = (gcnew System::Windows::Forms::Panel());
            this->lblNewListingTitle = (gcnew System::Windows::Forms::Label());
            this->lblOffer = (gcnew System::Windows::Forms::Label());
            this->txtOfferItem = (gcnew System::Windows::Forms::TextBox());
            this->lblWant = (gcnew System::Windows::Forms::Label());
            this->txtWantItem = (gcnew System::Windows::Forms::TextBox());
            this->chkBarterRules = (gcnew System::Windows::Forms::CheckBox());
            this->btnPublishListing = (gcnew System::Windows::Forms::Button());
            this->cardCycle = (gcnew System::Windows::Forms::Panel());
            this->lblCycleTitle = (gcnew System::Windows::Forms::Label());
            this->lblCycleStatus = (gcnew System::Windows::Forms::Label());
            this->panelCycleViz = (gcnew System::Windows::Forms::Panel());
            this->panelSteps = (gcnew System::Windows::Forms::Panel());
            this->cardLocker = (gcnew System::Windows::Forms::Panel());
            this->lblLockerTitle = (gcnew System::Windows::Forms::Label());
            this->lblLockerName = (gcnew System::Windows::Forms::Label());
            this->lblPinCaption = (gcnew System::Windows::Forms::Label());
            this->lblPin = (gcnew System::Windows::Forms::Label());
            this->lblDeadline = (gcnew System::Windows::Forms::Label());
            this->btnConfirmDrop = (gcnew System::Windows::Forms::Button());
            this->btnConfirmPickup = (gcnew System::Windows::Forms::Button());
            this->cardMarket = (gcnew System::Windows::Forms::Panel());
            this->lblMarketTitle = (gcnew System::Windows::Forms::Label());
            this->lblMarketSub = (gcnew System::Windows::Forms::Label());
            this->dgvListings = (gcnew System::Windows::Forms::DataGridView());
            this->colListOwner = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colListGives = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colListWants = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->btnReportListing = (gcnew System::Windows::Forms::Button());
            this->tabReservations = (gcnew System::Windows::Forms::TabPage());
            this->lblResPageTitle = (gcnew System::Windows::Forms::Label());
            this->lblResPageInfo = (gcnew System::Windows::Forms::Label());
            this->cardNewRes = (gcnew System::Windows::Forms::Panel());
            this->lblNewResTitle = (gcnew System::Windows::Forms::Label());
            this->lblResType = (gcnew System::Windows::Forms::Label());
            this->cmbResType = (gcnew System::Windows::Forms::ComboBox());
            this->lblResDate = (gcnew System::Windows::Forms::Label());
            this->dtpResDate = (gcnew System::Windows::Forms::DateTimePicker());
            this->lblResTime = (gcnew System::Windows::Forms::Label());
            this->cmbResStart = (gcnew System::Windows::Forms::ComboBox());
            this->cmbResDuration = (gcnew System::Windows::Forms::ComboBox());
            this->lblNoise = (gcnew System::Windows::Forms::Label());
            this->rdoQuiet = (gcnew System::Windows::Forms::RadioButton());
            this->rdoWhisper = (gcnew System::Windows::Forms::RadioButton());
            this->rdoGroup = (gcnew System::Windows::Forms::RadioButton());
            this->chkResOutlet = (gcnew System::Windows::Forms::CheckBox());
            this->chkResWindow = (gcnew System::Windows::Forms::CheckBox());
            this->btnFindSlots = (gcnew System::Windows::Forms::Button());
            this->cardMyRes = (gcnew System::Windows::Forms::Panel());
            this->lblMyResTitle = (gcnew System::Windows::Forms::Label());
            this->rdoResUpcoming = (gcnew System::Windows::Forms::RadioButton());
            this->rdoResPast = (gcnew System::Windows::Forms::RadioButton());
            this->dgvMyReservations = (gcnew System::Windows::Forms::DataGridView());
            this->colMyPlace = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colMyDay = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colMyTime = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colMyStatus = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->cardCheckIn = (gcnew System::Windows::Forms::Panel());
            this->lblCheckInTitle = (gcnew System::Windows::Forms::Label());
            this->lblCheckInPlace = (gcnew System::Windows::Forms::Label());
            this->panelQr = (gcnew System::Windows::Forms::Panel());
            this->lblCheckInPinCaption = (gcnew System::Windows::Forms::Label());
            this->lblCheckInPinValue = (gcnew System::Windows::Forms::Label());
            this->lblCheckInCountdown = (gcnew System::Windows::Forms::Label());
            this->btnDoCheckIn = (gcnew System::Windows::Forms::Button());
            this->btnExtendRes = (gcnew System::Windows::Forms::Button());
            this->btnCancelSelected = (gcnew System::Windows::Forms::Button());
            this->cardTrust = (gcnew System::Windows::Forms::Panel());
            this->lblTrustTitle = (gcnew System::Windows::Forms::Label());
            this->ringTrust = (gcnew System::Windows::Forms::Panel());
            this->lblTrustRules = (gcnew System::Windows::Forms::Label());
            this->cardWaitlist = (gcnew System::Windows::Forms::Panel());
            this->lblWaitlistTitle = (gcnew System::Windows::Forms::Label());
            this->lblWaitlistItem = (gcnew System::Windows::Forms::Label());
            this->lblWaitlistPos = (gcnew System::Windows::Forms::Label());
            this->btnLeaveWaitlist = (gcnew System::Windows::Forms::Button());
            this->cardGhost = (gcnew System::Windows::Forms::Panel());
            this->lblGhostTitle = (gcnew System::Windows::Forms::Label());
            this->lblGhostInfo = (gcnew System::Windows::Forms::Label());
            this->txtGhostCode = (gcnew System::Windows::Forms::TextBox());
            this->btnReportGhost = (gcnew System::Windows::Forms::Button());
            this->tabDeveloper = (gcnew System::Windows::Forms::TabPage());
            this->lblDevTitle = (gcnew System::Windows::Forms::Label());
            this->lblDevInfo = (gcnew System::Windows::Forms::Label());
            this->cardBigO = (gcnew System::Windows::Forms::Panel());
            this->lblBigOTitle = (gcnew System::Windows::Forms::Label());
            this->dgvBigO = (gcnew System::Windows::Forms::DataGridView());
            this->colOp = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colDs = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colAvg = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colWorst = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colSpace = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colMeasured = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->cardRace = (gcnew System::Windows::Forms::Panel());
            this->lblRaceTitle = (gcnew System::Windows::Forms::Label());
            this->cmbRaceSize = (gcnew System::Windows::Forms::ComboBox());
            this->cmbRaceData = (gcnew System::Windows::Forms::ComboBox());
            this->btnRunRace = (gcnew System::Windows::Forms::Button());
            this->panelRaceChart = (gcnew System::Windows::Forms::Panel());
            this->cardDsDemo = (gcnew System::Windows::Forms::Panel());
            this->lblDsDemoTitle = (gcnew System::Windows::Forms::Label());
            this->btnAvlTest = (gcnew System::Windows::Forms::Button());
            this->btnTrieTest = (gcnew System::Windows::Forms::Button());
            this->btnDijkstraTest = (gcnew System::Windows::Forms::Button());
            this->lblDsDemoResult = (gcnew System::Windows::Forms::Label());
            this->cardAdmin = (gcnew System::Windows::Forms::Panel());
            this->lblAdminTitle = (gcnew System::Windows::Forms::Label());
            this->lblDomain = (gcnew System::Windows::Forms::Label());
            this->txtDomain = (gcnew System::Windows::Forms::TextBox());
            this->lblCheckinLimit = (gcnew System::Windows::Forms::Label());
            this->numCheckinLimit = (gcnew System::Windows::Forms::NumericUpDown());
            this->lblPenalty = (gcnew System::Windows::Forms::Label());
            this->numPenalty = (gcnew System::Windows::Forms::NumericUpDown());
            this->lblMaxRes = (gcnew System::Windows::Forms::Label());
            this->numMaxRes = (gcnew System::Windows::Forms::NumericUpDown());
            this->lblCycleLimit = (gcnew System::Windows::Forms::Label());
            this->numCycleLimit = (gcnew System::Windows::Forms::NumericUpDown());
            this->chkExamWeek = (gcnew System::Windows::Forms::CheckBox());
            this->chkGuestAccess = (gcnew System::Windows::Forms::CheckBox());
            this->chkShowStatusBar = (gcnew System::Windows::Forms::CheckBox());
            this->btnSaveAdmin = (gcnew System::Windows::Forms::Button());
            this->btnCampusSetup = (gcnew System::Windows::Forms::Button());
            this->lblAdminSaved = (gcnew System::Windows::Forms::Label());
            this->panelStatus = (gcnew System::Windows::Forms::Panel());
            this->lblStatus = (gcnew System::Windows::Forms::Label());
            this->panelTopNav = (gcnew System::Windows::Forms::Panel());
            this->lblAppLogo = (gcnew System::Windows::Forms::Label());
            this->btnNavHome = (gcnew System::Windows::Forms::Button());
            this->btnNavMap = (gcnew System::Windows::Forms::Button());
            this->btnNavBarter = (gcnew System::Windows::Forms::Button());
            this->btnNavReservations = (gcnew System::Windows::Forms::Button());
            this->panelNavRight = (gcnew System::Windows::Forms::Panel());
            this->txtGlobalSearch = (gcnew System::Windows::Forms::TextBox());
            this->btnGlobalSearch = (gcnew System::Windows::Forms::Button());
            this->btnNotifications = (gcnew System::Windows::Forms::Button());
            this->picTopAvatar = (gcnew System::Windows::Forms::PictureBox());
            this->lblUserSummary = (gcnew System::Windows::Forms::Label());
            this->lblUserTrust = (gcnew System::Windows::Forms::Label());
            this->tabMain->SuspendLayout();
            this->tabHome->SuspendLayout();
            this->cardClassrooms->SuspendLayout();
            this->cardLibrary->SuspendLayout();
            this->cardCafeteria->SuspendLayout();
            this->cardSports->SuspendLayout();
            this->cardParking->SuspendLayout();
            this->cardLockers->SuspendLayout();
            this->panelHomeRight->SuspendLayout();
            this->cardActiveRes->SuspendLayout();
            this->tabMap->SuspendLayout();
            this->panelMapRight->SuspendLayout();
            this->cardRoute->SuspendLayout();
            this->cardNearest->SuspendLayout();
            this->tabBarter->SuspendLayout();
            this->cardNewListing->SuspendLayout();
            this->cardCycle->SuspendLayout();
            this->cardLocker->SuspendLayout();
            this->cardMarket->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvListings))->BeginInit();
            this->tabReservations->SuspendLayout();
            this->cardNewRes->SuspendLayout();
            this->cardMyRes->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvMyReservations))->BeginInit();
            this->cardCheckIn->SuspendLayout();
            this->cardTrust->SuspendLayout();
            this->cardWaitlist->SuspendLayout();
            this->cardGhost->SuspendLayout();
            this->tabDeveloper->SuspendLayout();
            this->cardBigO->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvBigO))->BeginInit();
            this->cardRace->SuspendLayout();
            this->cardDsDemo->SuspendLayout();
            this->cardAdmin->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numCheckinLimit))->BeginInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numPenalty))->BeginInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numMaxRes))->BeginInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numCycleLimit))->BeginInit();
            this->panelStatus->SuspendLayout();
            this->panelTopNav->SuspendLayout();
            this->panelNavRight->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picTopAvatar))->BeginInit();
            this->SuspendLayout();
            // 
            // tabMain
            // 
            this->tabMain->Controls->Add(this->tabHome);
            this->tabMain->Controls->Add(this->tabMap);
            this->tabMain->Controls->Add(this->tabBarter);
            this->tabMain->Controls->Add(this->tabReservations);
            this->tabMain->Controls->Add(this->tabDeveloper);
            this->tabMain->Dock = System::Windows::Forms::DockStyle::Fill;
            this->tabMain->Location = System::Drawing::Point(0, 85);
            this->tabMain->Margin = System::Windows::Forms::Padding(4);
            this->tabMain->Name = L"tabMain";
            this->tabMain->SelectedIndex = 0;
            this->tabMain->Size = System::Drawing::Size(1500, 833);
            this->tabMain->TabIndex = 0;
            // 
            // tabHome
            // 
            this->tabHome->AutoScroll = true;
            this->tabHome->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(251)),
                static_cast<System::Int32>(static_cast<System::Byte>(244)));
            this->tabHome->Controls->Add(this->lblGreeting);
            this->tabHome->Controls->Add(this->dotLive);
            this->tabHome->Controls->Add(this->lblGreetingSub);
            this->tabHome->Controls->Add(this->cardClassrooms);
            this->tabHome->Controls->Add(this->cardLibrary);
            this->tabHome->Controls->Add(this->cardCafeteria);
            this->tabHome->Controls->Add(this->cardSports);
            this->tabHome->Controls->Add(this->cardParking);
            this->tabHome->Controls->Add(this->cardLockers);
            this->tabHome->Controls->Add(this->panelUpcoming);
            this->tabHome->Controls->Add(this->panelHomeRight);
            this->tabHome->Location = System::Drawing::Point(4, 32);
            this->tabHome->Margin = System::Windows::Forms::Padding(4);
            this->tabHome->Name = L"tabHome";
            this->tabHome->Size = System::Drawing::Size(1492, 797);
            this->tabHome->TabIndex = 0;
            this->tabHome->Text = L"Ana Sayfa";
            // 
            // lblGreeting
            // 
            this->lblGreeting->AutoSize = true;
            this->lblGreeting->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblGreeting->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblGreeting->Location = System::Drawing::Point(40, 20);
            this->lblGreeting->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblGreeting->Name = L"lblGreeting";
            this->lblGreeting->Size = System::Drawing::Size(685, 41);
            this->lblGreeting->TabIndex = 0;
            this->lblGreeting->Text = L"Merhaba Eylül, bugün nerede çalışmak istersin\?";
            // 
            // dotLive
            // 
            this->dotLive->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(251)),
                static_cast<System::Int32>(static_cast<System::Byte>(244)));
            this->dotLive->Location = System::Drawing::Point(42, 80);
            this->dotLive->Margin = System::Windows::Forms::Padding(4);
            this->dotLive->Name = L"dotLive";
            this->dotLive->Size = System::Drawing::Size(15, 15);
            this->dotLive->TabIndex = 1;
            // 
            // lblGreetingSub
            // 
            this->lblGreetingSub->AutoSize = true;
            this->lblGreetingSub->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblGreetingSub->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblGreetingSub->Location = System::Drawing::Point(62, 74);
            this->lblGreetingSub->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblGreetingSub->Name = L"lblGreetingSub";
            this->lblGreetingSub->Size = System::Drawing::Size(322, 20);
            this->lblGreetingSub->TabIndex = 2;
            this->lblGreetingSub->Text = L"Canlı · doluluk bilgisi her 5 saniyede güncellenir";
            // 
            // cardClassrooms
            // 
            this->cardClassrooms->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardClassrooms->Controls->Add(this->stripClassrooms);
            this->cardClassrooms->Controls->Add(this->lblClassroomsTitle);
            this->cardClassrooms->Controls->Add(this->lblClassroomsSub);
            this->cardClassrooms->Controls->Add(this->lblClassroomsValue);
            this->cardClassrooms->Controls->Add(this->ringClassrooms);
            this->cardClassrooms->Cursor = System::Windows::Forms::Cursors::Hand;
            this->cardClassrooms->Location = System::Drawing::Point(40, 115);
            this->cardClassrooms->Margin = System::Windows::Forms::Padding(4);
            this->cardClassrooms->Name = L"cardClassrooms";
            this->cardClassrooms->Size = System::Drawing::Size(319, 148);
            this->cardClassrooms->TabIndex = 3;
            this->cardClassrooms->Tag = L"card";
            // 
            // stripClassrooms
            // 
            this->stripClassrooms->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)), static_cast<System::Int32>(static_cast<System::Byte>(118)),
                static_cast<System::Int32>(static_cast<System::Byte>(108)));
            this->stripClassrooms->Dock = System::Windows::Forms::DockStyle::Top;
            this->stripClassrooms->Location = System::Drawing::Point(0, 0);
            this->stripClassrooms->Margin = System::Windows::Forms::Padding(4);
            this->stripClassrooms->Name = L"stripClassrooms";
            this->stripClassrooms->Size = System::Drawing::Size(319, 6);
            this->stripClassrooms->TabIndex = 0;
            // 
            // lblClassroomsTitle
            // 
            this->lblClassroomsTitle->AutoSize = true;
            this->lblClassroomsTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblClassroomsTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)),
                static_cast<System::Int32>(static_cast<System::Byte>(39)), static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblClassroomsTitle->Location = System::Drawing::Point(20, 22);
            this->lblClassroomsTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblClassroomsTitle->Name = L"lblClassroomsTitle";
            this->lblClassroomsTitle->Size = System::Drawing::Size(103, 28);
            this->lblClassroomsTitle->TabIndex = 1;
            this->lblClassroomsTitle->Text = L"Derslikler";
            // 
            // lblClassroomsSub
            // 
            this->lblClassroomsSub->AutoSize = true;
            this->lblClassroomsSub->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblClassroomsSub->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblClassroomsSub->Location = System::Drawing::Point(21, 55);
            this->lblClassroomsSub->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblClassroomsSub->Name = L"lblClassroomsSub";
            this->lblClassroomsSub->Size = System::Drawing::Size(84, 20);
            this->lblClassroomsSub->TabIndex = 2;
            this->lblClassroomsSub->Text = L"A, B, C blok";
            // 
            // lblClassroomsValue
            // 
            this->lblClassroomsValue->AutoSize = true;
            this->lblClassroomsValue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblClassroomsValue->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)),
                static_cast<System::Int32>(static_cast<System::Byte>(118)), static_cast<System::Int32>(static_cast<System::Byte>(108)));
            this->lblClassroomsValue->Location = System::Drawing::Point(20, 98);
            this->lblClassroomsValue->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblClassroomsValue->Name = L"lblClassroomsValue";
            this->lblClassroomsValue->Size = System::Drawing::Size(135, 25);
            this->lblClassroomsValue->TabIndex = 3;
            this->lblClassroomsValue->Text = L"12 boş derslik";
            // 
            // ringClassrooms
            // 
            this->ringClassrooms->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->ringClassrooms->Location = System::Drawing::Point(210, 28);
            this->ringClassrooms->Margin = System::Windows::Forms::Padding(4);
            this->ringClassrooms->Name = L"ringClassrooms";
            this->ringClassrooms->Size = System::Drawing::Size(98, 98);
            this->ringClassrooms->TabIndex = 4;
            // 
            // cardLibrary
            // 
            this->cardLibrary->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardLibrary->Controls->Add(this->stripLibrary);
            this->cardLibrary->Controls->Add(this->lblLibraryTitle);
            this->cardLibrary->Controls->Add(this->lblLibrarySub);
            this->cardLibrary->Controls->Add(this->lblLibraryValue);
            this->cardLibrary->Controls->Add(this->ringLibrary);
            this->cardLibrary->Cursor = System::Windows::Forms::Cursors::Hand;
            this->cardLibrary->Location = System::Drawing::Point(384, 115);
            this->cardLibrary->Margin = System::Windows::Forms::Padding(4);
            this->cardLibrary->Name = L"cardLibrary";
            this->cardLibrary->Size = System::Drawing::Size(319, 148);
            this->cardLibrary->TabIndex = 4;
            this->cardLibrary->Tag = L"card";
            // 
            // stripLibrary
            // 
            this->stripLibrary->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(124)), static_cast<System::Int32>(static_cast<System::Byte>(107)),
                static_cast<System::Int32>(static_cast<System::Byte>(232)));
            this->stripLibrary->Dock = System::Windows::Forms::DockStyle::Top;
            this->stripLibrary->Location = System::Drawing::Point(0, 0);
            this->stripLibrary->Margin = System::Windows::Forms::Padding(4);
            this->stripLibrary->Name = L"stripLibrary";
            this->stripLibrary->Size = System::Drawing::Size(319, 6);
            this->stripLibrary->TabIndex = 0;
            // 
            // lblLibraryTitle
            // 
            this->lblLibraryTitle->AutoSize = true;
            this->lblLibraryTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblLibraryTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblLibraryTitle->Location = System::Drawing::Point(20, 22);
            this->lblLibraryTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblLibraryTitle->Name = L"lblLibraryTitle";
            this->lblLibraryTitle->Size = System::Drawing::Size(115, 28);
            this->lblLibraryTitle->TabIndex = 1;
            this->lblLibraryTitle->Text = L"Kütüphane";
            // 
            // lblLibrarySub
            // 
            this->lblLibrarySub->AutoSize = true;
            this->lblLibrarySub->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblLibrarySub->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblLibrarySub->Location = System::Drawing::Point(21, 55);
            this->lblLibrarySub->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblLibrarySub->Name = L"lblLibrarySub";
            this->lblLibrarySub->Size = System::Drawing::Size(165, 20);
            this->lblLibrarySub->TabIndex = 2;
            this->lblLibrarySub->Text = L"Sessiz masa, grup odası";
            // 
            // lblLibraryValue
            // 
            this->lblLibraryValue->AutoSize = true;
            this->lblLibraryValue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblLibraryValue->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(92)), static_cast<System::Int32>(static_cast<System::Byte>(78)),
                static_cast<System::Int32>(static_cast<System::Byte>(200)));
            this->lblLibraryValue->Location = System::Drawing::Point(20, 98);
            this->lblLibraryValue->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblLibraryValue->Name = L"lblLibraryValue";
            this->lblLibraryValue->Size = System::Drawing::Size(110, 25);
            this->lblLibraryValue->TabIndex = 3;
            this->lblLibraryValue->Text = L"9 boş masa";
            // 
            // ringLibrary
            // 
            this->ringLibrary->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->ringLibrary->Location = System::Drawing::Point(210, 28);
            this->ringLibrary->Margin = System::Windows::Forms::Padding(4);
            this->ringLibrary->Name = L"ringLibrary";
            this->ringLibrary->Size = System::Drawing::Size(98, 98);
            this->ringLibrary->TabIndex = 4;
            // 
            // cardCafeteria
            // 
            this->cardCafeteria->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardCafeteria->Controls->Add(this->stripCafeteria);
            this->cardCafeteria->Controls->Add(this->lblCafeteriaTitle);
            this->cardCafeteria->Controls->Add(this->lblCafeteriaSub);
            this->cardCafeteria->Controls->Add(this->lblCafeteriaValue);
            this->cardCafeteria->Controls->Add(this->ringCafeteria);
            this->cardCafeteria->Cursor = System::Windows::Forms::Cursors::Hand;
            this->cardCafeteria->Location = System::Drawing::Point(728, 115);
            this->cardCafeteria->Margin = System::Windows::Forms::Padding(4);
            this->cardCafeteria->Name = L"cardCafeteria";
            this->cardCafeteria->Size = System::Drawing::Size(319, 148);
            this->cardCafeteria->TabIndex = 5;
            this->cardCafeteria->Tag = L"card";
            // 
            // stripCafeteria
            // 
            this->stripCafeteria->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(211)),
                static_cast<System::Int32>(static_cast<System::Byte>(105)));
            this->stripCafeteria->Dock = System::Windows::Forms::DockStyle::Top;
            this->stripCafeteria->Location = System::Drawing::Point(0, 0);
            this->stripCafeteria->Margin = System::Windows::Forms::Padding(4);
            this->stripCafeteria->Name = L"stripCafeteria";
            this->stripCafeteria->Size = System::Drawing::Size(319, 6);
            this->stripCafeteria->TabIndex = 0;
            // 
            // lblCafeteriaTitle
            // 
            this->lblCafeteriaTitle->AutoSize = true;
            this->lblCafeteriaTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblCafeteriaTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)),
                static_cast<System::Int32>(static_cast<System::Byte>(39)), static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblCafeteriaTitle->Location = System::Drawing::Point(20, 22);
            this->lblCafeteriaTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblCafeteriaTitle->Name = L"lblCafeteriaTitle";
            this->lblCafeteriaTitle->Size = System::Drawing::Size(119, 28);
            this->lblCafeteriaTitle->TabIndex = 1;
            this->lblCafeteriaTitle->Text = L"Yemekhane";
            // 
            // lblCafeteriaSub
            // 
            this->lblCafeteriaSub->AutoSize = true;
            this->lblCafeteriaSub->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblCafeteriaSub->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblCafeteriaSub->Location = System::Drawing::Point(21, 55);
            this->lblCafeteriaSub->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblCafeteriaSub->Name = L"lblCafeteriaSub";
            this->lblCafeteriaSub->Size = System::Drawing::Size(131, 20);
            this->lblCafeteriaSub->TabIndex = 2;
            this->lblCafeteriaSub->Text = L"Turnike yoğunluğu";
            // 
            // lblCafeteriaValue
            // 
            this->lblCafeteriaValue->AutoSize = true;
            this->lblCafeteriaValue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblCafeteriaValue->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(150)),
                static_cast<System::Int32>(static_cast<System::Byte>(98)), static_cast<System::Int32>(static_cast<System::Byte>(0)));
            this->lblCafeteriaValue->Location = System::Drawing::Point(20, 98);
            this->lblCafeteriaValue->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblCafeteriaValue->Name = L"lblCafeteriaValue";
            this->lblCafeteriaValue->Size = System::Drawing::Size(144, 25);
            this->lblCafeteriaValue->TabIndex = 3;
            this->lblCafeteriaValue->Text = L"~4 dk bekleme";
            // 
            // ringCafeteria
            // 
            this->ringCafeteria->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->ringCafeteria->Location = System::Drawing::Point(210, 28);
            this->ringCafeteria->Margin = System::Windows::Forms::Padding(4);
            this->ringCafeteria->Name = L"ringCafeteria";
            this->ringCafeteria->Size = System::Drawing::Size(98, 98);
            this->ringCafeteria->TabIndex = 4;
            // 
            // cardSports
            // 
            this->cardSports->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardSports->Controls->Add(this->stripSports);
            this->cardSports->Controls->Add(this->lblSportsTitle);
            this->cardSports->Controls->Add(this->lblSportsSub);
            this->cardSports->Controls->Add(this->lblSportsValue);
            this->cardSports->Controls->Add(this->ringSports);
            this->cardSports->Cursor = System::Windows::Forms::Cursors::Hand;
            this->cardSports->Location = System::Drawing::Point(40, 278);
            this->cardSports->Margin = System::Windows::Forms::Padding(4);
            this->cardSports->Name = L"cardSports";
            this->cardSports->Size = System::Drawing::Size(319, 148);
            this->cardSports->TabIndex = 6;
            this->cardSports->Tag = L"card";
            // 
            // stripSports
            // 
            this->stripSports->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(134)),
                static_cast<System::Int32>(static_cast<System::Byte>(94)));
            this->stripSports->Dock = System::Windows::Forms::DockStyle::Top;
            this->stripSports->Location = System::Drawing::Point(0, 0);
            this->stripSports->Margin = System::Windows::Forms::Padding(4);
            this->stripSports->Name = L"stripSports";
            this->stripSports->Size = System::Drawing::Size(319, 6);
            this->stripSports->TabIndex = 0;
            // 
            // lblSportsTitle
            // 
            this->lblSportsTitle->AutoSize = true;
            this->lblSportsTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblSportsTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblSportsTitle->Location = System::Drawing::Point(20, 22);
            this->lblSportsTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblSportsTitle->Name = L"lblSportsTitle";
            this->lblSportsTitle->Size = System::Drawing::Size(137, 28);
            this->lblSportsTitle->TabIndex = 1;
            this->lblSportsTitle->Text = L"Spor Sahaları";
            // 
            // lblSportsSub
            // 
            this->lblSportsSub->AutoSize = true;
            this->lblSportsSub->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblSportsSub->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblSportsSub->Location = System::Drawing::Point(21, 55);
            this->lblSportsSub->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblSportsSub->Name = L"lblSportsSub";
            this->lblSportsSub->Size = System::Drawing::Size(165, 20);
            this->lblSportsSub->TabIndex = 2;
            this->lblSportsSub->Text = L"Futbol, basket, voleybol";
            // 
            // lblSportsValue
            // 
            this->lblSportsValue->AutoSize = true;
            this->lblSportsValue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblSportsValue->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(201)), static_cast<System::Int32>(static_cast<System::Byte>(79)),
                static_cast<System::Int32>(static_cast<System::Byte>(42)));
            this->lblSportsValue->Location = System::Drawing::Point(20, 98);
            this->lblSportsValue->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblSportsValue->Name = L"lblSportsValue";
            this->lblSportsValue->Size = System::Drawing::Size(104, 25);
            this->lblSportsValue->TabIndex = 3;
            this->lblSportsValue->Text = L"2 saha boş";
            // 
            // ringSports
            // 
            this->ringSports->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->ringSports->Location = System::Drawing::Point(210, 28);
            this->ringSports->Margin = System::Windows::Forms::Padding(4);
            this->ringSports->Name = L"ringSports";
            this->ringSports->Size = System::Drawing::Size(98, 98);
            this->ringSports->TabIndex = 4;
            // 
            // cardParking
            // 
            this->cardParking->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardParking->Controls->Add(this->stripParking);
            this->cardParking->Controls->Add(this->lblParkingTitle);
            this->cardParking->Controls->Add(this->lblParkingSub);
            this->cardParking->Controls->Add(this->lblParkingValue);
            this->cardParking->Controls->Add(this->ringParking);
            this->cardParking->Cursor = System::Windows::Forms::Cursors::Hand;
            this->cardParking->Location = System::Drawing::Point(384, 278);
            this->cardParking->Margin = System::Windows::Forms::Padding(4);
            this->cardParking->Name = L"cardParking";
            this->cardParking->Size = System::Drawing::Size(319, 148);
            this->cardParking->TabIndex = 7;
            this->cardParking->Tag = L"card";
            // 
            // stripParking
            // 
            this->stripParking->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(77)), static_cast<System::Int32>(static_cast<System::Byte>(175)),
                static_cast<System::Int32>(static_cast<System::Byte>(133)));
            this->stripParking->Dock = System::Windows::Forms::DockStyle::Top;
            this->stripParking->Location = System::Drawing::Point(0, 0);
            this->stripParking->Margin = System::Windows::Forms::Padding(4);
            this->stripParking->Name = L"stripParking";
            this->stripParking->Size = System::Drawing::Size(319, 6);
            this->stripParking->TabIndex = 0;
            // 
            // lblParkingTitle
            // 
            this->lblParkingTitle->AutoSize = true;
            this->lblParkingTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblParkingTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblParkingTitle->Location = System::Drawing::Point(20, 22);
            this->lblParkingTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblParkingTitle->Name = L"lblParkingTitle";
            this->lblParkingTitle->Size = System::Drawing::Size(89, 28);
            this->lblParkingTitle->TabIndex = 1;
            this->lblParkingTitle->Text = L"Otopark";
            // 
            // lblParkingSub
            // 
            this->lblParkingSub->AutoSize = true;
            this->lblParkingSub->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblParkingSub->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblParkingSub->Location = System::Drawing::Point(21, 55);
            this->lblParkingSub->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblParkingSub->Name = L"lblParkingSub";
            this->lblParkingSub->Size = System::Drawing::Size(144, 20);
            this->lblParkingSub->TabIndex = 2;
            this->lblParkingSub->Text = L"Şarj istasyonlu yerler";
            // 
            // lblParkingValue
            // 
            this->lblParkingValue->AutoSize = true;
            this->lblParkingValue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblParkingValue->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(31)), static_cast<System::Int32>(static_cast<System::Byte>(122)),
                static_cast<System::Int32>(static_cast<System::Byte>(86)));
            this->lblParkingValue->Location = System::Drawing::Point(20, 98);
            this->lblParkingValue->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblParkingValue->Name = L"lblParkingValue";
            this->lblParkingValue->Size = System::Drawing::Size(104, 25);
            this->lblParkingValue->TabIndex = 3;
            this->lblParkingValue->Text = L"18 yer boş";
            // 
            // ringParking
            // 
            this->ringParking->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->ringParking->Location = System::Drawing::Point(210, 28);
            this->ringParking->Margin = System::Windows::Forms::Padding(4);
            this->ringParking->Name = L"ringParking";
            this->ringParking->Size = System::Drawing::Size(98, 98);
            this->ringParking->TabIndex = 4;
            // 
            // cardLockers
            // 
            this->cardLockers->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardLockers->Controls->Add(this->stripLockers);
            this->cardLockers->Controls->Add(this->lblLockersTitle);
            this->cardLockers->Controls->Add(this->lblLockersSub);
            this->cardLockers->Controls->Add(this->lblLockersValue);
            this->cardLockers->Controls->Add(this->ringLockers);
            this->cardLockers->Cursor = System::Windows::Forms::Cursors::Hand;
            this->cardLockers->Location = System::Drawing::Point(728, 278);
            this->cardLockers->Margin = System::Windows::Forms::Padding(4);
            this->cardLockers->Name = L"cardLockers";
            this->cardLockers->Size = System::Drawing::Size(319, 148);
            this->cardLockers->TabIndex = 8;
            this->cardLockers->Tag = L"card";
            // 
            // stripLockers
            // 
            this->stripLockers->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(124)), static_cast<System::Int32>(static_cast<System::Byte>(107)),
                static_cast<System::Int32>(static_cast<System::Byte>(232)));
            this->stripLockers->Dock = System::Windows::Forms::DockStyle::Top;
            this->stripLockers->Location = System::Drawing::Point(0, 0);
            this->stripLockers->Margin = System::Windows::Forms::Padding(4);
            this->stripLockers->Name = L"stripLockers";
            this->stripLockers->Size = System::Drawing::Size(319, 6);
            this->stripLockers->TabIndex = 0;
            // 
            // lblLockersTitle
            // 
            this->lblLockersTitle->AutoSize = true;
            this->lblLockersTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblLockersTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblLockersTitle->Location = System::Drawing::Point(20, 22);
            this->lblLockersTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblLockersTitle->Name = L"lblLockersTitle";
            this->lblLockersTitle->Size = System::Drawing::Size(123, 28);
            this->lblLockersTitle->TabIndex = 1;
            this->lblLockersTitle->Text = L"Akıllı Dolap";
            // 
            // lblLockersSub
            // 
            this->lblLockersSub->AutoSize = true;
            this->lblLockersSub->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblLockersSub->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblLockersSub->Location = System::Drawing::Point(21, 55);
            this->lblLockersSub->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblLockersSub->Name = L"lblLockersSub";
            this->lblLockersSub->Size = System::Drawing::Size(80, 20);
            this->lblLockersSub->TabIndex = 2;
            this->lblLockersSub->Text = L"Eşya takası";
            // 
            // lblLockersValue
            // 
            this->lblLockersValue->AutoSize = true;
            this->lblLockersValue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblLockersValue->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(92)), static_cast<System::Int32>(static_cast<System::Byte>(78)),
                static_cast<System::Int32>(static_cast<System::Byte>(200)));
            this->lblLockersValue->Location = System::Drawing::Point(20, 98);
            this->lblLockersValue->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblLockersValue->Name = L"lblLockersValue";
            this->lblLockersValue->Size = System::Drawing::Size(109, 25);
            this->lblLockersValue->TabIndex = 3;
            this->lblLockersValue->Text = L"15 boş göz";
            // 
            // ringLockers
            // 
            this->ringLockers->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->ringLockers->Location = System::Drawing::Point(210, 28);
            this->ringLockers->Margin = System::Windows::Forms::Padding(4);
            this->ringLockers->Name = L"ringLockers";
            this->ringLockers->Size = System::Drawing::Size(98, 98);
            this->ringLockers->TabIndex = 4;
            // 
            // panelUpcoming
            // 
            this->panelUpcoming->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(251)),
                static_cast<System::Int32>(static_cast<System::Byte>(244)));
            this->panelUpcoming->Location = System::Drawing::Point(40, 445);
            this->panelUpcoming->Margin = System::Windows::Forms::Padding(4);
            this->panelUpcoming->Name = L"panelUpcoming";
            this->panelUpcoming->Size = System::Drawing::Size(1007, 320);
            this->panelUpcoming->TabIndex = 18;
            // 
            // panelHomeRight
            // 
            this->panelHomeRight->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(251)),
                static_cast<System::Int32>(static_cast<System::Byte>(244)));
            this->panelHomeRight->Controls->Add(this->cardActiveRes);
            this->panelHomeRight->Dock = System::Windows::Forms::DockStyle::Right;
            this->panelHomeRight->Location = System::Drawing::Point(1080, 0);
            this->panelHomeRight->Margin = System::Windows::Forms::Padding(4);
            this->panelHomeRight->Name = L"panelHomeRight";
            this->panelHomeRight->Size = System::Drawing::Size(412, 797);
            this->panelHomeRight->TabIndex = 17;
            // 
            // cardActiveRes
            // 
            this->cardActiveRes->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardActiveRes->Controls->Add(this->lblResTitle);
            this->cardActiveRes->Controls->Add(this->lblActiveResInfo);
            this->cardActiveRes->Controls->Add(this->lblCheckIn);
            this->cardActiveRes->Controls->Add(this->btnCheckInNow);
            this->cardActiveRes->Controls->Add(this->btnCancelActive);
            this->cardActiveRes->Location = System::Drawing::Point(0, 20);
            this->cardActiveRes->Margin = System::Windows::Forms::Padding(4);
            this->cardActiveRes->Name = L"cardActiveRes";
            this->cardActiveRes->Size = System::Drawing::Size(362, 160);
            this->cardActiveRes->TabIndex = 3;
            this->cardActiveRes->Tag = L"card";
            // 
            // lblResTitle
            // 
            this->lblResTitle->AutoSize = true;
            this->lblResTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblResTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblResTitle->Location = System::Drawing::Point(20, 12);
            this->lblResTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblResTitle->Name = L"lblResTitle";
            this->lblResTitle->Size = System::Drawing::Size(168, 25);
            this->lblResTitle->TabIndex = 0;
            this->lblResTitle->Text = L"Aktif rezervasyon";
            // 
            // lblActiveResInfo
            // 
            this->lblActiveResInfo->AutoSize = true;
            this->lblActiveResInfo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblActiveResInfo->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblActiveResInfo->Location = System::Drawing::Point(21, 42);
            this->lblActiveResInfo->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblActiveResInfo->Name = L"lblActiveResInfo";
            this->lblActiveResInfo->Size = System::Drawing::Size(157, 20);
            this->lblActiveResInfo->TabIndex = 1;
            this->lblActiveResInfo->Text = L"KUT-G04 · 14:00–16:00";
            // 
            // lblCheckIn
            // 
            this->lblCheckIn->AutoSize = true;
            this->lblCheckIn->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblCheckIn->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(201)), static_cast<System::Int32>(static_cast<System::Byte>(79)),
                static_cast<System::Int32>(static_cast<System::Byte>(42)));
            this->lblCheckIn->Location = System::Drawing::Point(21, 68);
            this->lblCheckIn->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblCheckIn->Name = L"lblCheckIn";
            this->lblCheckIn->Size = System::Drawing::Size(177, 20);
            this->lblCheckIn->TabIndex = 2;
            this->lblCheckIn->Text = L"Check-in için 15:00 kaldı";
            // 
            // btnCheckInNow
            // 
            this->btnCheckInNow->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)), static_cast<System::Int32>(static_cast<System::Byte>(118)),
                static_cast<System::Int32>(static_cast<System::Byte>(108)));
            this->btnCheckInNow->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnCheckInNow->FlatAppearance->BorderSize = 0;
            this->btnCheckInNow->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnCheckInNow->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnCheckInNow->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnCheckInNow->Location = System::Drawing::Point(20, 100);
            this->btnCheckInNow->Margin = System::Windows::Forms::Padding(4);
            this->btnCheckInNow->Name = L"btnCheckInNow";
            this->btnCheckInNow->Size = System::Drawing::Size(155, 40);
            this->btnCheckInNow->TabIndex = 3;
            this->btnCheckInNow->Tag = L"btn";
            this->btnCheckInNow->Text = L"Check-in";
            this->btnCheckInNow->UseMnemonic = false;
            this->btnCheckInNow->UseVisualStyleBackColor = false;
            // 
            // btnCancelActive
            // 
            this->btnCancelActive->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(238)),
                static_cast<System::Int32>(static_cast<System::Byte>(232)));
            this->btnCancelActive->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnCancelActive->FlatAppearance->BorderSize = 0;
            this->btnCancelActive->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnCancelActive->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnCancelActive->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(201)), static_cast<System::Int32>(static_cast<System::Byte>(79)),
                static_cast<System::Int32>(static_cast<System::Byte>(42)));
            this->btnCancelActive->Location = System::Drawing::Point(188, 100);
            this->btnCancelActive->Margin = System::Windows::Forms::Padding(4);
            this->btnCancelActive->Name = L"btnCancelActive";
            this->btnCancelActive->Size = System::Drawing::Size(155, 40);
            this->btnCancelActive->TabIndex = 4;
            this->btnCancelActive->Tag = L"btn";
            this->btnCancelActive->Text = L"İptal Et";
            this->btnCancelActive->UseMnemonic = false;
            this->btnCancelActive->UseVisualStyleBackColor = false;
            // 
            // tabMap
            // 
            this->tabMap->AutoScroll = true;
            this->tabMap->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(251)),
                static_cast<System::Int32>(static_cast<System::Byte>(244)));
            this->tabMap->Controls->Add(this->panelCampusMap);
            this->tabMap->Controls->Add(this->panelMapRight);
            this->tabMap->Location = System::Drawing::Point(4, 32);
            this->tabMap->Margin = System::Windows::Forms::Padding(4);
            this->tabMap->Name = L"tabMap";
            this->tabMap->Size = System::Drawing::Size(1492, 797);
            this->tabMap->TabIndex = 1;
            this->tabMap->Text = L"Harita";
            // 
            // panelCampusMap
            // 
            this->panelCampusMap->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(188)), static_cast<System::Int32>(static_cast<System::Byte>(234)),
                static_cast<System::Int32>(static_cast<System::Byte>(213)));
            this->panelCampusMap->Location = System::Drawing::Point(40, 30);
            this->panelCampusMap->Margin = System::Windows::Forms::Padding(4);
            this->panelCampusMap->Name = L"panelCampusMap";
            this->panelCampusMap->Size = System::Drawing::Size(1012, 700);
            this->panelCampusMap->TabIndex = 0;
            this->panelCampusMap->Tag = L"panel";
            // 
            // panelMapRight
            // 
            this->panelMapRight->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(251)),
                static_cast<System::Int32>(static_cast<System::Byte>(244)));
            this->panelMapRight->Controls->Add(this->cardRoute);
            this->panelMapRight->Controls->Add(this->cardNearest);
            this->panelMapRight->Controls->Add(this->btnFindRoute);
            this->panelMapRight->Dock = System::Windows::Forms::DockStyle::Right;
            this->panelMapRight->Location = System::Drawing::Point(1080, 0);
            this->panelMapRight->Margin = System::Windows::Forms::Padding(4);
            this->panelMapRight->Name = L"panelMapRight";
            this->panelMapRight->Size = System::Drawing::Size(412, 797);
            this->panelMapRight->TabIndex = 1;
            // 
            // cardRoute
            // 
            this->cardRoute->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardRoute->Controls->Add(this->lblRouteTitle);
            this->cardRoute->Controls->Add(this->lblRouteFrom);
            this->cardRoute->Controls->Add(this->cmbStartNode);
            this->cardRoute->Controls->Add(this->lblRouteTo);
            this->cardRoute->Controls->Add(this->cmbEndNode);
            this->cardRoute->Controls->Add(this->chkAccessibleRoute);
            this->cardRoute->Controls->Add(this->lblRouteResult);
            this->cardRoute->Location = System::Drawing::Point(0, 30);
            this->cardRoute->Margin = System::Windows::Forms::Padding(4);
            this->cardRoute->Name = L"cardRoute";
            this->cardRoute->Size = System::Drawing::Size(362, 288);
            this->cardRoute->TabIndex = 0;
            this->cardRoute->Tag = L"panel";
            // 
            // lblRouteTitle
            // 
            this->lblRouteTitle->AutoSize = true;
            this->lblRouteTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblRouteTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblRouteTitle->Location = System::Drawing::Point(20, 15);
            this->lblRouteTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblRouteTitle->Name = L"lblRouteTitle";
            this->lblRouteTitle->Size = System::Drawing::Size(56, 28);
            this->lblRouteTitle->TabIndex = 0;
            this->lblRouteTitle->Text = L"Rota";
            // 
            // lblRouteFrom
            // 
            this->lblRouteFrom->AutoSize = true;
            this->lblRouteFrom->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblRouteFrom->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblRouteFrom->Location = System::Drawing::Point(20, 55);
            this->lblRouteFrom->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblRouteFrom->Name = L"lblRouteFrom";
            this->lblRouteFrom->Size = System::Drawing::Size(72, 20);
            this->lblRouteFrom->TabIndex = 1;
            this->lblRouteFrom->Text = L"Başlangıç";
            // 
            // cmbStartNode
            // 
            this->cmbStartNode->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cmbStartNode->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->cmbStartNode->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->cmbStartNode->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->cmbStartNode->FormattingEnabled = true;
            this->cmbStartNode->Items->AddRange(gcnew cli::array< System::Object^  >(6) {
                L"Mühendislik", L"Kütüphane", L"Yemekhane",
                    L"Spor Sahası", L"Otopark", L"Dolap"
            });
            this->cmbStartNode->Location = System::Drawing::Point(20, 80);
            this->cmbStartNode->Margin = System::Windows::Forms::Padding(4);
            this->cmbStartNode->Name = L"cmbStartNode";
            this->cmbStartNode->Size = System::Drawing::Size(322, 31);
            this->cmbStartNode->TabIndex = 2;
            // 
            // lblRouteTo
            // 
            this->lblRouteTo->AutoSize = true;
            this->lblRouteTo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblRouteTo->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblRouteTo->Location = System::Drawing::Point(20, 120);
            this->lblRouteTo->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblRouteTo->Name = L"lblRouteTo";
            this->lblRouteTo->Size = System::Drawing::Size(40, 20);
            this->lblRouteTo->TabIndex = 3;
            this->lblRouteTo->Text = L"Varış";
            // 
            // cmbEndNode
            // 
            this->cmbEndNode->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cmbEndNode->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->cmbEndNode->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->cmbEndNode->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->cmbEndNode->FormattingEnabled = true;
            this->cmbEndNode->Items->AddRange(gcnew cli::array< System::Object^  >(6) {
                L"Mühendislik", L"Kütüphane", L"Yemekhane", L"Spor Sahası",
                    L"Otopark", L"Dolap"
            });
            this->cmbEndNode->Location = System::Drawing::Point(20, 145);
            this->cmbEndNode->Margin = System::Windows::Forms::Padding(4);
            this->cmbEndNode->Name = L"cmbEndNode";
            this->cmbEndNode->Size = System::Drawing::Size(322, 31);
            this->cmbEndNode->TabIndex = 4;
            // 
            // chkAccessibleRoute
            // 
            this->chkAccessibleRoute->AutoSize = true;
            this->chkAccessibleRoute->Cursor = System::Windows::Forms::Cursors::Hand;
            this->chkAccessibleRoute->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->chkAccessibleRoute->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)),
                static_cast<System::Int32>(static_cast<System::Byte>(39)), static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->chkAccessibleRoute->Location = System::Drawing::Point(20, 190);
            this->chkAccessibleRoute->Margin = System::Windows::Forms::Padding(4);
            this->chkAccessibleRoute->Name = L"chkAccessibleRoute";
            this->chkAccessibleRoute->Size = System::Drawing::Size(246, 24);
            this->chkAccessibleRoute->TabIndex = 5;
            this->chkAccessibleRoute->Text = L"Engelsiz rota (rampa ve asansör)";
            this->chkAccessibleRoute->UseVisualStyleBackColor = true;
            // 
            // lblRouteResult
            // 
            this->lblRouteResult->AutoSize = true;
            this->lblRouteResult->Font = (gcnew System::Drawing::Font(L"Segoe UI", 16, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblRouteResult->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)), static_cast<System::Int32>(static_cast<System::Byte>(118)),
                static_cast<System::Int32>(static_cast<System::Byte>(108)));
            this->lblRouteResult->Location = System::Drawing::Point(20, 225);
            this->lblRouteResult->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblRouteResult->Name = L"lblRouteResult";
            this->lblRouteResult->Size = System::Drawing::Size(215, 37);
            this->lblRouteResult->TabIndex = 6;
            this->lblRouteResult->Text = L"205 m · ~2.5 dk";
            // 
            // cardNearest
            // 
            this->cardNearest->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardNearest->Controls->Add(this->lblNearestTitle);
            this->cardNearest->Controls->Add(this->cmbNearestType);
            this->cardNearest->Controls->Add(this->btnFindNearest);
            this->cardNearest->Controls->Add(this->lblNearestResult);
            this->cardNearest->Location = System::Drawing::Point(0, 410);
            this->cardNearest->Margin = System::Windows::Forms::Padding(4);
            this->cardNearest->Name = L"cardNearest";
            this->cardNearest->Size = System::Drawing::Size(362, 170);
            this->cardNearest->TabIndex = 2;
            this->cardNearest->Tag = L"panel";
            // 
            // lblNearestTitle
            // 
            this->lblNearestTitle->AutoSize = true;
            this->lblNearestTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblNearestTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblNearestTitle->Location = System::Drawing::Point(20, 12);
            this->lblNearestTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblNearestTitle->Name = L"lblNearestTitle";
            this->lblNearestTitle->Size = System::Drawing::Size(157, 25);
            this->lblNearestTitle->TabIndex = 0;
            this->lblNearestTitle->Text = L"En yakın boş yer";
            // 
            // cmbNearestType
            // 
            this->cmbNearestType->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cmbNearestType->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->cmbNearestType->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->cmbNearestType->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->cmbNearestType->FormattingEnabled = true;
            this->cmbNearestType->Items->AddRange(gcnew cli::array< System::Object^  >(5) {
                L"Kütüphane", L"Yemekhane", L"Spor Sahası",
                    L"Otopark", L"Akıllı Dolap"
            });
            this->cmbNearestType->Location = System::Drawing::Point(20, 50);
            this->cmbNearestType->Margin = System::Windows::Forms::Padding(4);
            this->cmbNearestType->Name = L"cmbNearestType";
            this->cmbNearestType->Size = System::Drawing::Size(212, 31);
            this->cmbNearestType->TabIndex = 1;
            // 
            // btnFindNearest
            // 
            this->btnFindNearest->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)), static_cast<System::Int32>(static_cast<System::Byte>(118)),
                static_cast<System::Int32>(static_cast<System::Byte>(108)));
            this->btnFindNearest->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnFindNearest->FlatAppearance->BorderSize = 0;
            this->btnFindNearest->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnFindNearest->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnFindNearest->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnFindNearest->Location = System::Drawing::Point(242, 48);
            this->btnFindNearest->Margin = System::Windows::Forms::Padding(4);
            this->btnFindNearest->Name = L"btnFindNearest";
            this->btnFindNearest->Size = System::Drawing::Size(100, 40);
            this->btnFindNearest->TabIndex = 2;
            this->btnFindNearest->Tag = L"btn";
            this->btnFindNearest->Text = L"Bul";
            this->btnFindNearest->UseMnemonic = false;
            this->btnFindNearest->UseVisualStyleBackColor = false;
            // 
            // lblNearestResult
            // 
            this->lblNearestResult->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblNearestResult->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblNearestResult->Location = System::Drawing::Point(20, 100);
            this->lblNearestResult->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblNearestResult->Name = L"lblNearestResult";
            this->lblNearestResult->Size = System::Drawing::Size(322, 60);
            this->lblNearestResult->TabIndex = 3;
            this->lblNearestResult->Text = L"Başlangıç noktana göre en kısa yürüyüşlü boş alanı bulur.";
            // 
            // btnFindRoute
            // 
            this->btnFindRoute->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)), static_cast<System::Int32>(static_cast<System::Byte>(118)),
                static_cast<System::Int32>(static_cast<System::Byte>(108)));
            this->btnFindRoute->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnFindRoute->FlatAppearance->BorderSize = 0;
            this->btnFindRoute->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnFindRoute->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnFindRoute->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnFindRoute->Location = System::Drawing::Point(0, 332);
            this->btnFindRoute->Margin = System::Windows::Forms::Padding(4);
            this->btnFindRoute->Name = L"btnFindRoute";
            this->btnFindRoute->Size = System::Drawing::Size(362, 58);
            this->btnFindRoute->TabIndex = 3;
            this->btnFindRoute->Tag = L"btn";
            this->btnFindRoute->Text = L"Yol Tarifini Başlat";
            this->btnFindRoute->UseMnemonic = false;
            this->btnFindRoute->UseVisualStyleBackColor = false;
            // 
            // tabBarter
            // 
            this->tabBarter->AutoScroll = true;
            this->tabBarter->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(251)),
                static_cast<System::Int32>(static_cast<System::Byte>(244)));
            this->tabBarter->Controls->Add(this->lblBarterPageTitle);
            this->tabBarter->Controls->Add(this->lblBarterPageInfo);
            this->tabBarter->Controls->Add(this->cardNewListing);
            this->tabBarter->Controls->Add(this->cardCycle);
            this->tabBarter->Controls->Add(this->cardLocker);
            this->tabBarter->Controls->Add(this->cardMarket);
            this->tabBarter->Location = System::Drawing::Point(4, 32);
            this->tabBarter->Margin = System::Windows::Forms::Padding(4);
            this->tabBarter->Name = L"tabBarter";
            this->tabBarter->Size = System::Drawing::Size(1492, 797);
            this->tabBarter->TabIndex = 2;
            this->tabBarter->Text = L"Takas";
            // 
            // lblBarterPageTitle
            // 
            this->lblBarterPageTitle->AutoSize = true;
            this->lblBarterPageTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblBarterPageTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)),
                static_cast<System::Int32>(static_cast<System::Byte>(39)), static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblBarterPageTitle->Location = System::Drawing::Point(40, 20);
            this->lblBarterPageTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblBarterPageTitle->Name = L"lblBarterPageTitle";
            this->lblBarterPageTitle->Size = System::Drawing::Size(278, 41);
            this->lblBarterPageTitle->TabIndex = 0;
            this->lblBarterPageTitle->Text = L"Akıllı Dolap Takası";
            // 
            // lblBarterPageInfo
            // 
            this->lblBarterPageInfo->AutoSize = true;
            this->lblBarterPageInfo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblBarterPageInfo->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)),
                static_cast<System::Int32>(static_cast<System::Byte>(98)), static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblBarterPageInfo->Location = System::Drawing::Point(42, 72);
            this->lblBarterPageInfo->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblBarterPageInfo->Name = L"lblBarterPageInfo";
            this->lblBarterPageInfo->Size = System::Drawing::Size(536, 20);
            this->lblBarterPageInfo->TabIndex = 1;
            this->lblBarterPageInfo->Text = L"Eşyanı bırak, ihtiyacın olanı al. Sistem 2–4 kişilik takas zincirlerini otomatik "
                L"bulur.";
            // 
            // cardNewListing
            // 
            this->cardNewListing->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardNewListing->Controls->Add(this->lblNewListingTitle);
            this->cardNewListing->Controls->Add(this->lblOffer);
            this->cardNewListing->Controls->Add(this->txtOfferItem);
            this->cardNewListing->Controls->Add(this->lblWant);
            this->cardNewListing->Controls->Add(this->txtWantItem);
            this->cardNewListing->Controls->Add(this->chkBarterRules);
            this->cardNewListing->Controls->Add(this->btnPublishListing);
            this->cardNewListing->Location = System::Drawing::Point(40, 115);
            this->cardNewListing->Margin = System::Windows::Forms::Padding(4);
            this->cardNewListing->Name = L"cardNewListing";
            this->cardNewListing->Size = System::Drawing::Size(450, 305);
            this->cardNewListing->TabIndex = 2;
            this->cardNewListing->Tag = L"panel";
            // 
            // lblNewListingTitle
            // 
            this->lblNewListingTitle->AutoSize = true;
            this->lblNewListingTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblNewListingTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)),
                static_cast<System::Int32>(static_cast<System::Byte>(39)), static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblNewListingTitle->Location = System::Drawing::Point(22, 18);
            this->lblNewListingTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblNewListingTitle->Name = L"lblNewListingTitle";
            this->lblNewListingTitle->Size = System::Drawing::Size(154, 28);
            this->lblNewListingTitle->TabIndex = 0;
            this->lblNewListingTitle->Text = L"Yeni takas ilanı";
            // 
            // lblOffer
            // 
            this->lblOffer->AutoSize = true;
            this->lblOffer->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblOffer->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblOffer->Location = System::Drawing::Point(22, 62);
            this->lblOffer->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblOffer->Name = L"lblOffer";
            this->lblOffer->Size = System::Drawing::Size(102, 20);
            this->lblOffer->TabIndex = 1;
            this->lblOffer->Text = L"Verdiğim eşya";
            // 
            // txtOfferItem
            // 
            this->txtOfferItem->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(250)), static_cast<System::Int32>(static_cast<System::Byte>(249)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->txtOfferItem->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->txtOfferItem->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->txtOfferItem->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->txtOfferItem->Location = System::Drawing::Point(22, 88);
            this->txtOfferItem->Margin = System::Windows::Forms::Padding(4);
            this->txtOfferItem->Name = L"txtOfferItem";
            this->txtOfferItem->Size = System::Drawing::Size(404, 30);
            this->txtOfferItem->TabIndex = 2;
            // 
            // lblWant
            // 
            this->lblWant->AutoSize = true;
            this->lblWant->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblWant->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblWant->Location = System::Drawing::Point(22, 132);
            this->lblWant->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblWant->Name = L"lblWant";
            this->lblWant->Size = System::Drawing::Size(153, 20);
            this->lblWant->TabIndex = 3;
            this->lblWant->Text = L"Karşılığında istediğim";
            // 
            // txtWantItem
            // 
            this->txtWantItem->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(250)), static_cast<System::Int32>(static_cast<System::Byte>(249)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->txtWantItem->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->txtWantItem->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->txtWantItem->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->txtWantItem->Location = System::Drawing::Point(22, 158);
            this->txtWantItem->Margin = System::Windows::Forms::Padding(4);
            this->txtWantItem->Name = L"txtWantItem";
            this->txtWantItem->Size = System::Drawing::Size(404, 30);
            this->txtWantItem->TabIndex = 4;
            // 
            // chkBarterRules
            // 
            this->chkBarterRules->AutoSize = true;
            this->chkBarterRules->Cursor = System::Windows::Forms::Cursors::Hand;
            this->chkBarterRules->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->chkBarterRules->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->chkBarterRules->Location = System::Drawing::Point(22, 205);
            this->chkBarterRules->Margin = System::Windows::Forms::Padding(4);
            this->chkBarterRules->Name = L"chkBarterRules";
            this->chkBarterRules->Size = System::Drawing::Size(348, 24);
            this->chkBarterRules->TabIndex = 9;
            this->chkBarterRules->Text = L"Yasaklı eşya (ilaç, gıda, kimlik, para) vermiyorum";
            this->chkBarterRules->UseVisualStyleBackColor = true;
            // 
            // btnPublishListing
            // 
            this->btnPublishListing->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)),
                static_cast<System::Int32>(static_cast<System::Byte>(118)), static_cast<System::Int32>(static_cast<System::Byte>(108)));
            this->btnPublishListing->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnPublishListing->FlatAppearance->BorderSize = 0;
            this->btnPublishListing->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnPublishListing->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnPublishListing->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnPublishListing->Location = System::Drawing::Point(22, 242);
            this->btnPublishListing->Margin = System::Windows::Forms::Padding(4);
            this->btnPublishListing->Name = L"btnPublishListing";
            this->btnPublishListing->Size = System::Drawing::Size(405, 45);
            this->btnPublishListing->TabIndex = 10;
            this->btnPublishListing->Tag = L"btn";
            this->btnPublishListing->Text = L"İlanı Yayınla";
            this->btnPublishListing->UseMnemonic = false;
            this->btnPublishListing->UseVisualStyleBackColor = false;
            // 
            // cardCycle
            // 
            this->cardCycle->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardCycle->Controls->Add(this->lblCycleTitle);
            this->cardCycle->Controls->Add(this->lblCycleStatus);
            this->cardCycle->Controls->Add(this->panelCycleViz);
            this->cardCycle->Controls->Add(this->panelSteps);
            this->cardCycle->Location = System::Drawing::Point(510, 115);
            this->cardCycle->Margin = System::Windows::Forms::Padding(4);
            this->cardCycle->Name = L"cardCycle";
            this->cardCycle->Size = System::Drawing::Size(525, 625);
            this->cardCycle->TabIndex = 4;
            this->cardCycle->Tag = L"panel";
            // 
            // lblCycleTitle
            // 
            this->lblCycleTitle->AutoSize = true;
            this->lblCycleTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblCycleTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblCycleTitle->Location = System::Drawing::Point(22, 18);
            this->lblCycleTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblCycleTitle->Name = L"lblCycleTitle";
            this->lblCycleTitle->Size = System::Drawing::Size(140, 28);
            this->lblCycleTitle->TabIndex = 0;
            this->lblCycleTitle->Text = L"Takas zincirin";
            // 
            // lblCycleStatus
            // 
            this->lblCycleStatus->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblCycleStatus->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(201)), static_cast<System::Int32>(static_cast<System::Byte>(79)),
                static_cast<System::Int32>(static_cast<System::Byte>(42)));
            this->lblCycleStatus->Location = System::Drawing::Point(22, 55);
            this->lblCycleStatus->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblCycleStatus->Name = L"lblCycleStatus";
            this->lblCycleStatus->Size = System::Drawing::Size(480, 25);
            this->lblCycleStatus->TabIndex = 2;
            this->lblCycleStatus->Text = L"Henüz zincir yok. İlanın havuzda bekliyor.";
            // 
            // panelCycleViz
            // 
            this->panelCycleViz->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->panelCycleViz->Location = System::Drawing::Point(22, 85);
            this->panelCycleViz->Margin = System::Windows::Forms::Padding(4);
            this->panelCycleViz->Name = L"panelCycleViz";
            this->panelCycleViz->Size = System::Drawing::Size(480, 420);
            this->panelCycleViz->TabIndex = 3;
            // 
            // panelSteps
            // 
            this->panelSteps->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->panelSteps->Location = System::Drawing::Point(22, 525);
            this->panelSteps->Margin = System::Windows::Forms::Padding(4);
            this->panelSteps->Name = L"panelSteps";
            this->panelSteps->Size = System::Drawing::Size(480, 80);
            this->panelSteps->TabIndex = 4;
            // 
            // cardLocker
            // 
            this->cardLocker->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardLocker->Controls->Add(this->lblLockerTitle);
            this->cardLocker->Controls->Add(this->lblLockerName);
            this->cardLocker->Controls->Add(this->lblPinCaption);
            this->cardLocker->Controls->Add(this->lblPin);
            this->cardLocker->Controls->Add(this->lblDeadline);
            this->cardLocker->Controls->Add(this->btnConfirmDrop);
            this->cardLocker->Controls->Add(this->btnConfirmPickup);
            this->cardLocker->Location = System::Drawing::Point(40, 435);
            this->cardLocker->Margin = System::Windows::Forms::Padding(4);
            this->cardLocker->Name = L"cardLocker";
            this->cardLocker->Size = System::Drawing::Size(450, 305);
            this->cardLocker->TabIndex = 5;
            this->cardLocker->Tag = L"panel";
            // 
            // lblLockerTitle
            // 
            this->lblLockerTitle->AutoSize = true;
            this->lblLockerTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 11, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblLockerTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblLockerTitle->Location = System::Drawing::Point(22, 18);
            this->lblLockerTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblLockerTitle->Name = L"lblLockerTitle";
            this->lblLockerTitle->Size = System::Drawing::Size(128, 25);
            this->lblLockerTitle->TabIndex = 0;
            this->lblLockerTitle->Text = L"Dolap ve PIN";
            // 
            // lblLockerName
            // 
            this->lblLockerName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblLockerName->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblLockerName->Location = System::Drawing::Point(22, 52);
            this->lblLockerName->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblLockerName->Name = L"lblLockerName";
            this->lblLockerName->Size = System::Drawing::Size(406, 25);
            this->lblLockerName->TabIndex = 1;
            this->lblLockerName->Text = L"Zincir bulununca dolap atanır.";
            // 
            // lblPinCaption
            // 
            this->lblPinCaption->AutoSize = true;
            this->lblPinCaption->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblPinCaption->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblPinCaption->Location = System::Drawing::Point(22, 90);
            this->lblPinCaption->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblPinCaption->Name = L"lblPinCaption";
            this->lblPinCaption->Size = System::Drawing::Size(127, 20);
            this->lblPinCaption->TabIndex = 2;
            this->lblPinCaption->Text = L"Bırakma PIN kodu";
            // 
            // lblPin
            // 
            this->lblPin->AutoSize = true;
            this->lblPin->Font = (gcnew System::Drawing::Font(L"Segoe UI", 22, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblPin->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)), static_cast<System::Int32>(static_cast<System::Byte>(118)),
                static_cast<System::Int32>(static_cast<System::Byte>(108)));
            this->lblPin->Location = System::Drawing::Point(18, 112);
            this->lblPin->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblPin->Name = L"lblPin";
            this->lblPin->Size = System::Drawing::Size(128, 50);
            this->lblPin->TabIndex = 3;
            this->lblPin->Text = L"– – – –";
            // 
            // lblDeadline
            // 
            this->lblDeadline->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblDeadline->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblDeadline->Location = System::Drawing::Point(22, 175);
            this->lblDeadline->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblDeadline->Name = L"lblDeadline";
            this->lblDeadline->Size = System::Drawing::Size(406, 25);
            this->lblDeadline->TabIndex = 4;
            // 
            // btnConfirmDrop
            // 
            this->btnConfirmDrop->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)), static_cast<System::Int32>(static_cast<System::Byte>(118)),
                static_cast<System::Int32>(static_cast<System::Byte>(108)));
            this->btnConfirmDrop->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnConfirmDrop->FlatAppearance->BorderSize = 0;
            this->btnConfirmDrop->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnConfirmDrop->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnConfirmDrop->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnConfirmDrop->Location = System::Drawing::Point(22, 240);
            this->btnConfirmDrop->Margin = System::Windows::Forms::Padding(4);
            this->btnConfirmDrop->Name = L"btnConfirmDrop";
            this->btnConfirmDrop->Size = System::Drawing::Size(195, 45);
            this->btnConfirmDrop->TabIndex = 5;
            this->btnConfirmDrop->Tag = L"btn";
            this->btnConfirmDrop->Text = L"Eşyayı Bıraktım";
            this->btnConfirmDrop->UseMnemonic = false;
            this->btnConfirmDrop->UseVisualStyleBackColor = false;
            // 
            // btnConfirmPickup
            // 
            this->btnConfirmPickup->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(237)),
                static_cast<System::Int32>(static_cast<System::Byte>(233)), static_cast<System::Int32>(static_cast<System::Byte>(254)));
            this->btnConfirmPickup->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnConfirmPickup->FlatAppearance->BorderSize = 0;
            this->btnConfirmPickup->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnConfirmPickup->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnConfirmPickup->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(92)), static_cast<System::Int32>(static_cast<System::Byte>(78)),
                static_cast<System::Int32>(static_cast<System::Byte>(200)));
            this->btnConfirmPickup->Location = System::Drawing::Point(233, 240);
            this->btnConfirmPickup->Margin = System::Windows::Forms::Padding(4);
            this->btnConfirmPickup->Name = L"btnConfirmPickup";
            this->btnConfirmPickup->Size = System::Drawing::Size(195, 45);
            this->btnConfirmPickup->TabIndex = 6;
            this->btnConfirmPickup->Tag = L"btn";
            this->btnConfirmPickup->Text = L"Teslim Aldım";
            this->btnConfirmPickup->UseMnemonic = false;
            this->btnConfirmPickup->UseVisualStyleBackColor = false;
            // 
            // cardMarket
            // 
            this->cardMarket->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardMarket->Controls->Add(this->lblMarketTitle);
            this->cardMarket->Controls->Add(this->lblMarketSub);
            this->cardMarket->Controls->Add(this->dgvListings);
            this->cardMarket->Controls->Add(this->btnReportListing);
            this->cardMarket->Location = System::Drawing::Point(1055, 115);
            this->cardMarket->Margin = System::Windows::Forms::Padding(4);
            this->cardMarket->Name = L"cardMarket";
            this->cardMarket->Size = System::Drawing::Size(395, 625);
            this->cardMarket->TabIndex = 6;
            this->cardMarket->Tag = L"panel";
            // 
            // lblMarketTitle
            // 
            this->lblMarketTitle->AutoSize = true;
            this->lblMarketTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblMarketTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblMarketTitle->Location = System::Drawing::Point(20, 18);
            this->lblMarketTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblMarketTitle->Name = L"lblMarketTitle";
            this->lblMarketTitle->Size = System::Drawing::Size(119, 28);
            this->lblMarketTitle->TabIndex = 0;
            this->lblMarketTitle->Text = L"Açık ilanlar";
            // 
            // lblMarketSub
            // 
            this->lblMarketSub->AutoSize = true;
            this->lblMarketSub->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblMarketSub->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblMarketSub->Location = System::Drawing::Point(21, 50);
            this->lblMarketSub->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblMarketSub->Name = L"lblMarketSub";
            this->lblMarketSub->Size = System::Drawing::Size(185, 20);
            this->lblMarketSub->TabIndex = 1;
            this->lblMarketSub->Text = L"İsimler gizlilik için kısaltılır.";
            // 
            // dgvListings
            // 
            this->dgvListings->AllowUserToAddRows = false;
            this->dgvListings->AllowUserToDeleteRows = false;
            this->dgvListings->AllowUserToResizeRows = false;
            this->dgvListings->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
            this->dgvListings->BackgroundColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->dgvListings->BorderStyle = System::Windows::Forms::BorderStyle::None;
            this->dgvListings->ColumnHeadersHeight = 34;
            this->dgvListings->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
            this->dgvListings->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(3) {
                this->colListOwner,
                    this->colListGives, this->colListWants
            });
            this->dgvListings->Location = System::Drawing::Point(15, 80);
            this->dgvListings->Margin = System::Windows::Forms::Padding(4);
            this->dgvListings->MultiSelect = false;
            this->dgvListings->Name = L"dgvListings";
            this->dgvListings->ReadOnly = true;
            this->dgvListings->RowHeadersVisible = false;
            this->dgvListings->RowHeadersWidth = 51;
            this->dgvListings->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->dgvListings->Size = System::Drawing::Size(365, 465);
            this->dgvListings->TabIndex = 2;
            // 
            // colListOwner
            // 
            this->colListOwner->FillWeight = 32;
            this->colListOwner->HeaderText = L"Kişi";
            this->colListOwner->MinimumWidth = 6;
            this->colListOwner->Name = L"colListOwner";
            this->colListOwner->ReadOnly = true;
            // 
            // colListGives
            // 
            this->colListGives->FillWeight = 34;
            this->colListGives->HeaderText = L"Verir";
            this->colListGives->MinimumWidth = 6;
            this->colListGives->Name = L"colListGives";
            this->colListGives->ReadOnly = true;
            // 
            // colListWants
            // 
            this->colListWants->FillWeight = 34;
            this->colListWants->HeaderText = L"İster";
            this->colListWants->MinimumWidth = 6;
            this->colListWants->Name = L"colListWants";
            this->colListWants->ReadOnly = true;
            // 
            // btnReportListing
            // 
            this->btnReportListing->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(238)), static_cast<System::Int32>(static_cast<System::Byte>(232)));
            this->btnReportListing->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnReportListing->FlatAppearance->BorderSize = 0;
            this->btnReportListing->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnReportListing->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnReportListing->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(201)),
                static_cast<System::Int32>(static_cast<System::Byte>(79)), static_cast<System::Int32>(static_cast<System::Byte>(42)));
            this->btnReportListing->Location = System::Drawing::Point(15, 560);
            this->btnReportListing->Margin = System::Windows::Forms::Padding(4);
            this->btnReportListing->Name = L"btnReportListing";
            this->btnReportListing->Size = System::Drawing::Size(365, 45);
            this->btnReportListing->TabIndex = 3;
            this->btnReportListing->Tag = L"btn";
            this->btnReportListing->Text = L"Sorunlu İlanı Bildir";
            this->btnReportListing->UseMnemonic = false;
            this->btnReportListing->UseVisualStyleBackColor = false;
            // 
            // tabReservations
            // 
            this->tabReservations->AutoScroll = true;
            this->tabReservations->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(251)),
                static_cast<System::Int32>(static_cast<System::Byte>(244)));
            this->tabReservations->Controls->Add(this->lblResPageTitle);
            this->tabReservations->Controls->Add(this->lblResPageInfo);
            this->tabReservations->Controls->Add(this->cardNewRes);
            this->tabReservations->Controls->Add(this->cardMyRes);
            this->tabReservations->Controls->Add(this->cardCheckIn);
            this->tabReservations->Controls->Add(this->cardTrust);
            this->tabReservations->Controls->Add(this->cardWaitlist);
            this->tabReservations->Controls->Add(this->cardGhost);
            this->tabReservations->Location = System::Drawing::Point(4, 32);
            this->tabReservations->Margin = System::Windows::Forms::Padding(4);
            this->tabReservations->Name = L"tabReservations";
            this->tabReservations->Size = System::Drawing::Size(1492, 797);
            this->tabReservations->TabIndex = 3;
            this->tabReservations->Text = L"Rezervasyonlarım";
            // 
            // lblResPageTitle
            // 
            this->lblResPageTitle->AutoSize = true;
            this->lblResPageTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblResPageTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblResPageTitle->Location = System::Drawing::Point(40, 20);
            this->lblResPageTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblResPageTitle->Name = L"lblResPageTitle";
            this->lblResPageTitle->Size = System::Drawing::Size(266, 41);
            this->lblResPageTitle->TabIndex = 0;
            this->lblResPageTitle->Text = L"Rezervasyonlarım";
            // 
            // lblResPageInfo
            // 
            this->lblResPageInfo->AutoSize = true;
            this->lblResPageInfo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblResPageInfo->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblResPageInfo->Location = System::Drawing::Point(42, 72);
            this->lblResPageInfo->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblResPageInfo->Name = L"lblResPageInfo";
            this->lblResPageInfo->Size = System::Drawing::Size(432, 20);
            this->lblResPageInfo->TabIndex = 1;
            this->lblResPageInfo->Text = L"Yer ayırt, check-in yap, bekleme listeni ve güven puanını takip et.";
            // 
            // cardNewRes
            // 
            this->cardNewRes->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardNewRes->Controls->Add(this->lblNewResTitle);
            this->cardNewRes->Controls->Add(this->lblResType);
            this->cardNewRes->Controls->Add(this->cmbResType);
            this->cardNewRes->Controls->Add(this->lblResDate);
            this->cardNewRes->Controls->Add(this->dtpResDate);
            this->cardNewRes->Controls->Add(this->lblResTime);
            this->cardNewRes->Controls->Add(this->cmbResStart);
            this->cardNewRes->Controls->Add(this->cmbResDuration);
            this->cardNewRes->Controls->Add(this->lblNoise);
            this->cardNewRes->Controls->Add(this->rdoQuiet);
            this->cardNewRes->Controls->Add(this->rdoWhisper);
            this->cardNewRes->Controls->Add(this->rdoGroup);
            this->cardNewRes->Controls->Add(this->chkResOutlet);
            this->cardNewRes->Controls->Add(this->chkResWindow);
            this->cardNewRes->Controls->Add(this->btnFindSlots);
            this->cardNewRes->Location = System::Drawing::Point(40, 115);
            this->cardNewRes->Margin = System::Windows::Forms::Padding(4);
            this->cardNewRes->Name = L"cardNewRes";
            this->cardNewRes->Size = System::Drawing::Size(650, 268);
            this->cardNewRes->TabIndex = 2;
            this->cardNewRes->Tag = L"panel";
            // 
            // lblNewResTitle
            // 
            this->lblNewResTitle->AutoSize = true;
            this->lblNewResTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblNewResTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblNewResTitle->Location = System::Drawing::Point(22, 18);
            this->lblNewResTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblNewResTitle->Name = L"lblNewResTitle";
            this->lblNewResTitle->Size = System::Drawing::Size(172, 28);
            this->lblNewResTitle->TabIndex = 0;
            this->lblNewResTitle->Text = L"Yeni rezervasyon";
            // 
            // lblResType
            // 
            this->lblResType->AutoSize = true;
            this->lblResType->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblResType->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblResType->Location = System::Drawing::Point(22, 58);
            this->lblResType->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblResType->Name = L"lblResType";
            this->lblResType->Size = System::Drawing::Size(69, 20);
            this->lblResType->TabIndex = 1;
            this->lblResType->Text = L"Alan türü";
            // 
            // cmbResType
            // 
            this->cmbResType->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cmbResType->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->cmbResType->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->cmbResType->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->cmbResType->FormattingEnabled = true;
            this->cmbResType->Items->AddRange(gcnew cli::array< System::Object^  >(6) {
                L"Derslik", L"Kütüphane masası", L"Grup odası",
                    L"Spor sahası", L"Otopark", L"Yemekhane"
            });
            this->cmbResType->Location = System::Drawing::Point(22, 82);
            this->cmbResType->Margin = System::Windows::Forms::Padding(4);
            this->cmbResType->Name = L"cmbResType";
            this->cmbResType->Size = System::Drawing::Size(186, 31);
            this->cmbResType->TabIndex = 2;
            // 
            // lblResDate
            // 
            this->lblResDate->AutoSize = true;
            this->lblResDate->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblResDate->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblResDate->Location = System::Drawing::Point(225, 58);
            this->lblResDate->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblResDate->Name = L"lblResDate";
            this->lblResDate->Size = System::Drawing::Size(192, 20);
            this->lblResDate->TabIndex = 3;
            this->lblResDate->Text = L"Gün (en fazla 7 gün sonrası)";
            // 
            // dtpResDate
            // 
            this->dtpResDate->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->dtpResDate->Format = System::Windows::Forms::DateTimePickerFormat::Short;
            this->dtpResDate->Location = System::Drawing::Point(225, 82);
            this->dtpResDate->Margin = System::Windows::Forms::Padding(4);
            this->dtpResDate->Name = L"dtpResDate";
            this->dtpResDate->Size = System::Drawing::Size(186, 30);
            this->dtpResDate->TabIndex = 4;
            // 
            // lblResTime
            // 
            this->lblResTime->AutoSize = true;
            this->lblResTime->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblResTime->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblResTime->Location = System::Drawing::Point(428, 58);
            this->lblResTime->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblResTime->Name = L"lblResTime";
            this->lblResTime->Size = System::Drawing::Size(88, 20);
            this->lblResTime->TabIndex = 5;
            this->lblResTime->Text = L"Saat ve süre";
            // 
            // cmbResStart
            // 
            this->cmbResStart->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cmbResStart->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->cmbResStart->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->cmbResStart->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->cmbResStart->FormattingEnabled = true;
            this->cmbResStart->Items->AddRange(gcnew cli::array< System::Object^  >(14) {
                L"08:00", L"09:00", L"10:00", L"11:00", L"12:00",
                    L"13:00", L"14:00", L"15:00", L"16:00", L"17:00", L"18:00", L"19:00", L"20:00", L"21:00"
            });
            this->cmbResStart->Location = System::Drawing::Point(428, 82);
            this->cmbResStart->Margin = System::Windows::Forms::Padding(4);
            this->cmbResStart->Name = L"cmbResStart";
            this->cmbResStart->Size = System::Drawing::Size(94, 31);
            this->cmbResStart->TabIndex = 6;
            // 
            // cmbResDuration
            // 
            this->cmbResDuration->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cmbResDuration->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->cmbResDuration->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->cmbResDuration->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->cmbResDuration->FormattingEnabled = true;
            this->cmbResDuration->Items->AddRange(gcnew cli::array< System::Object^  >(4) { L"1 saat", L"2 saat", L"3 saat", L"4 saat" });
            this->cmbResDuration->Location = System::Drawing::Point(532, 82);
            this->cmbResDuration->Margin = System::Windows::Forms::Padding(4);
            this->cmbResDuration->Name = L"cmbResDuration";
            this->cmbResDuration->Size = System::Drawing::Size(94, 31);
            this->cmbResDuration->TabIndex = 7;
            // 
            // lblNoise
            // 
            this->lblNoise->AutoSize = true;
            this->lblNoise->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblNoise->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblNoise->Location = System::Drawing::Point(22, 130);
            this->lblNoise->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblNoise->Name = L"lblNoise";
            this->lblNoise->Size = System::Drawing::Size(51, 20);
            this->lblNoise->TabIndex = 8;
            this->lblNoise->Text = L"Ortam";
            // 
            // rdoQuiet
            // 
            this->rdoQuiet->Appearance = System::Windows::Forms::Appearance::Button;
            this->rdoQuiet->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->rdoQuiet->Checked = true;
            this->rdoQuiet->Cursor = System::Windows::Forms::Cursors::Hand;
            this->rdoQuiet->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(221)),
                static_cast<System::Int32>(static_cast<System::Byte>(214)), static_cast<System::Int32>(static_cast<System::Byte>(250)));
            this->rdoQuiet->FlatAppearance->CheckedBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(237)),
                static_cast<System::Int32>(static_cast<System::Byte>(233)), static_cast<System::Int32>(static_cast<System::Byte>(254)));
            this->rdoQuiet->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->rdoQuiet->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->rdoQuiet->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(92)), static_cast<System::Int32>(static_cast<System::Byte>(78)),
                static_cast<System::Int32>(static_cast<System::Byte>(200)));
            this->rdoQuiet->Location = System::Drawing::Point(22, 155);
            this->rdoQuiet->Margin = System::Windows::Forms::Padding(4);
            this->rdoQuiet->Name = L"rdoQuiet";
            this->rdoQuiet->Size = System::Drawing::Size(112, 38);
            this->rdoQuiet->TabIndex = 9;
            this->rdoQuiet->TabStop = true;
            this->rdoQuiet->Tag = L"btn";
            this->rdoQuiet->Text = L"Sessiz";
            this->rdoQuiet->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            this->rdoQuiet->UseVisualStyleBackColor = false;
            // 
            // rdoWhisper
            // 
            this->rdoWhisper->Appearance = System::Windows::Forms::Appearance::Button;
            this->rdoWhisper->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->rdoWhisper->Cursor = System::Windows::Forms::Cursors::Hand;
            this->rdoWhisper->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(221)),
                static_cast<System::Int32>(static_cast<System::Byte>(214)), static_cast<System::Int32>(static_cast<System::Byte>(250)));
            this->rdoWhisper->FlatAppearance->CheckedBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(237)),
                static_cast<System::Int32>(static_cast<System::Byte>(233)), static_cast<System::Int32>(static_cast<System::Byte>(254)));
            this->rdoWhisper->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->rdoWhisper->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->rdoWhisper->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(92)), static_cast<System::Int32>(static_cast<System::Byte>(78)),
                static_cast<System::Int32>(static_cast<System::Byte>(200)));
            this->rdoWhisper->Location = System::Drawing::Point(140, 155);
            this->rdoWhisper->Margin = System::Windows::Forms::Padding(4);
            this->rdoWhisper->Name = L"rdoWhisper";
            this->rdoWhisper->Size = System::Drawing::Size(112, 38);
            this->rdoWhisper->TabIndex = 10;
            this->rdoWhisper->TabStop = true;
            this->rdoWhisper->Tag = L"btn";
            this->rdoWhisper->Text = L"Fısıltı";
            this->rdoWhisper->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            this->rdoWhisper->UseVisualStyleBackColor = false;
            // 
            // rdoGroup
            // 
            this->rdoGroup->Appearance = System::Windows::Forms::Appearance::Button;
            this->rdoGroup->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->rdoGroup->Cursor = System::Windows::Forms::Cursors::Hand;
            this->rdoGroup->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(221)),
                static_cast<System::Int32>(static_cast<System::Byte>(214)), static_cast<System::Int32>(static_cast<System::Byte>(250)));
            this->rdoGroup->FlatAppearance->CheckedBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(237)),
                static_cast<System::Int32>(static_cast<System::Byte>(233)), static_cast<System::Int32>(static_cast<System::Byte>(254)));
            this->rdoGroup->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->rdoGroup->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->rdoGroup->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(92)), static_cast<System::Int32>(static_cast<System::Byte>(78)),
                static_cast<System::Int32>(static_cast<System::Byte>(200)));
            this->rdoGroup->Location = System::Drawing::Point(258, 155);
            this->rdoGroup->Margin = System::Windows::Forms::Padding(4);
            this->rdoGroup->Name = L"rdoGroup";
            this->rdoGroup->Size = System::Drawing::Size(112, 38);
            this->rdoGroup->TabIndex = 11;
            this->rdoGroup->TabStop = true;
            this->rdoGroup->Tag = L"btn";
            this->rdoGroup->Text = L"Grup";
            this->rdoGroup->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            this->rdoGroup->UseVisualStyleBackColor = false;
            // 
            // chkResOutlet
            // 
            this->chkResOutlet->AutoSize = true;
            this->chkResOutlet->Cursor = System::Windows::Forms::Cursors::Hand;
            this->chkResOutlet->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->chkResOutlet->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->chkResOutlet->Location = System::Drawing::Point(400, 162);
            this->chkResOutlet->Margin = System::Windows::Forms::Padding(4);
            this->chkResOutlet->Name = L"chkResOutlet";
            this->chkResOutlet->Size = System::Drawing::Size(55, 24);
            this->chkResOutlet->TabIndex = 14;
            this->chkResOutlet->Text = L"Priz";
            this->chkResOutlet->UseVisualStyleBackColor = true;
            // 
            // chkResWindow
            // 
            this->chkResWindow->AutoSize = true;
            this->chkResWindow->Cursor = System::Windows::Forms::Cursors::Hand;
            this->chkResWindow->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->chkResWindow->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->chkResWindow->Location = System::Drawing::Point(480, 162);
            this->chkResWindow->Margin = System::Windows::Forms::Padding(4);
            this->chkResWindow->Name = L"chkResWindow";
            this->chkResWindow->Size = System::Drawing::Size(82, 24);
            this->chkResWindow->TabIndex = 15;
            this->chkResWindow->Text = L"Pencere";
            this->chkResWindow->UseVisualStyleBackColor = true;
            // 
            // btnFindSlots
            // 
            this->btnFindSlots->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)), static_cast<System::Int32>(static_cast<System::Byte>(118)),
                static_cast<System::Int32>(static_cast<System::Byte>(108)));
            this->btnFindSlots->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnFindSlots->FlatAppearance->BorderSize = 0;
            this->btnFindSlots->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnFindSlots->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnFindSlots->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnFindSlots->Location = System::Drawing::Point(22, 210);
            this->btnFindSlots->Margin = System::Windows::Forms::Padding(4);
            this->btnFindSlots->Name = L"btnFindSlots";
            this->btnFindSlots->Size = System::Drawing::Size(604, 45);
            this->btnFindSlots->TabIndex = 17;
            this->btnFindSlots->Tag = L"btn";
            this->btnFindSlots->Text = L"Uygun Yer Bul";
            this->btnFindSlots->UseMnemonic = false;
            this->btnFindSlots->UseVisualStyleBackColor = false;
            // 
            // cardMyRes
            // 
            this->cardMyRes->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardMyRes->Controls->Add(this->lblMyResTitle);
            this->cardMyRes->Controls->Add(this->rdoResUpcoming);
            this->cardMyRes->Controls->Add(this->rdoResPast);
            this->cardMyRes->Controls->Add(this->dgvMyReservations);
            this->cardMyRes->Location = System::Drawing::Point(40, 398);
            this->cardMyRes->Margin = System::Windows::Forms::Padding(4);
            this->cardMyRes->Name = L"cardMyRes";
            this->cardMyRes->Size = System::Drawing::Size(650, 342);
            this->cardMyRes->TabIndex = 3;
            this->cardMyRes->Tag = L"panel";
            // 
            // lblMyResTitle
            // 
            this->lblMyResTitle->AutoSize = true;
            this->lblMyResTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblMyResTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblMyResTitle->Location = System::Drawing::Point(22, 18);
            this->lblMyResTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblMyResTitle->Name = L"lblMyResTitle";
            this->lblMyResTitle->Size = System::Drawing::Size(196, 28);
            this->lblMyResTitle->TabIndex = 0;
            this->lblMyResTitle->Text = L"Rezervasyon listem";
            // 
            // rdoResUpcoming
            // 
            this->rdoResUpcoming->Appearance = System::Windows::Forms::Appearance::Button;
            this->rdoResUpcoming->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->rdoResUpcoming->Checked = true;
            this->rdoResUpcoming->Cursor = System::Windows::Forms::Cursors::Hand;
            this->rdoResUpcoming->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(221)),
                static_cast<System::Int32>(static_cast<System::Byte>(214)), static_cast<System::Int32>(static_cast<System::Byte>(250)));
            this->rdoResUpcoming->FlatAppearance->CheckedBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(237)),
                static_cast<System::Int32>(static_cast<System::Byte>(233)), static_cast<System::Int32>(static_cast<System::Byte>(254)));
            this->rdoResUpcoming->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->rdoResUpcoming->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->rdoResUpcoming->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(92)), static_cast<System::Int32>(static_cast<System::Byte>(78)),
                static_cast<System::Int32>(static_cast<System::Byte>(200)));
            this->rdoResUpcoming->Location = System::Drawing::Point(375, 12);
            this->rdoResUpcoming->Margin = System::Windows::Forms::Padding(4);
            this->rdoResUpcoming->Name = L"rdoResUpcoming";
            this->rdoResUpcoming->Size = System::Drawing::Size(125, 35);
            this->rdoResUpcoming->TabIndex = 1;
            this->rdoResUpcoming->TabStop = true;
            this->rdoResUpcoming->Tag = L"btn";
            this->rdoResUpcoming->Text = L"Yaklaşan";
            this->rdoResUpcoming->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            this->rdoResUpcoming->UseVisualStyleBackColor = false;
            // 
            // rdoResPast
            // 
            this->rdoResPast->Appearance = System::Windows::Forms::Appearance::Button;
            this->rdoResPast->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->rdoResPast->Cursor = System::Windows::Forms::Cursors::Hand;
            this->rdoResPast->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(221)),
                static_cast<System::Int32>(static_cast<System::Byte>(214)), static_cast<System::Int32>(static_cast<System::Byte>(250)));
            this->rdoResPast->FlatAppearance->CheckedBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(237)),
                static_cast<System::Int32>(static_cast<System::Byte>(233)), static_cast<System::Int32>(static_cast<System::Byte>(254)));
            this->rdoResPast->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->rdoResPast->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->rdoResPast->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(92)), static_cast<System::Int32>(static_cast<System::Byte>(78)),
                static_cast<System::Int32>(static_cast<System::Byte>(200)));
            this->rdoResPast->Location = System::Drawing::Point(505, 12);
            this->rdoResPast->Margin = System::Windows::Forms::Padding(4);
            this->rdoResPast->Name = L"rdoResPast";
            this->rdoResPast->Size = System::Drawing::Size(125, 35);
            this->rdoResPast->TabIndex = 2;
            this->rdoResPast->TabStop = true;
            this->rdoResPast->Tag = L"btn";
            this->rdoResPast->Text = L"Geçmiş";
            this->rdoResPast->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            this->rdoResPast->UseVisualStyleBackColor = false;
            // 
            // dgvMyReservations
            // 
            this->dgvMyReservations->AllowUserToAddRows = false;
            this->dgvMyReservations->AllowUserToDeleteRows = false;
            this->dgvMyReservations->AllowUserToResizeRows = false;
            this->dgvMyReservations->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
            this->dgvMyReservations->BackgroundColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->dgvMyReservations->BorderStyle = System::Windows::Forms::BorderStyle::None;
            this->dgvMyReservations->ColumnHeadersHeight = 34;
            this->dgvMyReservations->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
            this->dgvMyReservations->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(4) {
                this->colMyPlace,
                    this->colMyDay, this->colMyTime, this->colMyStatus
            });
            this->dgvMyReservations->Location = System::Drawing::Point(15, 62);
            this->dgvMyReservations->Margin = System::Windows::Forms::Padding(4);
            this->dgvMyReservations->MultiSelect = false;
            this->dgvMyReservations->Name = L"dgvMyReservations";
            this->dgvMyReservations->ReadOnly = true;
            this->dgvMyReservations->RowHeadersVisible = false;
            this->dgvMyReservations->RowHeadersWidth = 51;
            this->dgvMyReservations->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->dgvMyReservations->Size = System::Drawing::Size(620, 265);
            this->dgvMyReservations->TabIndex = 3;
            // 
            // colMyPlace
            // 
            this->colMyPlace->FillWeight = 38;
            this->colMyPlace->HeaderText = L"Alan";
            this->colMyPlace->MinimumWidth = 6;
            this->colMyPlace->Name = L"colMyPlace";
            this->colMyPlace->ReadOnly = true;
            // 
            // colMyDay
            // 
            this->colMyDay->FillWeight = 20;
            this->colMyDay->HeaderText = L"Gün";
            this->colMyDay->MinimumWidth = 6;
            this->colMyDay->Name = L"colMyDay";
            this->colMyDay->ReadOnly = true;
            // 
            // colMyTime
            // 
            this->colMyTime->FillWeight = 20;
            this->colMyTime->HeaderText = L"Saat";
            this->colMyTime->MinimumWidth = 6;
            this->colMyTime->Name = L"colMyTime";
            this->colMyTime->ReadOnly = true;
            // 
            // colMyStatus
            // 
            this->colMyStatus->FillWeight = 22;
            this->colMyStatus->HeaderText = L"Durum";
            this->colMyStatus->MinimumWidth = 6;
            this->colMyStatus->Name = L"colMyStatus";
            this->colMyStatus->ReadOnly = true;
            // 
            // cardCheckIn
            // 
            this->cardCheckIn->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardCheckIn->Controls->Add(this->lblCheckInTitle);
            this->cardCheckIn->Controls->Add(this->lblCheckInPlace);
            this->cardCheckIn->Controls->Add(this->panelQr);
            this->cardCheckIn->Controls->Add(this->lblCheckInPinCaption);
            this->cardCheckIn->Controls->Add(this->lblCheckInPinValue);
            this->cardCheckIn->Controls->Add(this->lblCheckInCountdown);
            this->cardCheckIn->Controls->Add(this->btnDoCheckIn);
            this->cardCheckIn->Controls->Add(this->btnExtendRes);
            this->cardCheckIn->Controls->Add(this->btnCancelSelected);
            this->cardCheckIn->Location = System::Drawing::Point(710, 115);
            this->cardCheckIn->Margin = System::Windows::Forms::Padding(4);
            this->cardCheckIn->Name = L"cardCheckIn";
            this->cardCheckIn->Size = System::Drawing::Size(375, 625);
            this->cardCheckIn->TabIndex = 4;
            this->cardCheckIn->Tag = L"panel";
            // 
            // lblCheckInTitle
            // 
            this->lblCheckInTitle->AutoSize = true;
            this->lblCheckInTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblCheckInTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblCheckInTitle->Location = System::Drawing::Point(22, 18);
            this->lblCheckInTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblCheckInTitle->Name = L"lblCheckInTitle";
            this->lblCheckInTitle->Size = System::Drawing::Size(183, 28);
            this->lblCheckInTitle->TabIndex = 0;
            this->lblCheckInTitle->Text = L"Seçili rezervasyon";
            // 
            // lblCheckInPlace
            // 
            this->lblCheckInPlace->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblCheckInPlace->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblCheckInPlace->Location = System::Drawing::Point(22, 52);
            this->lblCheckInPlace->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblCheckInPlace->Name = L"lblCheckInPlace";
            this->lblCheckInPlace->Size = System::Drawing::Size(330, 25);
            this->lblCheckInPlace->TabIndex = 1;
            this->lblCheckInPlace->Text = L"Seçili rezervasyon yok";
            // 
            // panelQr
            // 
            this->panelQr->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->panelQr->Location = System::Drawing::Point(57, 92);
            this->panelQr->Margin = System::Windows::Forms::Padding(4);
            this->panelQr->Name = L"panelQr";
            this->panelQr->Size = System::Drawing::Size(260, 260);
            this->panelQr->TabIndex = 2;
            // 
            // lblCheckInPinCaption
            // 
            this->lblCheckInPinCaption->AutoSize = true;
            this->lblCheckInPinCaption->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblCheckInPinCaption->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)),
                static_cast<System::Int32>(static_cast<System::Byte>(98)), static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblCheckInPinCaption->Location = System::Drawing::Point(22, 368);
            this->lblCheckInPinCaption->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblCheckInPinCaption->Name = L"lblCheckInPinCaption";
            this->lblCheckInPinCaption->Size = System::Drawing::Size(66, 20);
            this->lblCheckInPinCaption->TabIndex = 3;
            this->lblCheckInPinCaption->Text = L"veya PIN";
            // 
            // lblCheckInPinValue
            // 
            this->lblCheckInPinValue->AutoSize = true;
            this->lblCheckInPinValue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 20, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblCheckInPinValue->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)),
                static_cast<System::Int32>(static_cast<System::Byte>(118)), static_cast<System::Int32>(static_cast<System::Byte>(108)));
            this->lblCheckInPinValue->Location = System::Drawing::Point(18, 390);
            this->lblCheckInPinValue->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblCheckInPinValue->Name = L"lblCheckInPinValue";
            this->lblCheckInPinValue->Size = System::Drawing::Size(115, 46);
            this->lblCheckInPinValue->TabIndex = 4;
            this->lblCheckInPinValue->Text = L"– – – –";
            // 
            // lblCheckInCountdown
            // 
            this->lblCheckInCountdown->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblCheckInCountdown->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(201)),
                static_cast<System::Int32>(static_cast<System::Byte>(79)), static_cast<System::Int32>(static_cast<System::Byte>(42)));
            this->lblCheckInCountdown->Location = System::Drawing::Point(200, 370);
            this->lblCheckInCountdown->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblCheckInCountdown->Name = L"lblCheckInCountdown";
            this->lblCheckInCountdown->Size = System::Drawing::Size(160, 60);
            this->lblCheckInCountdown->TabIndex = 5;
            // 
            // btnDoCheckIn
            // 
            this->btnDoCheckIn->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)), static_cast<System::Int32>(static_cast<System::Byte>(118)),
                static_cast<System::Int32>(static_cast<System::Byte>(108)));
            this->btnDoCheckIn->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnDoCheckIn->FlatAppearance->BorderSize = 0;
            this->btnDoCheckIn->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnDoCheckIn->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnDoCheckIn->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnDoCheckIn->Location = System::Drawing::Point(22, 450);
            this->btnDoCheckIn->Margin = System::Windows::Forms::Padding(4);
            this->btnDoCheckIn->Name = L"btnDoCheckIn";
            this->btnDoCheckIn->Size = System::Drawing::Size(330, 48);
            this->btnDoCheckIn->TabIndex = 6;
            this->btnDoCheckIn->Tag = L"btn";
            this->btnDoCheckIn->Text = L"Check-in Yap";
            this->btnDoCheckIn->UseMnemonic = false;
            this->btnDoCheckIn->UseVisualStyleBackColor = false;
            // 
            // btnExtendRes
            // 
            this->btnExtendRes->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(237)), static_cast<System::Int32>(static_cast<System::Byte>(233)),
                static_cast<System::Int32>(static_cast<System::Byte>(254)));
            this->btnExtendRes->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnExtendRes->FlatAppearance->BorderSize = 0;
            this->btnExtendRes->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnExtendRes->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnExtendRes->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(92)), static_cast<System::Int32>(static_cast<System::Byte>(78)),
                static_cast<System::Int32>(static_cast<System::Byte>(200)));
            this->btnExtendRes->Location = System::Drawing::Point(22, 510);
            this->btnExtendRes->Margin = System::Windows::Forms::Padding(4);
            this->btnExtendRes->Name = L"btnExtendRes";
            this->btnExtendRes->Size = System::Drawing::Size(160, 42);
            this->btnExtendRes->TabIndex = 1;
            this->btnExtendRes->Tag = L"btn";
            this->btnExtendRes->Text = L"+30 dk Uzat";
            this->btnExtendRes->UseMnemonic = false;
            this->btnExtendRes->UseVisualStyleBackColor = false;
            // 
            // btnCancelSelected
            // 
            this->btnCancelSelected->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(238)), static_cast<System::Int32>(static_cast<System::Byte>(232)));
            this->btnCancelSelected->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnCancelSelected->FlatAppearance->BorderSize = 0;
            this->btnCancelSelected->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnCancelSelected->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnCancelSelected->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(201)),
                static_cast<System::Int32>(static_cast<System::Byte>(79)), static_cast<System::Int32>(static_cast<System::Byte>(42)));
            this->btnCancelSelected->Location = System::Drawing::Point(192, 510);
            this->btnCancelSelected->Margin = System::Windows::Forms::Padding(4);
            this->btnCancelSelected->Name = L"btnCancelSelected";
            this->btnCancelSelected->Size = System::Drawing::Size(160, 42);
            this->btnCancelSelected->TabIndex = 2;
            this->btnCancelSelected->Tag = L"btn";
            this->btnCancelSelected->Text = L"İptal Et";
            this->btnCancelSelected->UseMnemonic = false;
            this->btnCancelSelected->UseVisualStyleBackColor = false;
            // 
            // cardTrust
            // 
            this->cardTrust->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardTrust->Controls->Add(this->lblTrustTitle);
            this->cardTrust->Controls->Add(this->ringTrust);
            this->cardTrust->Controls->Add(this->lblTrustRules);
            this->cardTrust->Location = System::Drawing::Point(1105, 115);
            this->cardTrust->Margin = System::Windows::Forms::Padding(4);
            this->cardTrust->Name = L"cardTrust";
            this->cardTrust->Size = System::Drawing::Size(345, 192);
            this->cardTrust->TabIndex = 6;
            this->cardTrust->Tag = L"panel";
            // 
            // lblTrustTitle
            // 
            this->lblTrustTitle->AutoSize = true;
            this->lblTrustTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblTrustTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblTrustTitle->Location = System::Drawing::Point(22, 18);
            this->lblTrustTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblTrustTitle->Name = L"lblTrustTitle";
            this->lblTrustTitle->Size = System::Drawing::Size(143, 28);
            this->lblTrustTitle->TabIndex = 0;
            this->lblTrustTitle->Text = L"Güven puanın";
            // 
            // ringTrust
            // 
            this->ringTrust->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->ringTrust->Location = System::Drawing::Point(18, 50);
            this->ringTrust->Margin = System::Windows::Forms::Padding(4);
            this->ringTrust->Name = L"ringTrust";
            this->ringTrust->Size = System::Drawing::Size(125, 125);
            this->ringTrust->TabIndex = 1;
            // 
            // lblTrustRules
            // 
            this->lblTrustRules->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblTrustRules->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblTrustRules->Location = System::Drawing::Point(152, 58);
            this->lblTrustRules->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblTrustRules->Name = L"lblTrustRules";
            this->lblTrustRules->Size = System::Drawing::Size(180, 120);
            this->lblTrustRules->TabIndex = 2;
            this->lblTrustRules->Text = L"Check-in: +5\r\nGelmeme: −15\r\n40 altında yoğun\r\nsaatler kapanır.";
            // 
            // cardWaitlist
            // 
            this->cardWaitlist->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardWaitlist->Controls->Add(this->lblWaitlistTitle);
            this->cardWaitlist->Controls->Add(this->lblWaitlistItem);
            this->cardWaitlist->Controls->Add(this->lblWaitlistPos);
            this->cardWaitlist->Controls->Add(this->btnLeaveWaitlist);
            this->cardWaitlist->Location = System::Drawing::Point(1105, 322);
            this->cardWaitlist->Margin = System::Windows::Forms::Padding(4);
            this->cardWaitlist->Name = L"cardWaitlist";
            this->cardWaitlist->Size = System::Drawing::Size(345, 188);
            this->cardWaitlist->TabIndex = 7;
            this->cardWaitlist->Tag = L"panel";
            // 
            // lblWaitlistTitle
            // 
            this->lblWaitlistTitle->AutoSize = true;
            this->lblWaitlistTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblWaitlistTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblWaitlistTitle->Location = System::Drawing::Point(22, 18);
            this->lblWaitlistTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblWaitlistTitle->Name = L"lblWaitlistTitle";
            this->lblWaitlistTitle->Size = System::Drawing::Size(157, 28);
            this->lblWaitlistTitle->TabIndex = 0;
            this->lblWaitlistTitle->Text = L"Bekleme listem";
            // 
            // lblWaitlistItem
            // 
            this->lblWaitlistItem->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblWaitlistItem->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblWaitlistItem->Location = System::Drawing::Point(22, 55);
            this->lblWaitlistItem->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblWaitlistItem->Name = L"lblWaitlistItem";
            this->lblWaitlistItem->Size = System::Drawing::Size(300, 25);
            this->lblWaitlistItem->TabIndex = 1;
            this->lblWaitlistItem->Text = L"Bekleme listen boş.";
            // 
            // lblWaitlistPos
            // 
            this->lblWaitlistPos->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblWaitlistPos->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(92)), static_cast<System::Int32>(static_cast<System::Byte>(78)),
                static_cast<System::Int32>(static_cast<System::Byte>(200)));
            this->lblWaitlistPos->Location = System::Drawing::Point(22, 82);
            this->lblWaitlistPos->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblWaitlistPos->Name = L"lblWaitlistPos";
            this->lblWaitlistPos->Size = System::Drawing::Size(300, 25);
            this->lblWaitlistPos->TabIndex = 2;
            // 
            // btnLeaveWaitlist
            // 
            this->btnLeaveWaitlist->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(237)),
                static_cast<System::Int32>(static_cast<System::Byte>(233)), static_cast<System::Int32>(static_cast<System::Byte>(254)));
            this->btnLeaveWaitlist->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnLeaveWaitlist->FlatAppearance->BorderSize = 0;
            this->btnLeaveWaitlist->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnLeaveWaitlist->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnLeaveWaitlist->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(92)), static_cast<System::Int32>(static_cast<System::Byte>(78)),
                static_cast<System::Int32>(static_cast<System::Byte>(200)));
            this->btnLeaveWaitlist->Location = System::Drawing::Point(22, 125);
            this->btnLeaveWaitlist->Margin = System::Windows::Forms::Padding(4);
            this->btnLeaveWaitlist->Name = L"btnLeaveWaitlist";
            this->btnLeaveWaitlist->Size = System::Drawing::Size(300, 42);
            this->btnLeaveWaitlist->TabIndex = 3;
            this->btnLeaveWaitlist->Tag = L"btn";
            this->btnLeaveWaitlist->Text = L"Sıradan Çık";
            this->btnLeaveWaitlist->UseMnemonic = false;
            this->btnLeaveWaitlist->UseVisualStyleBackColor = false;
            // 
            // cardGhost
            // 
            this->cardGhost->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardGhost->Controls->Add(this->lblGhostTitle);
            this->cardGhost->Controls->Add(this->lblGhostInfo);
            this->cardGhost->Controls->Add(this->txtGhostCode);
            this->cardGhost->Controls->Add(this->btnReportGhost);
            this->cardGhost->Location = System::Drawing::Point(1105, 525);
            this->cardGhost->Margin = System::Windows::Forms::Padding(4);
            this->cardGhost->Name = L"cardGhost";
            this->cardGhost->Size = System::Drawing::Size(345, 215);
            this->cardGhost->TabIndex = 8;
            this->cardGhost->Tag = L"panel";
            // 
            // lblGhostTitle
            // 
            this->lblGhostTitle->AutoSize = true;
            this->lblGhostTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblGhostTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblGhostTitle->Location = System::Drawing::Point(22, 18);
            this->lblGhostTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblGhostTitle->Name = L"lblGhostTitle";
            this->lblGhostTitle->Size = System::Drawing::Size(196, 28);
            this->lblGhostTitle->TabIndex = 0;
            this->lblGhostTitle->Text = L"Hayalet masa bildir";
            // 
            // lblGhostInfo
            // 
            this->lblGhostInfo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblGhostInfo->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblGhostInfo->Location = System::Drawing::Point(22, 50);
            this->lblGhostInfo->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblGhostInfo->Name = L"lblGhostInfo";
            this->lblGhostInfo->Size = System::Drawing::Size(300, 45);
            this->lblGhostInfo->TabIndex = 1;
            this->lblGhostInfo->Text = L"Rezerveli ama boş ya da amaç dışı kullanılan bir yer mi gördün\?";
            // 
            // txtGhostCode
            // 
            this->txtGhostCode->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(250)), static_cast<System::Int32>(static_cast<System::Byte>(249)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->txtGhostCode->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->txtGhostCode->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->txtGhostCode->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->txtGhostCode->Location = System::Drawing::Point(22, 100);
            this->txtGhostCode->Margin = System::Windows::Forms::Padding(4);
            this->txtGhostCode->Name = L"txtGhostCode";
            this->txtGhostCode->Size = System::Drawing::Size(300, 30);
            this->txtGhostCode->TabIndex = 2;
            // 
            // btnReportGhost
            // 
            this->btnReportGhost->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(134)),
                static_cast<System::Int32>(static_cast<System::Byte>(94)));
            this->btnReportGhost->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnReportGhost->FlatAppearance->BorderSize = 0;
            this->btnReportGhost->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnReportGhost->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnReportGhost->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnReportGhost->Location = System::Drawing::Point(22, 150);
            this->btnReportGhost->Margin = System::Windows::Forms::Padding(4);
            this->btnReportGhost->Name = L"btnReportGhost";
            this->btnReportGhost->Size = System::Drawing::Size(300, 45);
            this->btnReportGhost->TabIndex = 4;
            this->btnReportGhost->Tag = L"btn";
            this->btnReportGhost->Text = L"Bildir (10 dk sayaç)";
            this->btnReportGhost->UseMnemonic = false;
            this->btnReportGhost->UseVisualStyleBackColor = false;
            // 
            // tabDeveloper
            // 
            this->tabDeveloper->AutoScroll = true;
            this->tabDeveloper->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(251)),
                static_cast<System::Int32>(static_cast<System::Byte>(244)));
            this->tabDeveloper->Controls->Add(this->lblDevTitle);
            this->tabDeveloper->Controls->Add(this->lblDevInfo);
            this->tabDeveloper->Controls->Add(this->cardBigO);
            this->tabDeveloper->Controls->Add(this->cardRace);
            this->tabDeveloper->Controls->Add(this->cardDsDemo);
            this->tabDeveloper->Controls->Add(this->cardAdmin);
            this->tabDeveloper->Location = System::Drawing::Point(4, 32);
            this->tabDeveloper->Margin = System::Windows::Forms::Padding(4);
            this->tabDeveloper->Name = L"tabDeveloper";
            this->tabDeveloper->Size = System::Drawing::Size(1492, 797);
            this->tabDeveloper->TabIndex = 4;
            this->tabDeveloper->Text = L"Geliştirici";
            // 
            // lblDevTitle
            // 
            this->lblDevTitle->AutoSize = true;
            this->lblDevTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblDevTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblDevTitle->Location = System::Drawing::Point(40, 20);
            this->lblDevTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblDevTitle->Name = L"lblDevTitle";
            this->lblDevTitle->Size = System::Drawing::Size(407, 41);
            this->lblDevTitle->TabIndex = 0;
            this->lblDevTitle->Text = L"Geliştirici ve Yönetim Paneli";
            // 
            // lblDevInfo
            // 
            this->lblDevInfo->AutoSize = true;
            this->lblDevInfo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblDevInfo->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblDevInfo->Location = System::Drawing::Point(42, 72);
            this->lblDevInfo->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblDevInfo->Name = L"lblDevInfo";
            this->lblDevInfo->Size = System::Drawing::Size(512, 20);
            this->lblDevInfo->TabIndex = 1;
            this->lblDevInfo->Text = L"Müşteri bu sekmeyi görmez. Aç/kapat: Ctrl+Shift+D ya da logoya 5 kez tıkla.";
            // 
            // cardBigO
            // 
            this->cardBigO->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardBigO->Controls->Add(this->lblBigOTitle);
            this->cardBigO->Controls->Add(this->dgvBigO);
            this->cardBigO->Location = System::Drawing::Point(40, 115);
            this->cardBigO->Margin = System::Windows::Forms::Padding(4);
            this->cardBigO->Name = L"cardBigO";
            this->cardBigO->Size = System::Drawing::Size(700, 375);
            this->cardBigO->TabIndex = 2;
            this->cardBigO->Tag = L"panel";
            // 
            // lblBigOTitle
            // 
            this->lblBigOTitle->AutoSize = true;
            this->lblBigOTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblBigOTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblBigOTitle->Location = System::Drawing::Point(20, 18);
            this->lblBigOTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblBigOTitle->Name = L"lblBigOTitle";
            this->lblBigOTitle->Size = System::Drawing::Size(404, 28);
            this->lblBigOTitle->TabIndex = 0;
            this->lblBigOTitle->Text = L"Zaman ve uzay karmaşıklığı (canlı ölçüm)";
            // 
            // dgvBigO
            // 
            this->dgvBigO->AllowUserToAddRows = false;
            this->dgvBigO->AllowUserToDeleteRows = false;
            this->dgvBigO->AllowUserToResizeRows = false;
            this->dgvBigO->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
            this->dgvBigO->BackgroundColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->dgvBigO->BorderStyle = System::Windows::Forms::BorderStyle::None;
            this->dgvBigO->ColumnHeadersHeight = 34;
            this->dgvBigO->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
            this->dgvBigO->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(6) {
                this->colOp, this->colDs,
                    this->colAvg, this->colWorst, this->colSpace, this->colMeasured
            });
            this->dgvBigO->Location = System::Drawing::Point(15, 58);
            this->dgvBigO->Margin = System::Windows::Forms::Padding(4);
            this->dgvBigO->MultiSelect = false;
            this->dgvBigO->Name = L"dgvBigO";
            this->dgvBigO->ReadOnly = true;
            this->dgvBigO->RowHeadersVisible = false;
            this->dgvBigO->RowHeadersWidth = 51;
            this->dgvBigO->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->dgvBigO->Size = System::Drawing::Size(670, 302);
            this->dgvBigO->TabIndex = 1;
            // 
            // colOp
            // 
            this->colOp->FillWeight = 26;
            this->colOp->HeaderText = L"İşlem";
            this->colOp->MinimumWidth = 6;
            this->colOp->Name = L"colOp";
            this->colOp->ReadOnly = true;
            // 
            // colDs
            // 
            this->colDs->FillWeight = 22;
            this->colDs->HeaderText = L"Yapı";
            this->colDs->MinimumWidth = 6;
            this->colDs->Name = L"colDs";
            this->colDs->ReadOnly = true;
            // 
            // colAvg
            // 
            this->colAvg->FillWeight = 16;
            this->colAvg->HeaderText = L"Ortalama";
            this->colAvg->MinimumWidth = 6;
            this->colAvg->Name = L"colAvg";
            this->colAvg->ReadOnly = true;
            // 
            // colWorst
            // 
            this->colWorst->FillWeight = 16;
            this->colWorst->HeaderText = L"En kötü";
            this->colWorst->MinimumWidth = 6;
            this->colWorst->Name = L"colWorst";
            this->colWorst->ReadOnly = true;
            // 
            // colSpace
            // 
            this->colSpace->FillWeight = 10;
            this->colSpace->HeaderText = L"Uzay";
            this->colSpace->MinimumWidth = 6;
            this->colSpace->Name = L"colSpace";
            this->colSpace->ReadOnly = true;
            // 
            // colMeasured
            // 
            this->colMeasured->FillWeight = 22;
            this->colMeasured->HeaderText = L"Son ölçüm";
            this->colMeasured->MinimumWidth = 6;
            this->colMeasured->Name = L"colMeasured";
            this->colMeasured->ReadOnly = true;
            // 
            // cardRace
            // 
            this->cardRace->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardRace->Controls->Add(this->lblRaceTitle);
            this->cardRace->Controls->Add(this->cmbRaceSize);
            this->cardRace->Controls->Add(this->cmbRaceData);
            this->cardRace->Controls->Add(this->btnRunRace);
            this->cardRace->Controls->Add(this->panelRaceChart);
            this->cardRace->Location = System::Drawing::Point(40, 505);
            this->cardRace->Margin = System::Windows::Forms::Padding(4);
            this->cardRace->Name = L"cardRace";
            this->cardRace->Size = System::Drawing::Size(700, 235);
            this->cardRace->TabIndex = 3;
            this->cardRace->Tag = L"panel";
            // 
            // lblRaceTitle
            // 
            this->lblRaceTitle->AutoSize = true;
            this->lblRaceTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblRaceTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblRaceTitle->Location = System::Drawing::Point(20, 18);
            this->lblRaceTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblRaceTitle->Name = L"lblRaceTitle";
            this->lblRaceTitle->Size = System::Drawing::Size(151, 28);
            this->lblRaceTitle->TabIndex = 0;
            this->lblRaceTitle->Text = L"Sıralama yarışı";
            // 
            // cmbRaceSize
            // 
            this->cmbRaceSize->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cmbRaceSize->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->cmbRaceSize->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->cmbRaceSize->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->cmbRaceSize->FormattingEnabled = true;
            this->cmbRaceSize->Items->AddRange(gcnew cli::array< System::Object^  >(3) { L"1.000", L"10.000", L"100.000" });
            this->cmbRaceSize->Location = System::Drawing::Point(20, 58);
            this->cmbRaceSize->Margin = System::Windows::Forms::Padding(4);
            this->cmbRaceSize->Name = L"cmbRaceSize";
            this->cmbRaceSize->Size = System::Drawing::Size(136, 31);
            this->cmbRaceSize->TabIndex = 1;
            // 
            // cmbRaceData
            // 
            this->cmbRaceData->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cmbRaceData->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->cmbRaceData->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->cmbRaceData->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->cmbRaceData->FormattingEnabled = true;
            this->cmbRaceData->Items->AddRange(gcnew cli::array< System::Object^  >(3) { L"Rastgele", L"Sıralı", L"Hepsi aynı" });
            this->cmbRaceData->Location = System::Drawing::Point(168, 58);
            this->cmbRaceData->Margin = System::Windows::Forms::Padding(4);
            this->cmbRaceData->Name = L"cmbRaceData";
            this->cmbRaceData->Size = System::Drawing::Size(174, 31);
            this->cmbRaceData->TabIndex = 2;
            // 
            // btnRunRace
            // 
            this->btnRunRace->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)), static_cast<System::Int32>(static_cast<System::Byte>(118)),
                static_cast<System::Int32>(static_cast<System::Byte>(108)));
            this->btnRunRace->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnRunRace->FlatAppearance->BorderSize = 0;
            this->btnRunRace->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnRunRace->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnRunRace->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnRunRace->Location = System::Drawing::Point(355, 55);
            this->btnRunRace->Margin = System::Windows::Forms::Padding(4);
            this->btnRunRace->Name = L"btnRunRace";
            this->btnRunRace->Size = System::Drawing::Size(162, 40);
            this->btnRunRace->TabIndex = 3;
            this->btnRunRace->Tag = L"btn";
            this->btnRunRace->Text = L"Yarışı Başlat";
            this->btnRunRace->UseMnemonic = false;
            this->btnRunRace->UseVisualStyleBackColor = false;
            // 
            // panelRaceChart
            // 
            this->panelRaceChart->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->panelRaceChart->Location = System::Drawing::Point(20, 108);
            this->panelRaceChart->Margin = System::Windows::Forms::Padding(4);
            this->panelRaceChart->Name = L"panelRaceChart";
            this->panelRaceChart->Size = System::Drawing::Size(660, 115);
            this->panelRaceChart->TabIndex = 4;
            // 
            // cardDsDemo
            // 
            this->cardDsDemo->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardDsDemo->Controls->Add(this->lblDsDemoTitle);
            this->cardDsDemo->Controls->Add(this->btnAvlTest);
            this->cardDsDemo->Controls->Add(this->btnTrieTest);
            this->cardDsDemo->Controls->Add(this->btnDijkstraTest);
            this->cardDsDemo->Controls->Add(this->lblDsDemoResult);
            this->cardDsDemo->Location = System::Drawing::Point(760, 115);
            this->cardDsDemo->Margin = System::Windows::Forms::Padding(4);
            this->cardDsDemo->Name = L"cardDsDemo";
            this->cardDsDemo->Size = System::Drawing::Size(690, 215);
            this->cardDsDemo->TabIndex = 4;
            this->cardDsDemo->Tag = L"panel";
            // 
            // lblDsDemoTitle
            // 
            this->lblDsDemoTitle->AutoSize = true;
            this->lblDsDemoTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblDsDemoTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblDsDemoTitle->Location = System::Drawing::Point(20, 18);
            this->lblDsDemoTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblDsDemoTitle->Name = L"lblDsDemoTitle";
            this->lblDsDemoTitle->Size = System::Drawing::Size(183, 28);
            this->lblDsDemoTitle->TabIndex = 0;
            this->lblDsDemoTitle->Text = L"Veri yapısı testleri";
            // 
            // btnAvlTest
            // 
            this->btnAvlTest->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(237)), static_cast<System::Int32>(static_cast<System::Byte>(233)),
                static_cast<System::Int32>(static_cast<System::Byte>(254)));
            this->btnAvlTest->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnAvlTest->FlatAppearance->BorderSize = 0;
            this->btnAvlTest->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnAvlTest->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnAvlTest->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(92)), static_cast<System::Int32>(static_cast<System::Byte>(78)),
                static_cast<System::Int32>(static_cast<System::Byte>(200)));
            this->btnAvlTest->Location = System::Drawing::Point(20, 58);
            this->btnAvlTest->Margin = System::Windows::Forms::Padding(4);
            this->btnAvlTest->Name = L"btnAvlTest";
            this->btnAvlTest->Size = System::Drawing::Size(205, 40);
            this->btnAvlTest->TabIndex = 1;
            this->btnAvlTest->Tag = L"btn";
            this->btnAvlTest->Text = L"AVL: 10.000 ekle";
            this->btnAvlTest->UseMnemonic = false;
            this->btnAvlTest->UseVisualStyleBackColor = false;
            // 
            // btnTrieTest
            // 
            this->btnTrieTest->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(237)), static_cast<System::Int32>(static_cast<System::Byte>(233)),
                static_cast<System::Int32>(static_cast<System::Byte>(254)));
            this->btnTrieTest->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnTrieTest->FlatAppearance->BorderSize = 0;
            this->btnTrieTest->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnTrieTest->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnTrieTest->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(92)), static_cast<System::Int32>(static_cast<System::Byte>(78)),
                static_cast<System::Int32>(static_cast<System::Byte>(200)));
            this->btnTrieTest->Location = System::Drawing::Point(235, 58);
            this->btnTrieTest->Margin = System::Windows::Forms::Padding(4);
            this->btnTrieTest->Name = L"btnTrieTest";
            this->btnTrieTest->Size = System::Drawing::Size(205, 40);
            this->btnTrieTest->TabIndex = 2;
            this->btnTrieTest->Tag = L"btn";
            this->btnTrieTest->Text = L"Trie: \"ku\" önerileri";
            this->btnTrieTest->UseMnemonic = false;
            this->btnTrieTest->UseVisualStyleBackColor = false;
            // 
            // btnDijkstraTest
            // 
            this->btnDijkstraTest->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(237)), static_cast<System::Int32>(static_cast<System::Byte>(233)),
                static_cast<System::Int32>(static_cast<System::Byte>(254)));
            this->btnDijkstraTest->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnDijkstraTest->FlatAppearance->BorderSize = 0;
            this->btnDijkstraTest->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnDijkstraTest->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnDijkstraTest->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(92)), static_cast<System::Int32>(static_cast<System::Byte>(78)),
                static_cast<System::Int32>(static_cast<System::Byte>(200)));
            this->btnDijkstraTest->Location = System::Drawing::Point(450, 58);
            this->btnDijkstraTest->Margin = System::Windows::Forms::Padding(4);
            this->btnDijkstraTest->Name = L"btnDijkstraTest";
            this->btnDijkstraTest->Size = System::Drawing::Size(220, 40);
            this->btnDijkstraTest->TabIndex = 3;
            this->btnDijkstraTest->Tag = L"btn";
            this->btnDijkstraTest->Text = L"Dijkstra: giriş → kütüphane";
            this->btnDijkstraTest->UseMnemonic = false;
            this->btnDijkstraTest->UseVisualStyleBackColor = false;
            this->btnDijkstraTest->Click += gcnew System::EventHandler(this, &MainScreen::btnDijkstraTest_Click);
            // 
            // lblDsDemoResult
            // 
            this->lblDsDemoResult->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblDsDemoResult->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblDsDemoResult->Location = System::Drawing::Point(20, 110);
            this->lblDsDemoResult->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblDsDemoResult->Name = L"lblDsDemoResult";
            this->lblDsDemoResult->Size = System::Drawing::Size(650, 95);
            this->lblDsDemoResult->TabIndex = 4;
            this->lblDsDemoResult->Text = L"Bir teste tıkla; sonuç ve karmaşıklık burada görünür.";
            // 
            // cardAdmin
            // 
            this->cardAdmin->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->cardAdmin->Controls->Add(this->lblAdminTitle);
            this->cardAdmin->Controls->Add(this->lblDomain);
            this->cardAdmin->Controls->Add(this->txtDomain);
            this->cardAdmin->Controls->Add(this->lblCheckinLimit);
            this->cardAdmin->Controls->Add(this->numCheckinLimit);
            this->cardAdmin->Controls->Add(this->lblPenalty);
            this->cardAdmin->Controls->Add(this->numPenalty);
            this->cardAdmin->Controls->Add(this->lblMaxRes);
            this->cardAdmin->Controls->Add(this->numMaxRes);
            this->cardAdmin->Controls->Add(this->lblCycleLimit);
            this->cardAdmin->Controls->Add(this->numCycleLimit);
            this->cardAdmin->Controls->Add(this->chkExamWeek);
            this->cardAdmin->Controls->Add(this->chkGuestAccess);
            this->cardAdmin->Controls->Add(this->chkShowStatusBar);
            this->cardAdmin->Controls->Add(this->btnSaveAdmin);
            this->cardAdmin->Controls->Add(this->btnCampusSetup);
            this->cardAdmin->Controls->Add(this->lblAdminSaved);
            this->cardAdmin->Location = System::Drawing::Point(760, 345);
            this->cardAdmin->Margin = System::Windows::Forms::Padding(4);
            this->cardAdmin->Name = L"cardAdmin";
            this->cardAdmin->Size = System::Drawing::Size(690, 395);
            this->cardAdmin->TabIndex = 5;
            this->cardAdmin->Tag = L"panel";
            // 
            // lblAdminTitle
            // 
            this->lblAdminTitle->AutoSize = true;
            this->lblAdminTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblAdminTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblAdminTitle->Location = System::Drawing::Point(20, 18);
            this->lblAdminTitle->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblAdminTitle->Name = L"lblAdminTitle";
            this->lblAdminTitle->Size = System::Drawing::Size(265, 28);
            this->lblAdminTitle->TabIndex = 0;
            this->lblAdminTitle->Text = L"Kurum ayarları (Rektörlük)";
            // 
            // lblDomain
            // 
            this->lblDomain->AutoSize = true;
            this->lblDomain->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblDomain->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblDomain->Location = System::Drawing::Point(20, 58);
            this->lblDomain->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblDomain->Name = L"lblDomain";
            this->lblDomain->Size = System::Drawing::Size(131, 20);
            this->lblDomain->TabIndex = 1;
            this->lblDomain->Text = L"Üniversite alan adı";
            // 
            // txtDomain
            // 
            this->txtDomain->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(250)), static_cast<System::Int32>(static_cast<System::Byte>(249)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->txtDomain->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->txtDomain->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->txtDomain->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->txtDomain->Location = System::Drawing::Point(20, 82);
            this->txtDomain->Margin = System::Windows::Forms::Padding(4);
            this->txtDomain->Name = L"txtDomain";
            this->txtDomain->Size = System::Drawing::Size(274, 30);
            this->txtDomain->TabIndex = 2;
            this->txtDomain->Text = L"ismu.edu.tr";
            // 
            // lblCheckinLimit
            // 
            this->lblCheckinLimit->AutoSize = true;
            this->lblCheckinLimit->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblCheckinLimit->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblCheckinLimit->Location = System::Drawing::Point(315, 58);
            this->lblCheckinLimit->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblCheckinLimit->Name = L"lblCheckinLimit";
            this->lblCheckinLimit->Size = System::Drawing::Size(137, 20);
            this->lblCheckinLimit->TabIndex = 3;
            this->lblCheckinLimit->Text = L"Check-in süresi (dk)";
            // 
            // numCheckinLimit
            // 
            this->numCheckinLimit->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->numCheckinLimit->Location = System::Drawing::Point(315, 82);
            this->numCheckinLimit->Margin = System::Windows::Forms::Padding(4);
            this->numCheckinLimit->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 60, 0, 0, 0 });
            this->numCheckinLimit->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 5, 0, 0, 0 });
            this->numCheckinLimit->Name = L"numCheckinLimit";
            this->numCheckinLimit->Size = System::Drawing::Size(112, 30);
            this->numCheckinLimit->TabIndex = 4;
            this->numCheckinLimit->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 15, 0, 0, 0 });
            // 
            // lblPenalty
            // 
            this->lblPenalty->AutoSize = true;
            this->lblPenalty->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblPenalty->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblPenalty->Location = System::Drawing::Point(450, 58);
            this->lblPenalty->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblPenalty->Name = L"lblPenalty";
            this->lblPenalty->Size = System::Drawing::Size(117, 20);
            this->lblPenalty->TabIndex = 5;
            this->lblPenalty->Text = L"Gelmeme cezası";
            // 
            // numPenalty
            // 
            this->numPenalty->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->numPenalty->Location = System::Drawing::Point(450, 82);
            this->numPenalty->Margin = System::Windows::Forms::Padding(4);
            this->numPenalty->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 50, 0, 0, 0 });
            this->numPenalty->Name = L"numPenalty";
            this->numPenalty->Size = System::Drawing::Size(112, 30);
            this->numPenalty->TabIndex = 6;
            this->numPenalty->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 15, 0, 0, 0 });
            // 
            // lblMaxRes
            // 
            this->lblMaxRes->AutoSize = true;
            this->lblMaxRes->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblMaxRes->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblMaxRes->Location = System::Drawing::Point(20, 130);
            this->lblMaxRes->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblMaxRes->Name = L"lblMaxRes";
            this->lblMaxRes->Size = System::Drawing::Size(178, 20);
            this->lblMaxRes->TabIndex = 7;
            this->lblMaxRes->Text = L"Kişi başı aktif rezervasyon";
            // 
            // numMaxRes
            // 
            this->numMaxRes->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->numMaxRes->Location = System::Drawing::Point(20, 155);
            this->numMaxRes->Margin = System::Windows::Forms::Padding(4);
            this->numMaxRes->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 5, 0, 0, 0 });
            this->numMaxRes->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
            this->numMaxRes->Name = L"numMaxRes";
            this->numMaxRes->Size = System::Drawing::Size(112, 30);
            this->numMaxRes->TabIndex = 8;
            this->numMaxRes->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 2, 0, 0, 0 });
            // 
            // lblCycleLimit
            // 
            this->lblCycleLimit->AutoSize = true;
            this->lblCycleLimit->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblCycleLimit->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblCycleLimit->Location = System::Drawing::Point(315, 130);
            this->lblCycleLimit->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblCycleLimit->Name = L"lblCycleLimit";
            this->lblCycleLimit->Size = System::Drawing::Size(122, 20);
            this->lblCycleLimit->TabIndex = 9;
            this->lblCycleLimit->Text = L"Takas zinciri sınırı";
            // 
            // numCycleLimit
            // 
            this->numCycleLimit->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->numCycleLimit->Location = System::Drawing::Point(315, 155);
            this->numCycleLimit->Margin = System::Windows::Forms::Padding(4);
            this->numCycleLimit->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 6, 0, 0, 0 });
            this->numCycleLimit->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 2, 0, 0, 0 });
            this->numCycleLimit->Name = L"numCycleLimit";
            this->numCycleLimit->Size = System::Drawing::Size(112, 30);
            this->numCycleLimit->TabIndex = 10;
            this->numCycleLimit->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4, 0, 0, 0 });
            // 
            // chkExamWeek
            // 
            this->chkExamWeek->AutoSize = true;
            this->chkExamWeek->Cursor = System::Windows::Forms::Cursors::Hand;
            this->chkExamWeek->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->chkExamWeek->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->chkExamWeek->Location = System::Drawing::Point(20, 208);
            this->chkExamWeek->Margin = System::Windows::Forms::Padding(4);
            this->chkExamWeek->Name = L"chkExamWeek";
            this->chkExamWeek->Size = System::Drawing::Size(434, 24);
            this->chkExamWeek->TabIndex = 11;
            this->chkExamWeek->Text = L"Sınav haftası: kütüphane yalnızca öğrencilere, öncelikli kuyruk";
            this->chkExamWeek->UseVisualStyleBackColor = true;
            // 
            // chkGuestAccess
            // 
            this->chkGuestAccess->AutoSize = true;
            this->chkGuestAccess->Checked = true;
            this->chkGuestAccess->CheckState = System::Windows::Forms::CheckState::Checked;
            this->chkGuestAccess->Cursor = System::Windows::Forms::Cursors::Hand;
            this->chkGuestAccess->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->chkGuestAccess->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->chkGuestAccess->Location = System::Drawing::Point(20, 240);
            this->chkGuestAccess->Margin = System::Windows::Forms::Padding(4);
            this->chkGuestAccess->Name = L"chkGuestAccess";
            this->chkGuestAccess->Size = System::Drawing::Size(207, 24);
            this->chkGuestAccess->TabIndex = 12;
            this->chkGuestAccess->Text = L"Misafir hesaplarına izin ver";
            this->chkGuestAccess->UseVisualStyleBackColor = true;
            // 
            // chkShowStatusBar
            // 
            this->chkShowStatusBar->AutoSize = true;
            this->chkShowStatusBar->Checked = true;
            this->chkShowStatusBar->CheckState = System::Windows::Forms::CheckState::Checked;
            this->chkShowStatusBar->Cursor = System::Windows::Forms::Cursors::Hand;
            this->chkShowStatusBar->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->chkShowStatusBar->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->chkShowStatusBar->Location = System::Drawing::Point(20, 272);
            this->chkShowStatusBar->Margin = System::Windows::Forms::Padding(4);
            this->chkShowStatusBar->Name = L"chkShowStatusBar";
            this->chkShowStatusBar->Size = System::Drawing::Size(273, 24);
            this->chkShowStatusBar->TabIndex = 13;
            this->chkShowStatusBar->Text = L"Alt çubukta Big-O ölçümlerini göster";
            this->chkShowStatusBar->UseVisualStyleBackColor = true;
            // 
            // btnSaveAdmin
            // 
            this->btnSaveAdmin->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)), static_cast<System::Int32>(static_cast<System::Byte>(118)),
                static_cast<System::Int32>(static_cast<System::Byte>(108)));
            this->btnSaveAdmin->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnSaveAdmin->FlatAppearance->BorderSize = 0;
            this->btnSaveAdmin->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnSaveAdmin->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnSaveAdmin->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnSaveAdmin->Location = System::Drawing::Point(20, 315);
            this->btnSaveAdmin->Margin = System::Windows::Forms::Padding(4);
            this->btnSaveAdmin->Name = L"btnSaveAdmin";
            this->btnSaveAdmin->Size = System::Drawing::Size(200, 45);
            this->btnSaveAdmin->TabIndex = 14;
            this->btnSaveAdmin->Tag = L"btn";
            this->btnSaveAdmin->Text = L"Ayarları Kaydet";
            this->btnSaveAdmin->UseMnemonic = false;
            this->btnSaveAdmin->UseVisualStyleBackColor = false;
            // 
            // btnCampusSetup
            // 
            this->btnCampusSetup->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(108)), static_cast<System::Int32>(static_cast<System::Byte>(92)),
                static_cast<System::Int32>(static_cast<System::Byte>(196)));
            this->btnCampusSetup->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnCampusSetup->FlatAppearance->BorderSize = 0;
            this->btnCampusSetup->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnCampusSetup->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnCampusSetup->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnCampusSetup->Location = System::Drawing::Point(440, 315);
            this->btnCampusSetup->Margin = System::Windows::Forms::Padding(4);
            this->btnCampusSetup->Name = L"btnCampusSetup";
            this->btnCampusSetup->Size = System::Drawing::Size(220, 45);
            this->btnCampusSetup->TabIndex = 16;
            this->btnCampusSetup->Tag = L"btn";
            this->btnCampusSetup->Text = L"Kampüs Kurulumu";
            this->btnCampusSetup->UseMnemonic = false;
            this->btnCampusSetup->UseVisualStyleBackColor = false;
            // 
            // lblAdminSaved
            // 
            this->lblAdminSaved->AutoSize = true;
            this->lblAdminSaved->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblAdminSaved->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblAdminSaved->Location = System::Drawing::Point(235, 328);
            this->lblAdminSaved->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblAdminSaved->Name = L"lblAdminSaved";
            this->lblAdminSaved->Size = System::Drawing::Size(0, 20);
            this->lblAdminSaved->TabIndex = 15;
            // 
            // panelStatus
            // 
            this->panelStatus->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->panelStatus->Controls->Add(this->lblStatus);
            this->panelStatus->Dock = System::Windows::Forms::DockStyle::Bottom;
            this->panelStatus->Location = System::Drawing::Point(0, 918);
            this->panelStatus->Margin = System::Windows::Forms::Padding(4);
            this->panelStatus->Name = L"panelStatus";
            this->panelStatus->Size = System::Drawing::Size(1500, 32);
            this->panelStatus->TabIndex = 1;
            // 
            // lblStatus
            // 
            this->lblStatus->Dock = System::Windows::Forms::DockStyle::Fill;
            this->lblStatus->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblStatus->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(225)), static_cast<System::Int32>(static_cast<System::Byte>(230)),
                static_cast<System::Int32>(static_cast<System::Byte>(245)));
            this->lblStatus->Location = System::Drawing::Point(0, 0);
            this->lblStatus->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblStatus->Name = L"lblStatus";
            this->lblStatus->Padding = System::Windows::Forms::Padding(15, 0, 0, 0);
            this->lblStatus->Size = System::Drawing::Size(1500, 32);
            this->lblStatus->TabIndex = 0;
            this->lblStatus->Text = L"Hazır · Big-O ölçümleri burada görünür (yalnızca geliştirici modunda)";
            this->lblStatus->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
            // 
            // panelTopNav
            // 
            this->panelTopNav->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->panelTopNav->Controls->Add(this->lblAppLogo);
            this->panelTopNav->Controls->Add(this->btnNavHome);
            this->panelTopNav->Controls->Add(this->btnNavMap);
            this->panelTopNav->Controls->Add(this->btnNavBarter);
            this->panelTopNav->Controls->Add(this->btnNavReservations);
            this->panelTopNav->Controls->Add(this->panelNavRight);
            this->panelTopNav->Dock = System::Windows::Forms::DockStyle::Top;
            this->panelTopNav->Location = System::Drawing::Point(0, 0);
            this->panelTopNav->Margin = System::Windows::Forms::Padding(4);
            this->panelTopNav->Name = L"panelTopNav";
            this->panelTopNav->Size = System::Drawing::Size(1500, 85);
            this->panelTopNav->TabIndex = 2;
            // 
            // lblAppLogo
            // 
            this->lblAppLogo->AutoSize = true;
            this->lblAppLogo->Cursor = System::Windows::Forms::Cursors::Hand;
            this->lblAppLogo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 15, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblAppLogo->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(13)), static_cast<System::Int32>(static_cast<System::Byte>(118)),
                static_cast<System::Int32>(static_cast<System::Byte>(108)));
            this->lblAppLogo->Location = System::Drawing::Point(30, 25);
            this->lblAppLogo->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblAppLogo->Name = L"lblAppLogo";
            this->lblAppLogo->Size = System::Drawing::Size(156, 35);
            this->lblAppLogo->TabIndex = 0;
            this->lblAppLogo->Text = L"Kampüs Ağı";
            // 
            // btnNavHome
            // 
            this->btnNavHome->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnNavHome->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnNavHome->FlatAppearance->BorderSize = 0;
            this->btnNavHome->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnNavHome->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnNavHome->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->btnNavHome->Location = System::Drawing::Point(220, 18);
            this->btnNavHome->Margin = System::Windows::Forms::Padding(4);
            this->btnNavHome->Name = L"btnNavHome";
            this->btnNavHome->Size = System::Drawing::Size(120, 50);
            this->btnNavHome->TabIndex = 1;
            this->btnNavHome->Tag = L"btn";
            this->btnNavHome->Text = L"Ana Sayfa";
            this->btnNavHome->UseMnemonic = false;
            this->btnNavHome->UseVisualStyleBackColor = false;
            // 
            // btnNavMap
            // 
            this->btnNavMap->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnNavMap->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnNavMap->FlatAppearance->BorderSize = 0;
            this->btnNavMap->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnNavMap->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnNavMap->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->btnNavMap->Location = System::Drawing::Point(345, 18);
            this->btnNavMap->Margin = System::Windows::Forms::Padding(4);
            this->btnNavMap->Name = L"btnNavMap";
            this->btnNavMap->Size = System::Drawing::Size(95, 50);
            this->btnNavMap->TabIndex = 2;
            this->btnNavMap->Tag = L"btn";
            this->btnNavMap->Text = L"Harita";
            this->btnNavMap->UseMnemonic = false;
            this->btnNavMap->UseVisualStyleBackColor = false;
            // 
            // btnNavBarter
            // 
            this->btnNavBarter->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnNavBarter->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnNavBarter->FlatAppearance->BorderSize = 0;
            this->btnNavBarter->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnNavBarter->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnNavBarter->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->btnNavBarter->Location = System::Drawing::Point(445, 18);
            this->btnNavBarter->Margin = System::Windows::Forms::Padding(4);
            this->btnNavBarter->Name = L"btnNavBarter";
            this->btnNavBarter->Size = System::Drawing::Size(95, 50);
            this->btnNavBarter->TabIndex = 3;
            this->btnNavBarter->Tag = L"btn";
            this->btnNavBarter->Text = L"Takas";
            this->btnNavBarter->UseMnemonic = false;
            this->btnNavBarter->UseVisualStyleBackColor = false;
            // 
            // btnNavReservations
            // 
            this->btnNavReservations->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnNavReservations->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnNavReservations->FlatAppearance->BorderSize = 0;
            this->btnNavReservations->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnNavReservations->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnNavReservations->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)),
                static_cast<System::Int32>(static_cast<System::Byte>(98)), static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->btnNavReservations->Location = System::Drawing::Point(545, 18);
            this->btnNavReservations->Margin = System::Windows::Forms::Padding(4);
            this->btnNavReservations->Name = L"btnNavReservations";
            this->btnNavReservations->Size = System::Drawing::Size(175, 50);
            this->btnNavReservations->TabIndex = 4;
            this->btnNavReservations->Tag = L"btn";
            this->btnNavReservations->Text = L"Rezervasyonlarım";
            this->btnNavReservations->UseMnemonic = false;
            this->btnNavReservations->UseVisualStyleBackColor = false;
            // 
            // panelNavRight
            // 
            this->panelNavRight->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->panelNavRight->Controls->Add(this->txtGlobalSearch);
            this->panelNavRight->Controls->Add(this->btnGlobalSearch);
            this->panelNavRight->Controls->Add(this->btnNotifications);
            this->panelNavRight->Controls->Add(this->picTopAvatar);
            this->panelNavRight->Controls->Add(this->lblUserSummary);
            this->panelNavRight->Controls->Add(this->lblUserTrust);
            this->panelNavRight->Dock = System::Windows::Forms::DockStyle::Right;
            this->panelNavRight->Location = System::Drawing::Point(850, 0);
            this->panelNavRight->Margin = System::Windows::Forms::Padding(4);
            this->panelNavRight->Name = L"panelNavRight";
            this->panelNavRight->Size = System::Drawing::Size(650, 85);
            this->panelNavRight->TabIndex = 5;
            // 
            // txtGlobalSearch
            // 
            this->txtGlobalSearch->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(250)), static_cast<System::Int32>(static_cast<System::Byte>(249)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->txtGlobalSearch->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->txtGlobalSearch->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->txtGlobalSearch->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->txtGlobalSearch->Location = System::Drawing::Point(10, 24);
            this->txtGlobalSearch->Margin = System::Windows::Forms::Padding(4);
            this->txtGlobalSearch->Name = L"txtGlobalSearch";
            this->txtGlobalSearch->Size = System::Drawing::Size(250, 30);
            this->txtGlobalSearch->TabIndex = 0;
            // 
            // btnGlobalSearch
            // 
            this->btnGlobalSearch->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(134)),
                static_cast<System::Int32>(static_cast<System::Byte>(94)));
            this->btnGlobalSearch->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnGlobalSearch->FlatAppearance->BorderSize = 0;
            this->btnGlobalSearch->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnGlobalSearch->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnGlobalSearch->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnGlobalSearch->Location = System::Drawing::Point(268, 21);
            this->btnGlobalSearch->Margin = System::Windows::Forms::Padding(4);
            this->btnGlobalSearch->Name = L"btnGlobalSearch";
            this->btnGlobalSearch->Size = System::Drawing::Size(70, 42);
            this->btnGlobalSearch->TabIndex = 1;
            this->btnGlobalSearch->Tag = L"btn";
            this->btnGlobalSearch->Text = L"Ara";
            this->btnGlobalSearch->UseMnemonic = false;
            this->btnGlobalSearch->UseVisualStyleBackColor = false;
            this->btnGlobalSearch->Click += gcnew System::EventHandler(this, &MainScreen::btnGlobalSearch_Click);
            // 
            // btnNotifications
            // 
            this->btnNotifications->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)),
                static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)));
            this->btnNotifications->Cursor = System::Windows::Forms::Cursors::Hand;
            this->btnNotifications->FlatAppearance->BorderSize = 0;
            this->btnNotifications->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnNotifications->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->btnNotifications->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->btnNotifications->Location = System::Drawing::Point(348, 21);
            this->btnNotifications->Margin = System::Windows::Forms::Padding(4);
            this->btnNotifications->Name = L"btnNotifications";
            this->btnNotifications->Size = System::Drawing::Size(50, 42);
            this->btnNotifications->TabIndex = 2;
            this->btnNotifications->Tag = L"btn";
            this->btnNotifications->UseMnemonic = false;
            this->btnNotifications->UseVisualStyleBackColor = false;
            // 
            // picTopAvatar
            // 
            this->picTopAvatar->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(134)),
                static_cast<System::Int32>(static_cast<System::Byte>(94)));
            this->picTopAvatar->Cursor = System::Windows::Forms::Cursors::Hand;
            this->picTopAvatar->Location = System::Drawing::Point(410, 20);
            this->picTopAvatar->Margin = System::Windows::Forms::Padding(4);
            this->picTopAvatar->Name = L"picTopAvatar";
            this->picTopAvatar->Size = System::Drawing::Size(45, 45);
            this->picTopAvatar->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
            this->picTopAvatar->TabIndex = 3;
            this->picTopAvatar->TabStop = false;
            this->picTopAvatar->Tag = L"circle";
            // 
            // lblUserSummary
            // 
            this->lblUserSummary->AutoSize = true;
            this->lblUserSummary->Cursor = System::Windows::Forms::Cursors::Hand;
            this->lblUserSummary->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblUserSummary->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(39)),
                static_cast<System::Int32>(static_cast<System::Byte>(71)));
            this->lblUserSummary->Location = System::Drawing::Point(462, 18);
            this->lblUserSummary->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblUserSummary->Name = L"lblUserSummary";
            this->lblUserSummary->Size = System::Drawing::Size(89, 23);
            this->lblUserSummary->TabIndex = 4;
            this->lblUserSummary->Text = L"Eylül Uçar";
            // 
            // lblUserTrust
            // 
            this->lblUserTrust->AutoSize = true;
            this->lblUserTrust->Cursor = System::Windows::Forms::Cursors::Hand;
            this->lblUserTrust->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.5F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(162)));
            this->lblUserTrust->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(90)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
                static_cast<System::Int32>(static_cast<System::Byte>(130)));
            this->lblUserTrust->Location = System::Drawing::Point(464, 45);
            this->lblUserTrust->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
            this->lblUserTrust->Name = L"lblUserTrust";
            this->lblUserTrust->Size = System::Drawing::Size(141, 20);
            this->lblUserTrust->TabIndex = 5;
            this->lblUserTrust->Text = L"Öğrenci · Güven 100";
            // 
            // MainScreen
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(120, 120);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Dpi;
            this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(251)),
                static_cast<System::Int32>(static_cast<System::Byte>(244)));
            this->ClientSize = System::Drawing::Size(1500, 950);
            this->Controls->Add(this->tabMain);
            this->Controls->Add(this->panelStatus);
            this->Controls->Add(this->panelTopNav);
            this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10));
            this->KeyPreview = true;
            this->Margin = System::Windows::Forms::Padding(4);
            this->MinimumSize = System::Drawing::Size(1346, 863);
            this->Name = L"MainScreen";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->Text = L"Kampüs Ağı";
            this->tabMain->ResumeLayout(false);
            this->tabHome->ResumeLayout(false);
            this->tabHome->PerformLayout();
            this->cardClassrooms->ResumeLayout(false);
            this->cardClassrooms->PerformLayout();
            this->cardLibrary->ResumeLayout(false);
            this->cardLibrary->PerformLayout();
            this->cardCafeteria->ResumeLayout(false);
            this->cardCafeteria->PerformLayout();
            this->cardSports->ResumeLayout(false);
            this->cardSports->PerformLayout();
            this->cardParking->ResumeLayout(false);
            this->cardParking->PerformLayout();
            this->cardLockers->ResumeLayout(false);
            this->cardLockers->PerformLayout();
            this->panelHomeRight->ResumeLayout(false);
            this->cardActiveRes->ResumeLayout(false);
            this->cardActiveRes->PerformLayout();
            this->tabMap->ResumeLayout(false);
            this->panelMapRight->ResumeLayout(false);
            this->cardRoute->ResumeLayout(false);
            this->cardRoute->PerformLayout();
            this->cardNearest->ResumeLayout(false);
            this->cardNearest->PerformLayout();
            this->tabBarter->ResumeLayout(false);
            this->tabBarter->PerformLayout();
            this->cardNewListing->ResumeLayout(false);
            this->cardNewListing->PerformLayout();
            this->cardCycle->ResumeLayout(false);
            this->cardCycle->PerformLayout();
            this->cardLocker->ResumeLayout(false);
            this->cardLocker->PerformLayout();
            this->cardMarket->ResumeLayout(false);
            this->cardMarket->PerformLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvListings))->EndInit();
            this->tabReservations->ResumeLayout(false);
            this->tabReservations->PerformLayout();
            this->cardNewRes->ResumeLayout(false);
            this->cardNewRes->PerformLayout();
            this->cardMyRes->ResumeLayout(false);
            this->cardMyRes->PerformLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvMyReservations))->EndInit();
            this->cardCheckIn->ResumeLayout(false);
            this->cardCheckIn->PerformLayout();
            this->cardTrust->ResumeLayout(false);
            this->cardTrust->PerformLayout();
            this->cardWaitlist->ResumeLayout(false);
            this->cardWaitlist->PerformLayout();
            this->cardGhost->ResumeLayout(false);
            this->cardGhost->PerformLayout();
            this->tabDeveloper->ResumeLayout(false);
            this->tabDeveloper->PerformLayout();
            this->cardBigO->ResumeLayout(false);
            this->cardBigO->PerformLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvBigO))->EndInit();
            this->cardRace->ResumeLayout(false);
            this->cardRace->PerformLayout();
            this->cardDsDemo->ResumeLayout(false);
            this->cardDsDemo->PerformLayout();
            this->cardAdmin->ResumeLayout(false);
            this->cardAdmin->PerformLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numCheckinLimit))->EndInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numPenalty))->EndInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numMaxRes))->EndInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numCycleLimit))->EndInit();
            this->panelStatus->ResumeLayout(false);
            this->panelTopNav->ResumeLayout(false);
            this->panelTopNav->PerformLayout();
            this->panelNavRight->ResumeLayout(false);
            this->panelNavRight->PerformLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picTopAvatar))->EndInit();
            this->ResumeLayout(false);

        }
#pragma endregion

		// =====================================================
		//  Calisma ani kodu MainScreen.cpp dosyasindadir.
		//  Tasarimci bu bildirimleri okur ama govdelerini aramaz.
		// =====================================================
		// ---- kurulum ----
		void ApplyStyle();
		void StyleTree(Control^ parent);
		void StyleGrid(DataGridView^ grid);
		void WireEvents();
		void InitCore();
		void LoadAdminSettings();
		void SetActiveNav(int index);
		void ToggleDevMode();
		void SetStatus(System::String^ text);
		void Measure(System::String^ key, System::String^ text);
		void AddNotification(System::String^ text);
		void ShowToast(System::String^ text, bool withUndo);
		void Navigate(System::String^ target);
		void HideSuggestions();
		// ---- yenileme ----
		void RefreshUserUi();
		void RefreshStats();
		void RefreshUpcoming();
		void ApplyTheme(System::Drawing::Color accent);
		void ApplyUserTheme();
		void RecolorChips();
		void RefreshActiveCard();
		void RefreshMyReservations();
		void RefreshCheckInCard();
		void RefreshWaitlist();
		void RefreshTrust();
		void RefreshBarter();
		void RefreshMarket();
		void RefreshDevTable();
		void RefreshAvatar();
		void ApplyAccessibility();
		void ProcessGhosts();
		void CheckReminders();
		int  CreateReservation(System::String^ facilityId, System::DateTime day, int startMin, int endMin, System::String^ purpose);
		bool DoCheckIn(int reservationId);
		bool DoCancel(int reservationId);
		void RunBarterSearch(bool userAction);
		// ---- olaylar ----
		void OnFormShown(Object^ sender, EventArgs^ e);
		void OnFormKeyDown(Object^ sender, KeyEventArgs^ e);
		void OnClockTick(Object^ sender, EventArgs^ e);
		void OnNavClick(Object^ sender, EventArgs^ e);
		void OnLogoClick(Object^ sender, EventArgs^ e);
		void OnStatCardClick(Object^ sender, EventArgs^ e);
		void OnSearchTextChanged(Object^ sender, EventArgs^ e);
		void OnSearchKeyDown(Object^ sender, KeyEventArgs^ e);
		void OnSearchClick(Object^ sender, EventArgs^ e);
		void OnSuggestionPicked(Object^ sender, EventArgs^ e);
		void OnSuggestionKeyDown(Object^ sender, KeyEventArgs^ e);
		void OnNotificationsClick(Object^ sender, EventArgs^ e);
		void OnProfileClick(Object^ sender, EventArgs^ e);
		void OnProfileMenuItem(Object^ sender, EventArgs^ e);
		void OnUpcomingClick(Object^ sender, MouseEventArgs^ e);
		void OnUpcomingMove(Object^ sender, MouseEventArgs^ e);
		void OnResRowPrePaint(Object^ sender, DataGridViewRowPrePaintEventArgs^ e);
		void OnResCellEnter(Object^ sender, DataGridViewCellEventArgs^ e);
		void OnResMouseLeave(Object^ sender, EventArgs^ e);
		void OnChipToggle(Object^ sender, EventArgs^ e);
		void OnCheckInNow(Object^ sender, EventArgs^ e);
		void OnCancelActive(Object^ sender, EventArgs^ e);
		void OnUndo(Object^ sender, EventArgs^ e);
		void OnShowPins(Object^ sender, EventArgs^ e);
		void OnRouteInputChanged(Object^ sender, EventArgs^ e);
		void OnStartRoute(Object^ sender, EventArgs^ e);
		void OnFindNearest(Object^ sender, EventArgs^ e);
		void OnPublishListing(Object^ sender, EventArgs^ e);
		void OnFindCycles(Object^ sender, EventArgs^ e);
		void OnConfirmDrop(Object^ sender, EventArgs^ e);
		void OnConfirmPickup(Object^ sender, EventArgs^ e);
		void OnOthersDropped(Object^ sender, EventArgs^ e);
		void OnReportListing(Object^ sender, EventArgs^ e);
		void OnFindSlots(Object^ sender, EventArgs^ e);
		void OnResFilterChanged(Object^ sender, EventArgs^ e);
		void OnMyResSelectionChanged(Object^ sender, EventArgs^ e);
		void OnDoCheckIn(Object^ sender, EventArgs^ e);
		void OnExtendRes(Object^ sender, EventArgs^ e);
		void OnCancelSelected(Object^ sender, EventArgs^ e);
		void OnLeaveWaitlist(Object^ sender, EventArgs^ e);
		void OnReportGhost(Object^ sender, EventArgs^ e);
		void OnRunRace(Object^ sender, EventArgs^ e);
		void OnAvlTest(Object^ sender, EventArgs^ e);
		void OnTrieTest(Object^ sender, EventArgs^ e);
		void OnDijkstraTest(Object^ sender, EventArgs^ e);
		void OnSaveAdmin(Object^ sender, EventArgs^ e);
		void OnCampusSetup(Object^ sender, EventArgs^ e);
		void OnGridCellEnter(Object^ sender, DataGridViewCellEventArgs^ e);
		void OnGridCellLeave(Object^ sender, DataGridViewCellEventArgs^ e);
		// ---- cizimler ----
		void PaintBell(Object^ sender, PaintEventArgs^ e);
		void PaintLiveDot(Object^ sender, PaintEventArgs^ e);
		void PaintUpcoming(Object^ sender, PaintEventArgs^ e);
		void PaintPageBand(Object^ sender, PaintEventArgs^ e);
		void PaintCardTop(Object^ sender, PaintEventArgs^ e);
		void PaintResRow(Object^ sender, DataGridViewRowPostPaintEventArgs^ e);
		void PaintResEmpty(Object^ sender, PaintEventArgs^ e);
		void PaintAvatar(Object^ sender, PaintEventArgs^ e);
		void PaintCycle(Object^ sender, PaintEventArgs^ e);
		void PaintSteps(Object^ sender, PaintEventArgs^ e);
		void PaintQr(Object^ sender, PaintEventArgs^ e);
		void PaintRace(Object^ sender, PaintEventArgs^ e);
		// ---- 9 Aralik: SORUNLAR listesi ----
		void OnHomeCardAction(Object^ sender, System::String^ action);
		void OnAdminAnnounce(Object^ sender, EventArgs^ e);
		void OnAdminHours(Object^ sender, EventArgs^ e);
		void RefreshStudyRoom();
		void OnChainTick(Object^ sender, EventArgs^ e);
		void OnResTypeChanged(Object^ sender, EventArgs^ e);
		void LayoutNewRes();
		void OnBarterTextChanged(Object^ sender, EventArgs^ e);
		void PaintListingCard(Object^ sender, PaintEventArgs^ e);
		void PaintLockerCard(Object^ sender, PaintEventArgs^ e);
		void PaintTrustNote(Object^ sender, PaintEventArgs^ e);
		void BuildAnnouncementsPage();
		void RefreshAnnouncements();
		void OnAnnouncePost(Object^ sender, EventArgs^ e);
		void OnAnnounceTyped(Object^ sender, EventArgs^ e);
		void OnAnnounceKeyDown(Object^ sender, KeyEventArgs^ e);
		void OnAdminSeedListings(Object^ sender, EventArgs^ e);
		void LayoutTopBar();
		void OnTopBarMoved(Object^ sender, EventArgs^ e);
    private: System::Void btnDijkstraTest_Click(System::Object^ sender, System::EventArgs^ e) {
    }
private: System::Void btnGlobalSearch_Click(System::Object^ sender, System::EventArgs^ e) {
}
};
}
