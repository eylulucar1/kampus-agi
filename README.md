<p align="center">
  <img src="docs/img/banner.jpg" alt="Kampüs Ağı: kampüste yer ayır, rotanı bul, eşyanı döngüsel takasla değiştir" width="100%">
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white" alt="C++17">
  <img src="https://img.shields.io/badge/C%2B%2B%2FCLI-WinForms-512BD4?logo=dotnet&logoColor=white" alt="C++/CLI WinForms">
  <img src="https://img.shields.io/badge/.NET%20Framework-4.7.2-5C2D91" alt=".NET Framework 4.7.2">
  <img src="https://img.shields.io/badge/platform-Windows-0078D6?logo=windows&logoColor=white" alt="Windows">
  <img src="https://img.shields.io/badge/STL%20konteyneri-yok-0d7a6a" alt="Hazır STL konteyneri yok">
</p>

<p align="center">
  <b>Veri Yapıları ve Algoritmalar dönem projesi</b> · İstanbul Medeniyet Üniversitesi
</p>

---

**Kampüs Ağı** öğrencilerin kampüsteki **masa, derslik, spor sahası, otopark ve yemekhane** yerlerini ayırdığı, en kısa yürüme yolunu bulduğu ve eşyalarını **2–4 kişilik döngüsel takas zincirleriyle** akıllı dolaplar üzerinden değiştirdiği bir masaüstü uygulamasıdır.

Projenin asıl amacı, derste gördüğümüz veri yapılarını gerçek bir problemde kullanmak. Bu yüzden **bütün veri yapıları ve algoritmalar elle yazıldı**. Kuyruk, yığın, AVL, Trie, heap, hash tablosu, graf, Dijkstra, A*, DFS, QuickSort, MergeSort, HeapSort ve ikili arama dahil.

## İçindekiler

