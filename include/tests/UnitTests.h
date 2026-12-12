#pragma once
// =====================================================================
//  UnitTests.h  -  Kampus Agi cekirdek birim testleri
//  Konsol menusunde "4) Birim testleri" ile calisir.
//  Her test bir veri yapisinin dogru calistigini ve karmasiklik
//  iddiasini (or. AVL yuksekligi ~ log n) kontrol eder.
// =====================================================================
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <cctype>
#include "HashTable.h"
#include "MinHeap.h"
#include "AVLTree.h"
#include "Trie.h"
#include "SortSearchEngine.h"
#include "ActionStack.h"
#include "WaitlistQueue.h"
#include "CampusGraph.h"
#include "BarterGraph.h"
#include "LockerEscrowManager.h"
#include "GhostBusterEngine.h"
#include "SensoryFilter.h"
#include "Reservation.h"
#include "User.h"
#include "FileManager.h"
#include <cstdio>
#include <fstream>

namespace SmartCampus {

    struct TestContext {
        std::ostream* out;
        int passed;
        int failed;

        TestContext(std::ostream& o) : out(&o), passed(0), failed(0) {}

        void check(bool ok, const std::string& name) {
            if (ok) { passed++; *out << "  [OK]   " << name << "\n"; }
            else { failed++; *out << "  [HATA] " << name << "\n"; }
        }

        void section(const std::string& title) {
            *out << "\n" << title << "\n";
        }
    };

    struct TestIntLess { bool operator()(int a, int b) const { return a < b; } };
    struct TestPairLess {
        bool operator()(const std::pair<int, int>& a, const std::pair<int, int>& b) const { return a.first < b.first; }
    };
    struct TestPairKey { int operator()(const std::pair<int, int>& p) const { return p.first; } };
    struct TestIntKey { int operator()(int v) const { return v; } };

    // ------------------------------------------------------------------
    inline void testAvl(TestContext& t) {
        t.section("AVL agaci");
        AVLTree<int, int> tree;
        for (int i = 1; i <= 1000; i++) tree.insert(i, i * 10);
        t.check(tree.size() == 1000, "1000 sirali ekleme sonrasi boyut 1000");
        double bound = 1.45 * std::log2(1000.0 + 2.0);
        t.check(tree.height() <= static_cast<int>(bound), "yukseklik <= 1.45 log2(n): dengeli");
        int* v = tree.search(777);
        t.check(v != nullptr && *v == 7770, "arama(777) dogru degeri buldu");
        t.check(tree.getLastOpComparisons() <= tree.height() + 1, "arama karsilastirmasi <= yukseklik + 1");
        t.check(tree.search(5000) == nullptr, "olmayan anahtar nullptr");
        t.check(tree.remove(500) && tree.search(500) == nullptr && tree.size() == 999, "silme calisti");
        std::vector<int> list = tree.getInOrderList();
        bool sorted = true;
        for (size_t i = 1; i < list.size(); i++) if (list[i - 1] > list[i]) sorted = false;
        t.check(sorted, "in-order liste sirali");
    }

