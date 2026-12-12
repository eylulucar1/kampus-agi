#include "MainScreen.h"
#include "../LoginForm.h"
#include "../include/ui/CLIMenu.h"
#include "../include/tests/UnitTests.h"
#include <iostream>
#include <cstdio>

// =====================================================================
//  Kampüs Ağı - giriş noktası
//
//  Uygulama artık normal bir Windows programı gibi açılır (siyah konsol
//  penceresi yok): doğrudan giriş ekranı gelir. Masaüstü kısayolu ya da
//  exe'ye çift tıklamak yeterli; Visual Studio açmaya gerek yok.
//
//  İstersen komut satırından:
//    Kampus.exe --konsol   -> konsol menüsü (C++ çekirdeği)
//    Kampus.exe --test     -> birim testleri
//    Kampus.exe --demo     -> giriş atlanır (sunum için)
//    Kampus.exe --menu     -> eski seçim menüsü
//  (Visual Studio'da: Proje > Özellikler > Hata Ayıklama > Komut Bağımsız Değişkenleri)
// =====================================================================

// Konsol yalnızca istenince açılır (proje /SUBSYSTEM:WINDOWS)
extern "C" __declspec(dllimport) int __stdcall AllocConsole(void);

static bool g_console = false;

static void OpenConsole()
{
    if (g_console) return;
    g_console = true;
    AllocConsole();
    FILE* f = nullptr;
    freopen_s(&f, "CONOUT$", "w", stdout);
    freopen_s(&f, "CONOUT$", "w", stderr);
    freopen_s(&f, "CONIN$", "r", stdin);
    std::cout.clear();
    std::cerr.clear();
    std::cin.clear();
}

// data/ klasörünü bul: çalışma klasörü, exe'nin yanı ya da proje klasörü (x64\Release\..\..)
// Böylece exe'ye çift tıklanınca da aynı kayıtlar (hesaplar, rezervasyonlar, harita) kullanılır.
static void UseDataFolder()
{
    try
    {
        System::String^ cwd = System::Environment::CurrentDirectory;
        if (System::IO::Directory::Exists(System::IO::Path::Combine(cwd, L"data"))) return;
        System::String^ dir = System::AppDomain::CurrentDomain->BaseDirectory;
        for (int i = 0; i < 4 && dir != nullptr; i++)
        {
            if (System::IO::Directory::Exists(System::IO::Path::Combine(dir, L"data")))
            {
                System::Environment::CurrentDirectory = dir;
                return;
            }
            System::IO::DirectoryInfo^ parent = System::IO::Directory::GetParent(dir->TrimEnd(gcnew cli::array<wchar_t> { L'\\', L'/' }));
            if (parent == nullptr) dir = nullptr;
            else dir = parent->FullName;
        }
        // Hiç yoksa exe'nin yanında oluşturulur
        System::Environment::CurrentDirectory = System::AppDomain::CurrentDomain->BaseDirectory;
    }
    catch (System::Exception^) {}
}

[System::STAThread]
int main(cli::array<System::String^>^ args)
{
    UseDataFolder();

    // Varsayılan: giriş ekranıyla pencereli uygulama
    int secim = 2;
    if (args != nullptr && args->Length > 0)
    {
        System::String^ a = args[0]->Trim()->ToLowerInvariant();
        if (System::String::Equals(a, L"--konsol")) secim = 1;
        else if (System::String::Equals(a, L"--test")) secim = 4;
        else if (System::String::Equals(a, L"--demo")) secim = 3;
        else if (System::String::Equals(a, L"--menu")) secim = 0;
        // "--gui" (Kampüs Kurulumu sonrası yeniden açılış) ve diğerleri: giriş ekranı
    }

    if (secim == 0)
    {
        OpenConsole();
        std::cout << "=== KAMPUS AGI ===\n";
        std::cout << "1) Konsol menusu\n";
        std::cout << "2) Gorsel arayuz (giris ekraniyla)\n";
        std::cout << "3) Gorsel arayuz (demo: giris atlanir)\n";
        std::cout << "4) Birim testleri\n";
        std::cout << "Secimin: ";
        std::cin >> secim;
    }

    if (secim == 2 || secim == 3)
    {
        System::Windows::Forms::Application::EnableVisualStyles();
        System::Windows::Forms::Application::SetCompatibleTextRenderingDefault(false);

        System::String^ fullName = nullptr;
        System::String^ email = nullptr;
        System::String^ department = nullptr;
        bool isGuest = false;

        if (secim == 2)
        {
            CampusReservationNetwork::LoginForm^ login = gcnew CampusReservationNetwork::LoginForm();
            if (login->ShowDialog() != System::Windows::Forms::DialogResult::OK)
                return 0;   // giriş yapılmadan kapatıldı
            fullName = login->ResultFullName;
            email = login->ResultEmail;
            department = login->ResultDepartment;
            isGuest = login->ResultIsGuest;
        }

        CampusReservationNetwork::MainScreen^ mainForm = gcnew CampusReservationNetwork::MainScreen();
        if (fullName != nullptr)
            mainForm->SetCurrentUser(fullName, email, department, isGuest);
        System::Windows::Forms::Application::Run(mainForm);
    }
    else if (secim == 4)
    {
        OpenConsole();
        int hataSayisi = SmartCampus::runAllTests(std::cout);
        if (hataSayisi == 0)
            std::cout << "\nTum testler gecti.\n";
        else
            std::cout << "\nBazi testler basarisiz!\n";
        std::cout << "Kapatmak icin Enter'a bas...";
        std::cin.ignore(10000, '\n');
        std::cin.get();
        return hataSayisi == 0 ? 0 : 1;
    }
    else
    {
        OpenConsole();
        SmartCampus::CLIMenu app;
        app.run();
    }
    return 0;
}