- [Öne çıkanlar](#-öne-çıkanlar)
- [Ekranlar](#-ekranlar)
- [Hangi özellikte hangi veri yapısı?](#-hangi-özellikte-hangi-veri-yapısı)
- [Karmaşıklık tablosu](#%EF%B8%8F-karmaşıklık-tablosu)
- [Döngüsel takas nasıl çalışır?](#-döngüsel-takas-nasıl-çalışır)
- [Mimari](#%EF%B8%8F-mimari)
- [Çalıştırma](#-çalıştırma)
- [Kalıcı veri](#-kalıcı-veri)
- [Göztepe kampüs haritası](#-göztepe-kampüs-haritası)
- [Sınırlar ve sonraki adımlar](#-sınırlar-ve-sonraki-adımlar)

## ✨ Öne çıkanlar

| | Özellik | Arkasındaki fikir |
|---|---|---|
| 📅 | **Akıllı rezervasyon** | Sessiz / fısıltı / grup ortamı, priz ve pencere tercihi. Rezervasyonlar ID'ye göre **AVL ağacında**. |
| ⏳ | **Bekleme listesi** | Yer doluysa **kuyruğa** gir. Sınav haftasında öğrenciler önce gelir (**Max-Heap**). |
| 👻 | **Hayalet masa avcısı** | 15 dakikada check-in yapılmayan yer boşa çıkar. Sayaçlar **Min-Heap**'te. |
| 🗺️ | **Kampüs haritası** | Binalar düğüm, yollar kenar. En kısa yol **Dijkstra**, hedefe yönelik **A\***. Engelsiz rota merdivenleri atlar. |
| 🔁 | **Döngüsel takas** | "Ben kitap veriyorum, suluk istiyorum." Sistem **DFS ile döngü** bulur, 3–4 kişilik zinciri kurar. |
| 🔐 | **Akıllı dolap emaneti** | Herkes eşyasını bırakmadan kimse teslim alamaz. Bırakma ve teslim için ayrı PIN'ler. |
| 🔎 | **Arama önerisi** | "kü" yazınca "Kütüphane". **Trie** ile kelime uzunluğunda, O(L). |
| ↩️ | **Geri al** | Son işlem **yığından** çıkar ve tersi uygulanır. |
| 🛡️ | **Güvenli hesaplar** | Şifreler açık saklanmaz, yalnızca tuzlu **PBKDF2** özeti tutulur. |
| 📊 | **Geliştirici paneli** | `Ctrl + Shift + D`: canlı Big-O tablosu, sıralama yarışı ve veri yapısı testleri. |

## 📸 Ekranlar

<table>
  <tr>
    <td width="50%"><img src="docs/img/giris.jpg" alt="Giriş ekranı"><p align="center"><b>Giriş</b> · okul numarası ya da e-posta</p></td>
    <td width="50%"><img src="docs/img/ana-sayfa.jpg" alt="Ana sayfa"><p align="center"><b>Ana sayfa</b> · canlı doluluk, duyurular, açılış saatleri</p></td>
  </tr>
  <tr>
    <td><img src="docs/img/harita.jpg" alt="Kampüs haritası ve rota"><p align="center"><b>Harita</b> · Halı Saha → Kütüphane, 816 m (Dijkstra)</p></td>
    <td><img src="docs/img/takas.jpg" alt="Akıllı dolap takası"><p align="center"><b>Takas</b> · ilan havuzu ve takas zinciri</p></td>
  </tr>
  <tr>
    <td><img src="docs/img/rezervasyonlarim.jpg" alt="Rezervasyonlarım"><p align="center"><b>Rezervasyonlarım</b> · check-in, güven puanı, bekleme listesi</p></td>
    <td><img src="docs/img/gelistirici-paneli.jpg" alt="Geliştirici paneli"><p align="center"><b>Geliştirici paneli</b> · Big-O tablosu ve sıralama yarışı</p></td>
  </tr>
</table>

> Geliştirici panelindeki ölçüm: AVL ağacına **10.000 sıralı anahtar** eklenince yükseklik **14** kalıyor (log₂ n ≈ 13,3). Aynı veri düz bir ikili arama ağacına eklenseydi yükseklik 10.000 olurdu.

## 🧠 Hangi özellikte hangi veri yapısı?

```mermaid
%%{init: {"flowchart": {"nodeSpacing": 14, "rankSpacing": 60}}}%%
flowchart LR
    G["🔑 Giriş · kullanıcı bulma"] --> HT["Hash tablosu · O(1)"]
    A["🔎 Arama kutusu"] --> TR["Trie · O(L)"]
    R["📅 Rezervasyonlar"] --> AVL["AVL ağacı · O(log n)"]
    B["⏳ Bekleme listesi"] --> Q["Kuyruk · O(1)"]
    S["🎓 Sınav haftası önceliği"] --> MX["Max-Heap · O(log n)"]
    U["↩️ Geri al"] --> ST["Yığın · O(1)"]
    H["👻 Hayalet masa sayacı"] --> MN["Min-Heap · O(log n)"]
    M["🗺️ Kampüs haritası"] --> CG["Ağırlıklı graf · Dijkstra / A* · O((V+E) log V)"]
    T["🔁 Döngüsel takas"] --> BG["Yönlü graf · DFS · O(V+E)"]
    classDef ozellik fill:#fdf1e3,stroke:#ee8a25,color:#1d2230
    classDef yapi fill:#e3f6ef,stroke:#12a37f,color:#1d2230
    class G,A,R,B,S,U,H,M,T ozellik
    class HT,TR,AVL,Q,MX,ST,MN,CG,BG yapi
```

Yapılar birbirini de kullanır: takas grafı bir eşyayı kimin verdiğini hash tablosundan bulur, Dijkstra da sıradaki düğümü kendi yazdığımız Min-Heap'ten alır.

## ⏱️ Karmaşıklık tablosu

| Özellik | Yapı / Algoritma | Ortalama | En kötü | Bellek |
|---|---|---|---|---|
| Rezervasyon ekle / ara | AVL ağacı | O(log n) | O(log n) | O(n) |
| Arama önerisi | Trie | O(L) | O(L + K) | O(Σ·L·n) |
| En kısa yürüme rotası | Graf + Dijkstra | O((V+E) log V) | O((V+E) log V) | O(V+E) |
| Hedefe yönelik rota | A* (kuş uçuşu sezgisi) | O((V+E) log V) | O((V+E) log V) | O(V) |
| Takas dolabı seçimi | k kişi × Dijkstra | O(k (V+E) log V) | O(k (V+E) log V) | O(V) |
| Takas zinciri bulma | Yönlü graf + DFS (3 renk) | O(V+E) | O(V·E) | O(V+E) |
| Kapasite / ilan sıralama | QuickSort (3 yollu, ortanca pivot) | O(n log n) | O(n²)\* | O(log n) |
| Kronolojik sıralama | MergeSort (kararlı) | O(n log n) | O(n log n) | O(n) |
| Sıralama yarışı | HeapSort (yerinde) | O(n log n) | O(n log n) | O(1) |
| Sıralı listede arama | İkili arama, lowerBound | O(log n) | O(log n) | O(1) |
| Geri al (Undo) | Yığın | O(1) | O(1) | O(n) |
| Bekleme listesi | Kuyruk (FIFO) | O(1) | O(1) | O(n) |
| Sınav haftası önceliği | Max-Heap | O(log n) | O(log n) | O(n) |
| Hayalet masa sayacı | Min-Heap | O(log n) | O(log n) | O(n) |
| Kullanıcı / ilan / nokta bulma | Hash tablosu (ayrı zincirleme) | O(1) | O(n) | O(n) |

\* 3 yollu bölme sayesinde aynı değerlerden oluşan veride QuickSort O(n) çalışır. Özyineleme hep küçük parçaya yapıldığı için yığın derinliği O(log n) ile sınırlı kalır.

**Hazır kütüphane kullanılmadı.** C++'ın `queue`, `stack`, `priority_queue`, `map`, `unordered_map`, `sort` gibi hazır araçlarının hiçbiri yok. `std::vector` yalnızca büyüyebilen düz dizi, `std::string` de metin için kullanılıyor. Her veri yapısı dosyasının başında karmaşıklıkları yazıyor: [`include/datastructures/`](include/datastructures).

## 🔁 Döngüsel takas nasıl çalışır?

İki kişilik takas çoğu zaman olmaz: ben Ahmet'in suluğunu istiyorum ama Ahmet benim kitabımı istemiyor. Üç kişi olunca iş çözülür:

```mermaid
flowchart LR
    SEN(("Sen<br/>verir: Kitap<br/>ister: Suluk"))
    AH(("Ahmet<br/>verir: Suluk<br/>ister: Kulaklık"))
    ZE(("Zeynep<br/>verir: Kulaklık<br/>ister: Kitap"))
    AH -- "Suluk" --> SEN
    ZE -- "Kulaklık" --> AH
    SEN -- "Kitap" --> ZE
```

1. Her ilan bir **düğüm**. "A'nın istediği eşyayı B veriyor" ise A'dan B'ye **yönlü bir kenar** çizilir. Eşyayı kimin verdiği hash tablosundan O(1)'de bulunur.
2. **DFS** düğümleri üç renkle işaretler: beyaz (gezilmedi), gri (şu an yolda), siyah (bitti). Gri bir düğüme geri dönen kenar bir **döngü**, yani bir takas zinciridir.
3. Bulunan zincirler büyükten küçüğe sıralanır ve **ortak kişisi olmayanlar** seçilir. Böylece kimse aynı anda iki takasa girmez.
4. Zincirdekilere toplamda en yakın dolap istasyonu Dijkstra ile seçilir. Sonra emanet başlar:

```mermaid
sequenceDiagram
    participant S as Sen
    participant D as Akıllı dolap
    participant A as Ahmet
    participant Z as Zeynep
    S->>D: Kitabı bırak (bırakma PIN'i)
    A->>D: Suluğu bırak
    Z->>D: Kulaklığı bırak
    Note over D: Herkes bıraktı, teslim PIN'leri açılır
    D-->>S: Suluk
    D-->>A: Kulaklık
    D-->>Z: Kitap
```

## 🏗️ Mimari

```mermaid
flowchart TB
    MAIN["src/main.cpp"] --> LOGIN["LoginForm · giriş ve kayıt"]
    LOGIN --> UI["MainScreen · WinForms arayüz"]
    MAIN -->|"--konsol"| CLI["CLIMenu · konsol menüsü"]
    MAIN -->|"--test"| TEST["UnitTests · birim testleri"]
    subgraph CORE["Çekirdek · saf C++17"]
        DS["datastructures · AVL, Trie, Heap, Hash, Graf, Sıralama"]
        SV["services · GhostBuster, dolap emaneti, uyum puanı"]
        MD["models · User, Reservation, FacilityNode, BarterItem"]
    end
    UI --> CORE
    CLI --> CORE
    TEST --> CORE
    SV --> FM["FileManager"]
    FM <--> DATA[("data · CSV ve JSON")]
```

Çekirdek (`include/`, `src/`) saf C++'tır, arayüz yalnızca onu çağırır. Bu sayede aynı algoritmalar hem konsol menüsünde hem görsel arayüzde çalışır ve birim testleriyle doğrulanır.

```
kampus-agi/
├── include/
│   ├── datastructures/   AVL, Trie, HashTable, MinHeap, WaitlistQueue, ActionStack,
│   │                     CampusGraph (Dijkstra, A*), BarterGraph (DFS), SortSearchEngine
│   ├── models/           User, Reservation, FacilityNode, BarterItem
│   ├── services/         GhostBusterEngine, LockerEscrowManager, SensoryFilter, ...
│   └── tests/            UnitTests.h
├── src/                  main.cpp, CLIMenu, FileManager, GhostBuster, LockerEscrow
├── MainScreen.*          ana pencere (WinForms)
├── LoginForm.*           giriş, kayıt, şifre sıfırlama
├── CampusSetupForm.*     kampüs kurulum sihirbazı (harita, bina, yol, alan)
├── Ui*.h, MapCanvas.h    tema, animasyonlar, kartlar, zoom yapılabilen harita
├── data/kurum/           İMÜ Göztepe kampüs verisi (bina, yol, alan, harita)
└── MasaustuUygulamasi.bat  derle + masaüstü kısayolu oluştur
```

## 🚀 Çalıştırma

**Gerekenler:** Windows, Visual Studio ve içinde **"C++ ile masaüstü geliştirme"** ile **"C++/CLI desteği"** bileşenleri. Proje v145 araç takımıyla (Visual Studio 2026) hazırlandı. Visual Studio 2022 kullanıyorsan *Proje → Özellikler → Genel → Platform Araç Takımı* ayarını **v143** yap.

1. `Campus_Reservation_Network.slnx` dosyasını Visual Studio'da aç.
2. Üstten **Release · x64** seç.
3. **Ctrl + F5** ile çalıştır. Giriş ekranı açılır.

Visual Studio açmadan kullanmak için `MasaustuUygulamasi.bat` dosyasına çift tıkla. Programı derler, masaüstüne ve Başlat menüsüne **Kampüs Ağı** kısayolu koyar.

**İlk açılış:** Hesaplar depoda yok, her kurulum kendi hesaplarını oluşturur.

- Giriş ekranındaki **Üniversite / Kurum Ayarları (Rektörlük)** bağlantısı ilk seferde yönetici hesabını kurar.
- Öğrenciler **Kayıt Ol** sekmesinden okul e-postasıyla hesap açar.
- Sunum için girişi atlamak istersen `--demo` ile başlat.

| Komut satırı | Ne açılır |
|---|---|
| *(yok)* | Giriş ekranıyla görsel arayüz |
| `--demo` | Giriş atlanır, doğrudan ana ekran |
| `--konsol` | Konsol menüsü (Dijkstra ile A* karşılaştırması, öncelikli bekleme listesi, ...) |
| `--test` | Birim testleri; sonunda "Tum testler gecti" yazmalı |
| `--menu` | Eski seçim menüsü |

Visual Studio'da bunları *Proje → Özellikler → Hata Ayıklama → Komut Bağımsız Değişkenleri* kutusuna yazabilirsin.

## 💾 Kalıcı veri

Uygulama her şeyi `data/` klasöründe CSV ve JSON dosyalarında tutar. Dakikada bir ve kapanırken otomatik kaydeder.

| Dosya | İçerik |
|---|---|
| `accounts.csv` | Hesaplar. Şifreler PBKDF2 (10.000 tur) ile tuzlanıp özetlenir. |
| `student_registry.csv` | Öğrenci kaydı: okul e-postası, numara, ad, bölüm |
| `gui_reservations.json`, `gui_barter.json` | Rezervasyonlar ve bekleyen takas ilanları |
| `users_trust_score.csv` | Güven puanları |
| `settings.txt` | Kurum ayarları (yönetim paneli) |
| `kurum/` | Kampüs kurulumu: noktalar, yollar, alanlar, harita resmi |

> Gizlilik için depoya yalnızca kampüs verisi (`data/kurum/` içindeki harita, bina ve yollar) kondu. Hesaplar, rezervasyonlar ve kayıt defteri `.gitignore` ile dışarıda tutulur. Uygulama eksik dosyaları ilk açılışta kendisi oluşturur.

## 🏫 Göztepe kampüs haritası

<p align="center"><img src="data/kurum/imu_goztepe.png" alt="İMÜ Göztepe kampüs planı" width="90%"></p>

Uygulama, İstanbul Medeniyet Üniversitesi Göztepe Kampüsü'nün (Kuzey ve Güney yerleşkeleri) gerçek yerleşimiyle hazır gelir. 1 harita birimi 1 metreye karşılık gelir.

- Bina, yol ve saha geometrisi **© OpenStreetMap katkıcıları** (ODbL) verisinden çizildi. Blok adları İMÜ'nün resmi listesinden alındı.
- Başka bir okul kendi kampüsünü **Kampüs Kurulumu** sihirbazıyla kurabilir: plan resmini yükle, binaları ve yolları tıklayarak ekle, ölçeği ayarla, alanları tabloya yaz.
- Bazı kapasiteler (kütüphane salonları, yemekhane, otopark) tahmindir. Okul gerçek sayıları kurulum ekranından girebilir.

## 📌 Sınırlar ve sonraki adımlar

- Doluluk şimdilik rezervasyonlardan hesaplanıyor. Sensör ya da turnike verisi gelince yalnızca tek bir alan güncellenecek.
- E-posta doğrulama kodu ekranda gösteriliyor, gerçek e-posta gönderilmiyor.
- DFS her ilan için en az bir döngü yakalar ama graftaki **bütün** döngüleri listelemez. Hepsi için Johnson algoritması gerekir.
- Veriler tek bilgisayarda dosyada tutuluyor. Çok kullanıcılı gerçek sürüm için sunucu ve veritabanı gerekir.

---

<p align="center">
  <img src="docs/img/logo.png" width="56" alt="Kampüs Ağı simgesi"><br>
  <b>Eylül Uçar</b> · İstanbul Medeniyet Üniversitesi, Bilgisayar Mühendisliği<br>
  <sub>Veri Yapıları ve Algoritmalar dersi dönem projesi · 2026</sub>
</p>