    inline void testSorting(TestContext& t) {
        t.section("Siralama ve arama");
        std::vector<int> r;
        srand(7);
        for (int i = 0; i < 5000; i++) r.push_back(rand() % 1000);
        std::vector<int> q = r, m = r;
        SortSearchEngine::quickSort(q, TestIntLess());
        SortSearchEngine::mergeSort(m, TestIntLess());
        bool qs = true, ms = true;
        for (size_t i = 1; i < q.size(); i++) { if (q[i - 1] > q[i]) qs = false; if (m[i - 1] > m[i]) ms = false; }
        t.check(qs, "QuickSort rastgele veriyi siraladi");
        t.check(ms, "MergeSort rastgele veriyi siraladi");

        std::vector<int> same(20000, 7);
        AlgorithmMetrics me = SortSearchEngine::quickSort(same, TestIntLess());
        t.check(me.comparisons < 3LL * 20000, "QuickSort hepsi esit veride O(n) (3 yollu bolme)");

        std::vector<std::pair<int, int>> pairs;
        for (int i = 0; i < 200; i++) pairs.push_back(std::make_pair(i % 3, i));
        SortSearchEngine::mergeSort(pairs, TestPairLess());
        bool stable = true;
        for (size_t i = 1; i < pairs.size(); i++)
            if (pairs[i - 1].first == pairs[i].first && pairs[i - 1].second > pairs[i].second) stable = false;
        t.check(stable, "MergeSort kararli (esit anahtarlarin sirasi korunur)");

        AlgorithmMetrics bm;
        int idx = SortSearchEngine::binarySearch(m, m[2500], TestIntKey(), bm);
        t.check(idx >= 0 && m[idx] == m[2500], "Binary Search elemani buldu");
        t.check(bm.comparisons <= 14, "Binary Search <= log2(5000)+1 adim");

        std::vector<int> caps;
        int raw[8] = { 1, 1, 2, 4, 6, 6, 8, 30 };
        for (int i = 0; i < 8; i++) caps.push_back(raw[i]);
        AlgorithmMetrics lm;
        int lb = SortSearchEngine::lowerBound(caps, 5, TestIntKey(), lm);
        t.check(lb == 4, "lowerBound: en az 5 kisilik ilk oda (6 kisilik) bulundu");
        t.check(SortSearchEngine::lowerBound(caps, 50, TestIntKey(), lm) == -1, "lowerBound: yoksa -1");
    }

    inline void testTrie(TestContext& t) {
        t.section("Trie (otomatik tamamlama)");
        Trie trie;
        trie.insert("Kutuphane Grup Odasi 3", "LIB-G03");
        trie.insert("Kutuphane Sessiz Masa 1", "LIB-D01");
        trie.insert("Kulaklik", "ITEM-2");
        trie.insert("#VeriYapilari", "LIB-D01");
        std::vector<std::string> s = trie.getAutocompleteSuggestions("kut", 10);
        t.check(s.size() == 2, "\"kut\" icin 2 oneri (buyuk/kucuk harf duyarsiz)");
        t.check(trie.getAutocompleteSuggestions("ku", 10).size() == 3, "\"ku\" icin 3 oneri");
        t.check(trie.searchExact("kulaklik"), "tam eslesme");
        std::vector<std::string> ids = trie.getLinkedIds("#veriyapilari");
        t.check(ids.size() == 1 && ids[0] == "LIB-D01", "#etiket masaya baglandi");
        t.check(trie.getAutocompleteSuggestions("xyz", 10).empty(), "eslesmeyen onek bos");
    }

    inline void testStackQueueHeap(TestContext& t) {
        t.section("Stack, Queue, Min-Heap, Oncelikli kuyruk");
        ActionStack<int> st;
        st.push(1); st.push(2); st.push(3);
        t.check(st.pop() == 3 && st.pop() == 2 && st.size() == 1, "Stack LIFO");

        WaitlistQueue<int> q;
        q.enqueue(1); q.enqueue(2); q.enqueue(3);
        t.check(q.dequeue() == 1 && q.dequeue() == 2 && q.size() == 1, "Queue FIFO");

        GhostTimerMinHeap h;
        h.push(GhostWatchItem(1, "A", "u", 50, false));
        h.push(GhostWatchItem(2, "B", "u", 10, false));
        h.push(GhostWatchItem(3, "C", "u", 30, false));
        t.check(h.popMin().deadlineMinutes == 10 && h.popMin().deadlineMinutes == 30, "Min-Heap en yakin sureyi verir");

        PriorityWaitlist pq;
        pq.push(WaitlistEntry("m1", "Misafir", "LIB", 100, 100, false));
        pq.push(WaitlistEntry("s1", "Ogrenci A", "LIB", 120, 70, true));
        pq.push(WaitlistEntry("s2", "Ogrenci B", "LIB", 130, 95, true));
        t.check(pq.pop().userId == "s2" && pq.pop().userId == "s1" && pq.pop().userId == "m1",
            "Sinav haftasi: ogrenci > misafir, sonra guven puani");

        WaitlistQueue<WaitlistEntry> fifo;
        fifo.enqueue(WaitlistEntry("m1", "Misafir", "LIB", 100, 100, false));
        fifo.enqueue(WaitlistEntry("s1", "Ogrenci", "LIB", 120, 80, true));
        PriorityWaitlist::reorder(fifo);
        t.check(fifo.front().userId == "s1", "FIFO kuyruk oncelige gore yeniden dizildi");
    }

    inline void buildTestCampus(CampusGraph& g) {
        const char* ids[8] = { "ANA-GIRIS", "A-BLOK", "B-BLOK", "DOLAP", "KUTUPHANE", "YEMEKHANE", "SPOR", "OTOPARK" };
        double xs[8] = { 0, 60, 120, 115, 150, 90, 220, 30 };
        double ys[8] = { 0, 20, 40, 45, 100, 120, 160, -40 };
        for (int i = 0; i < 8; i++)
            g.addFacility(FacilityNode(ids[i], ids[i], ids[i], FacilityType::BLOCK_CLASSROOM, 10, 40, false, false, false, xs[i], ys[i]));
        g.addPath("ANA-GIRIS", "OTOPARK", 60, 45, true);
        g.addPath("ANA-GIRIS", "A-BLOK", 85, 65, true);
        g.addPath("A-BLOK", "B-BLOK", 70, 55, true);
        g.addPath("A-BLOK", "YEMEKHANE", 110, 90, false);
        g.addPath("B-BLOK", "DOLAP", 15, 15, true);
        g.addPath("DOLAP", "YEMEKHANE", 95, 75, true);
        g.addPath("DOLAP", "KUTUPHANE", 80, 60, true);
        g.addPath("YEMEKHANE", "KUTUPHANE", 65, 50, true);
        g.addPath("KUTUPHANE", "SPOR", 160, 125, true);
    }

    inline void testGraph(TestContext& t) {
        t.section("Kampus grafi: Dijkstra ve A*");
        CampusGraph g;
        buildTestCampus(g);
        RouteResult d = g.findShortestPath("ANA-GIRIS", "KUTUPHANE");
        t.check(d.found && std::fabs(d.totalDistance - 250.0) < 0.01, "Dijkstra: giris -> kutuphane 250 m");
        t.check(d.path.size() == 5 && d.path.front() == "ANA-GIRIS" && d.path.back() == "KUTUPHANE", "Dijkstra yolu 5 durak");
        RouteResult a = g.findShortestPathAStar("ANA-GIRIS", "KUTUPHANE");
        t.check(a.found && std::fabs(a.totalDistance - d.totalDistance) < 0.01, "A* Dijkstra ile ayni mesafeyi buldu");
        t.check(a.visitedNodes <= d.visitedNodes, "A* en fazla Dijkstra kadar dugum gezdi");
        t.check(g.getHeuristicScale() > 0.0, "A* sezgi katsayisi disaridan okunabiliyor ve pozitif");
        t.check(static_cast<int>(d.visitedOrder.size()) == d.visitedNodes && !d.visitedOrder.empty() &&
            d.visitedOrder.front() == "ANA-GIRIS" && d.visitedOrder.back() == "KUTUPHANE",
            "Dijkstra gezdigi dugumleri sirasiyla kaydetti (haritada gosterilir)");
        t.check(static_cast<int>(a.visitedOrder.size()) == a.visitedNodes && !a.visitedOrder.empty() &&
            a.visitedOrder.back() == "KUTUPHANE", "A* gezdigi dugumleri sirasiyla kaydetti");
        RouteResult acc = g.findShortestPath("A-BLOK", "YEMEKHANE", true);
        t.check(acc.found && acc.totalDistance > 110.0, "engelsiz rota merdivenli kestirmeyi kullanmadi");
        RouteResult none = g.findShortestPath("ANA-GIRIS", "YOK");
        t.check(!none.found, "olmayan hedef: yol yok");
        HashTable<std::string, double> all = g.distancesFrom("ANA-GIRIS");
        t.check(std::fabs(all["SPOR"] - 410.0) < 0.01, "tek kaynaktan tum mesafeler (spor 410 m)");
    }

    inline void testBarter(TestContext& t) {
        t.section("Dongusel takas (DFS) ve akilli dolap");
        BarterGraph g;
        g.addListing(BarterItem(1, "u1", "A", "Suluk", "Kulaklik"));
        g.addListing(BarterItem(2, "u2", "B", "Kulaklik", "Kitap"));
        g.addListing(BarterItem(4, "u4", "D", "Hesap makinesi", "Powerbank"));
        t.check(g.detectAllBarterCycles(4).empty(), "A ve B varken dongu yok (bekleniyor)");

        g.addListing(BarterItem(3, "u3", "C", "kitap", "SULUK"));   // buyuk/kucuk harf farki olsa da eslesir
        std::vector<BarterCycle> c = g.detectAllBarterCycles(4);
        t.check(c.size() == 1 && c[0].participants.size() == 3, "C eklenince 3'lu dongu yakalandi");
        if (c.size() == 1) {
            bool order = true;
            for (size_t i = 0; i < c[0].participants.size(); i++) {
                const BarterItem& x = c[0].participants[i];
                const BarterItem& y = c[0].participants[(i + 1) % c[0].participants.size()];
                std::string want = x.requestedItem, give = y.offeredItem;
                for (size_t k = 0; k < want.size(); k++) want[k] = static_cast<char>(std::tolower(static_cast<unsigned char>(want[k])));
                for (size_t k = 0; k < give.size(); k++) give[k] = static_cast<char>(std::tolower(static_cast<unsigned char>(give[k])));
                if (want != give) order = false;
            }
            t.check(order, "dongu sirasi: her kisi bir sonrakinin esyasini istiyor");
        }
        t.check(g.detectAllBarterCycles(2).empty(), "zincir siniri 2 iken 3'lu dongu dondurulmedi");

        BarterGraph two;
        two.addListing(BarterItem(10, "x", "X", "Top", "Raket"));
        two.addListing(BarterItem(11, "y", "Y", "Raket", "Top"));
        two.addListing(BarterItem(12, "z", "Z", "Raket", "Top"));
        std::vector<BarterCycle> tc = two.detectAllBarterCycles(4);
        t.check(tc.size() == 1, "ortak kisiyi paylasan donguler ayiklandi (bir kisi tek takasta)");

        BarterGraph self;
        self.addListing(BarterItem(20, "same", "S", "Kalem", "Defter"));
        self.addListing(BarterItem(21, "same", "S", "Defter", "Kalem"));
        t.check(self.detectAllBarterCycles(4).empty(), "kisi kendisiyle takas edemez");

        LockerEscrowManager lockers;
        int before = lockers.getAvailableLockerCount();
        bool started = !c.empty() && lockers.initiateCycleEscrow(c[0], g);
        t.check(started, "dolaplar ve birakma PIN'leri atandi");
        if (started) {
            BarterItem* first = g.getListing(c[0].participants[0].itemId);
            t.check(first->dropOffPin.size() == 6, "PIN 6 haneli");
            for (const BarterItem& p : c[0].participants) {
                BarterItem* it = g.getListing(p.itemId);
                std::string pin = it->dropOffPin;
                lockers.confirmDropOff(c[0].cycleId, p.itemId, pin, g);
            }
            bool ready = true;
            for (const BarterItem& p : c[0].participants)
                if (g.getListing(p.itemId)->state != EscrowState::READY_FOR_PICKUP) ready = false;
            t.check(ready, "herkes birakinca teslim alma PIN'leri acildi");
            for (const BarterItem& p : c[0].participants) {
                BarterItem* it = g.getListing(p.itemId);
                std::string pin = it->pickUpPin;
                lockers.confirmPickUp(p.itemId, pin, g);
            }
            t.check(lockers.getAvailableLockerCount() == before, "takas bitince tum dolaplar bosaldi");
            t.check(g.detectAllBarterCycles(4).empty(), "tamamlanan ilanlar yeniden eslesmez");
        }
    }

    inline void testServices(TestContext& t) {
        t.section("GhostBuster, ceza ve uyum puani");
        AVLTree<int, Reservation> tree;
        Reservation r(1, "u1", "LIB-D01", 600, 720, 1);
        tree.insert(1, r);
        HashTable<std::string, User> users;
        users["u1"] = User("u1", "Test", "Bilgisayar", 100);
        HashTable<std::string, WaitlistQueue<WaitlistEntry>> waits;
        waits["LIB-D01"].enqueue(WaitlistEntry("u2", "Siradaki", "LIB-D01", 590, 90, true));

        GhostBusterEngine ghost;
        ghost.setPenaltyPoints(20);
        ghost.watchNewReservation(r, 15);
        t.check(ghost.processExpiredTimers(610, tree, users, waits).empty(), "sure dolmadan dusurulmedi");
        std::vector<std::string> log = ghost.processExpiredTimers(616, tree, users, waits);
        t.check(log.size() == 1, "15 dk dolunca rezervasyon dustu");
        t.check(tree.search(1)->status == ReservationStatus::CANCELLED_NOSHOW, "durum: gelinmedi");
        t.check(users["u1"].trustScore == 80, "ayarli ceza uygulandi (100 - 20)");
        t.check(waits["LIB-D01"].isEmpty(), "yer bekleme listesindeki kisiye devredildi");

        Reservation ok(2, "u1", "LIB-D02", 600, 720, 1);
        tree.insert(2, ok);
        ghost.watchNewReservation(ok, 15);
        tree.search(2)->performCheckIn("u1");
        ghost.processExpiredTimers(700, tree, users, waits);
        t.check(tree.search(2)->status == ReservationStatus::ACTIVE, "check-in yapan dusurulmedi");

        FacilityNode quiet("Q", "Sessiz", "", FacilityType::LIBRARY_DESK, 1, 22, true, true, true);
        FacilityNode loud("L", "Gurultulu", "", FacilityType::LIBRARY_DESK, 6, 60, false, false, false);
        std::vector<FacilityNode> nodes;
        nodes.push_back(loud);
        nodes.push_back(quiet);
        SensoryPreferences pref;
        pref.maxNoiseDb = 30;
        pref.needPowerOutlet = true;
        AlgorithmMetrics m;
        std::vector<ScoredFacility> ranked = SensoryFilter::filterAndRank(nodes, pref, true, m);
        t.check(ranked.size() == 2 && ranked[0].facility.facilityId == "Q", "uyum puani: sessiz ve prizli masa ustte");
    }

    inline void testPeakAndHandoff(TestContext& t) {
        t.section("Yogun saat kurali ve bekleme listesi devri");
        User low("u9", "Dusuk", "Bilgisayar", 35);
        User good("u8", "Yuksek", "Bilgisayar", 80);
        t.check(User::isPeakTime(13 * 60, 14 * 60, 2), "sali 13:00 yogun saat");
        t.check(!User::isPeakTime(13 * 60, 14 * 60, 6), "cumartesi yogun saat yok");
        t.check(User::isPeakTime(11 * 60, 13 * 60, 3), "12:00'ye tasan aralik da yogun sayilir");
        t.check(!User::isPeakTime(9 * 60, 12 * 60, 3), "12:00'de biten aralik yogun degil");
        t.check(!low.canBookAt(13 * 60, 14 * 60, 2) && low.canBookAt(9 * 60, 11 * 60, 2),
            "puan 40 alti: yogun saat kapali, sabah acik");
        t.check(good.canBookAt(13 * 60, 14 * 60, 2), "puan 40 ve ustu: yogun saat acik");

        AVLTree<int, Reservation> tree;
        Reservation r(1, "u1", "KUT-G03", 13 * 60, 15 * 60, 1);
        tree.insert(1, r);
        HashTable<std::string, User> users;
        users["u1"] = User("u1", "Gelmeyen", "Mimarlik", 100);
        users["u9"] = low;
        users["u8"] = good;
        HashTable<std::string, WaitlistQueue<WaitlistEntry>> waits;
        waits["KUT-G03"].enqueue(WaitlistEntry("u9", "Dusuk", "KUT-G03", 700, 35, true));
        waits["KUT-G03"].enqueue(WaitlistEntry("u8", "Yuksek", "KUT-G03", 710, 80, true));

        GhostBusterEngine ghost;
        ghost.setCurrentDay(2);
        ghost.setCheckInLimit(15);
        ghost.watchNewReservation(r, 15);
        std::vector<std::string> log = ghost.processExpiredTimers(13 * 60 + 16, tree, users, waits);
        std::vector<int> handed = ghost.takeHandoffs();
        t.check(handed.size() == 1 && log.size() == 2, "yer bekleme listesine devredildi (1 kisi atlandi)");
        if (handed.size() == 1) {
            Reservation* h = tree.search(handed[0]);
            t.check(h != nullptr && h->userId == "u8" && h->status == ReservationStatus::PENDING_CHECKIN,
                "puani dusuk kisi atlandi, siradaki uygun kisiye yeni rezervasyon acildi");
            t.check(h != nullptr && h->startTimeMinutes == 13 * 60 + 16 && h->endTimeMinutes == 15 * 60,
                "devir anindan bitis saatine kadar verildi");
            t.check(users["u8"].activeReservationCount == 1, "devir alanin aktif rezervasyon sayisi artti");
        }
        Reservation* old = tree.search(1);
        t.check(old != nullptr && old->status == ReservationStatus::CANCELLED_NOSHOW, "gelmeyen kisinin kaydi gecmiste kaldi");
        t.check(ghost.takeHandoffs().empty(), "devir listesi bir kez okunur");
        ghost.processExpiredTimers(13 * 60 + 16 + 15, tree, users, waits);
        Reservation* again = handed.empty() ? nullptr : tree.search(handed[0]);
        t.check(again != nullptr && again->status == ReservationStatus::CANCELLED_NOSHOW,
            "devir alan da check-in yapmazsa sure dolunca duser");
    }

    inline void testFiles(TestContext& t) {
        t.section("Kalici kayit (JSON / CSV)");
        AVLTree<int, Reservation> tree;
        Reservation r(7, "2026001", "KUT-G04", 600, 720, 1);
        r.status = ReservationStatus::ACTIVE;
        r.date = "2026-12-01";
        r.purpose = "Proje / grup calismasi";
        tree.insert(7, r);
        const std::string resFile = "unit_test_reservations.json";
        bool saved = FileManager::saveReservationsJSON(resFile, tree);
        AVLTree<int, Reservation> back;
        bool loaded = FileManager::loadReservationsJSON(resFile, back);
        Reservation* b = back.search(7);
        t.check(saved && loaded && b != nullptr, "rezervasyon JSON'a yazilip geri okundu");
        if (b != nullptr) {
            t.check(b->date == "2026-12-01" && b->purpose == "Proje / grup calismasi", "tarih ve amac korundu");
            t.check(b->status == ReservationStatus::ACTIVE && b->startTimeMinutes == 600, "durum ve saat korundu");
        }
        std::remove(resFile.c_str());

        HashTable<std::string, User> users;
        users["2026001"] = User("2026001", "Eylul Ucar", "Bilgisayar", 85);
        const std::string userFile = "unit_test_users.csv";
        FileManager::saveUsersCSV(userFile, users);
        {
            std::ofstream bad(userFile.c_str(), std::ios::app);
            bad << "2026009,Bozuk,Satir,yuz,0,0\n";   // sayi yerine yazi: atlanmali
        }
        HashTable<std::string, User> readBack;
        FileManager::loadUsersCSV(userFile, readBack);
        t.check(readBack.count("2026001") == 1 && readBack["2026001"].trustScore == 85, "guven puani CSV'den geri okundu");
        t.check(readBack.count("2026009") == 0, "bozuk CSV satiri programi cokertmeden atlandi");
        std::remove(userFile.c_str());

        BarterGraph g;
        BarterItem item(101, "2026001", "Eylul U.", "kitap", "suluk");
        g.addListing(item);
        const std::string barterFile = "unit_test_barter.json";
        FileManager::saveBarterItemsJSON(barterFile, g);
        BarterGraph g2;
        FileManager::loadBarterItemsJSON(barterFile, g2);
        BarterItem* it = g2.getListing(101);
        t.check(it != nullptr && it->offeredItem == "kitap" && it->requestedItem == "suluk", "takas ilani JSON'dan geri okundu");
        std::remove(barterFile.c_str());
    }

    // Kendi yazdigimiz hash tablosu, min-heap ve HeapSort (hazir kutuphane yerine)
    inline void testOwnStructures(TestContext& t) {
        t.section("Kendi Hash Tablomuz, Min-Heap ve HeapSort");
        HashTable<std::string, int> table;
        for (int i = 0; i < 500; i++) table["oda-" + std::to_string(i)] = i;   // 16 kovadan baslar, buyumek zorunda kalir
        t.check(table.size() == 500 && table["oda-321"] == 321, "500 eleman eklendi, buyudukten sonra da bulunuyor");
        table["oda-321"] = 999;
        t.check(table.size() == 500 && table.at("oda-321") == 999, "ayni anahtar guncellendi, eleman sayisi artmadi");
        t.check(table.erase("oda-7") == 1 && table.count("oda-7") == 0 && table.size() == 499, "silme calisti");
        t.check(table.erase("yok") == 0, "olmayan anahtari silmek 0 dondurur");
        int visited = 0;
        for (auto& kayit : table) { if (kayit.second >= 0) visited++; }
        t.check(visited == 499, "gezinti (iterator) tum elemanlari bir kez dolasti");
        HashTable<std::string, int> copy = table;
        copy["yeni"] = 1;
        t.check(copy.size() == 500 && table.size() == 499, "kopya bagimsiz (derin kopya)");

        MinHeap<int> heap;
        int values[8] = { 42, 7, 19, 3, 88, 7, 1, 50 };
        for (int i = 0; i < 8; i++) heap.push(values[i]);
        bool ordered = true;
        int last = -1;
        while (!heap.empty()) { int v = heap.pop(); if (v < last) ordered = false; last = v; }
        t.check(ordered, "Min-Heap elemanlari kucukten buyuge verdi");

        std::vector<int> data;
        for (int i = 0; i < 1000; i++) data.push_back((i * 7919) % 1000);
        SortSearchEngine::heapSort(data, TestIntLess());
        bool sorted = true;
        for (size_t i = 1; i < data.size(); i++) if (data[i - 1] > data[i]) sorted = false;
        t.check(sorted, "HeapSort 1000 elemani dogru siraladi");
    }

    // Tum testleri calistirir; basarisiz test sayisini dondurur
    inline int runAllTests(std::ostream& out) {
        TestContext t(out);
        out << "=== KAMPUS AGI BIRIM TESTLERI ===\n";
        testAvl(t);
        testSorting(t);
        testTrie(t);
        testStackQueueHeap(t);
        testOwnStructures(t);
        testGraph(t);
        testBarter(t);
        testServices(t);
        testPeakAndHandoff(t);
        testFiles(t);
        out << "\nSonuc: " << t.passed << " basarili, " << t.failed << " basarisiz\n";
        return t.failed;
    }
}
