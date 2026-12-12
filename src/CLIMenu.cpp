#include "../include/ui/CLIMenu.h"
#include "../include/tests/UnitTests.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

namespace SmartCampus {

    // Metinleri A'dan Z'ye siralama kurali (hazir sort yerine kendi MergeSort'umuzla)
    struct TextAscending {
        bool operator()(const string& a, const string& b) const { return a < b; }
    };

    // Bugun haftanin kacinci gunu? (0 Pazar ... 6 Cumartesi) - yogun saat kurali icin
    static int todayWeekday() {
        time_t now = time(nullptr);
        tm local;
#ifdef _WIN32
        localtime_s(&local, &now);
#else
        localtime_r(&now, &local);
#endif
        return local.tm_wday;
    }

    static string clockText(int minutes) {
        char buf[8];
        snprintf(buf, sizeof(buf), "%02d:%02d", (minutes / 60) % 24, minutes % 60);
        return string(buf);
    }

    static void printRouteRun(const char* name, const RouteResult& r) {
        cout << " " << name << ": " << fixed << setprecision(0) << r.totalDistance << " m | "
            << r.visitedNodes << " dugum gezildi | " << setprecision(1) << r.elapsedMicros << " us\n";
        cout << "    Gezilen sira : ";
        for (size_t i = 0; i < r.visitedOrder.size(); i++)
            cout << r.visitedOrder[i] << (i + 1 < r.visitedOrder.size() ? " > " : "\n");
        cout << "    Rota         : ";
        for (size_t i = 0; i < r.path.size(); i++)
            cout << r.path[i] << (i + 1 < r.path.size() ? " -> " : "\n");
    }

    CLIMenu::CLIMenu() {
        loadAllData();
        ghostBuster.setCurrentDay(todayWeekday());
    }

    void CLIMenu::loadAllData() {
        FileManager::ensureSampleDataExists("data");
        FileManager::loadUsersCSV("data/users_trust_score.csv", users);
        FileManager::loadFacilitiesJSON("data/campus_locations.json", campusGraph);
        FileManager::loadEdgesCSV("data/campus_edges.csv", campusGraph);
        FileManager::loadReservationsJSON("data/active_reservations.json", reservationTree);
        FileManager::loadBarterItemsJSON("data/barter_items.json", barterGraph);

        // Mevcut en yüksek ID'leri bul
        for (const auto& r : reservationTree.getInOrderList()) {
            if (r.reservationId >= nextReservationId) nextReservationId = r.reservationId + 1;
        }
        for (const auto& b : barterGraph.getAllListings()) {
            if (b.itemId >= nextBarterItemId) nextBarterItemId = b.itemId + 1;
        }

        rebuildTrieIndex();
    }

    void CLIMenu::saveAllData() {
        FileManager::saveUsersCSV("data/users_trust_score.csv", users);
        FileManager::saveReservationsJSON("data/active_reservations.json", reservationTree);
        FileManager::saveBarterItemsJSON("data/barter_items.json", barterGraph);
        cout << "\n[KAYIT] Tum degisiklikler data/ klasorundeki JSON ve CSV dosyalarina kaydedildi.\n";
    }

    void CLIMenu::rebuildTrieIndex() {
        searchTrie.clear();
        for (const auto& pair : campusGraph.getAllFacilities()) {
            const FacilityNode& f = pair.second;
            searchTrie.insert(f.facilityId, f.facilityId);
            searchTrie.insert(f.name, f.facilityId);
            if (!f.studyTag.empty()) {
                searchTrie.insert(f.studyTag, f.facilityId);
            }
        }
        for (const auto& b : barterGraph.getAllListings()) {
            searchTrie.insert(b.offeredItem, "TAKAS-" + to_string(b.itemId));
        }
    }

    void CLIMenu::run() {
        int choice = -1;
        while (choice != 0) {
            cout << "\n================================================================\n";
            cout << "   AKILLI KAMPUS REZERVASYON & TAKAS DOLAP AGI (CLI TEST)       \n";
            cout << "================================================================\n";
            cout << " 1. Duyusal Filtre ile En Uygun Bos Alani Bul (Sensory + QuickSort)\n";
            cout << " 2. Yeni Rezervasyon Olustur / Bekleme Sirasina Gir (AVL + Queue)\n";
            cout << " 3. Son Islemi Geri Al - UNDO (ActionStack) [SENIN GOREVIN]\n";
            cout << " 4. Hizli Otomatik Tamamlama Arama (Trie)   [SENIN GOREVIN]\n";
            cout << " 5. Hayalet Masa / Silgi Birakma Kalkani Testi (MinHeap + Queue)\n";
            cout << " 6. Kampus Navigasyon & Cok Durakli Rota (Dijkstra Graf)\n";
            cout << " 7. Akilli Dolap A->B->C->A Dongusel Takas Testi (DFS + Escrow)\n";
            cout << " 8. Canli Algoritma Yarisi: QuickSort vs MergeSort vs HeapSort + BinarySearch\n";
            cout << " 9. Zaman / Uzay (Big-O) Analiz Tablosunu Goruntule\n";
            cout << "10. Dijkstra ve A* Karsilastirmasi (gezilen dugumlerle)\n";
            cout << "11. Sinav Haftasi Oncelikli Bekleme Listesi (Max-Heap)\n";
            cout << "12. Yogun Saat Kurali: Guven Puani Kontrolu (User)\n";
            cout << "13. Kapasiteye Gore Yer Bul (MergeSort + lowerBound)\n";
            cout << "14. Birim Testlerini Calistir\n";
            cout << " 0. Verileri Kaydet ve Cikis Yap\n";
            cout << "----------------------------------------------------------------\n";
            cout << "Seciminiz: ";

            if (!(cin >> choice)) {
                if (cin.eof()) { saveAllData(); break; }   // giris kapandiysa sonsuz donguye girme
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }

            switch (choice) {
            case 1: handleSensorySearch(); break;
            case 2: handleCreateReservation(); break;
            case 3: handleUndoLastAction(); break;
            case 4: handleAutocompleteSearch(); break;
            case 5: handleGhostBusterDemo(); break;
            case 6: handleCampusNavigation(); break;
            case 7: handleBarterCycleAndLocker(); break;
            case 8: handleBenchmarkArena(); break;
            case 9: handleShowBigOTable(); break;
            case 10: handleAStarComparison(); break;
            case 11: handleExamWeekPriority(); break;
            case 12: handlePeakRuleCheck(); break;
            case 13: handleCapacitySearch(); break;
            case 14: handleUnitTests(); break;
            case 0: saveAllData(); break;
            default: cout << "Gecersiz secim!\n"; break;
            }
        }
    }

    // DUYUSAL FİLTRELEME VE QUICKSORT
    void CLIMenu::handleSensorySearch() {
        SensoryPreferences pref;
        cout << "\n--- DUYUSAL & MIKRO-IKLIM ARAMA ---\n";
        cout << "Maksimum ses seviyesi (dB, ornek 40): "; cin >> pref.maxNoiseDb;
        cout << "220V Priz sart mi? (1: Evet, 0: Hayir): "; cin >> pref.needPowerOutlet;
        cout << "Type-C sarj ister misiniz? (1/0): "; cin >> pref.needTypeC;
        cout << "Pencere kenari ister misiniz? (1/0): "; cin >> pref.preferWindow;
        cout << "Ders etiketi (yoksa '-' yazin, ornek #VeriYapilari): "; cin >> pref.wantedStudyTag;
        if (pref.wantedStudyTag == "-") pref.wantedStudyTag = "";

        vector<FacilityNode> allNodes;
        for (const auto& p : campusGraph.getAllFacilities()) allNodes.push_back(p.second);

        AlgorithmMetrics metrics;
        auto ranked = SensoryFilter::filterAndRank(allNodes, pref, true, metrics);
        profiler.recordFromMetrics(metrics, "Sensory+QuickSort");

        cout << "\n[SONUCLAR - Uyum Puanina Gore Sirali]\n";
        for (const auto& item : ranked) {
            cout << " -> [" << fixed << setprecision(1) << item.matchScore << " Puan] "
                << item.facility.facilityId << " | " << item.facility.name
                << " (" << item.facility.getTypeString() << ", " << item.facility.noiseLevelDb << " dB)\n";
        }
    }

    // REZERVASYON OLUŞTURMA (AVL + STACK + WAITLIST)
    void CLIMenu::handleCreateReservation() {
        string userId, facId;
        int startMin, endMin;
        cout << "\n--- YENI REZERVASYON ---\n";
        cout << "Ogrenci ID (Ornek: 2026001): "; cin >> userId;
        cout << "Alan ID (Ornek: LIB-D01, B-BLOK-204, SAHA-FUTBOL, OTOPARK-A): "; cin >> facId;
        cout << "Baslangic dakikasi (Ornek 09:00 icin 540): "; cin >> startMin;
        cout << "Bitis dakikasi (Ornek 11:00 icin 660): "; cin >> endMin;

        // Yogun saat kurali: guven puani 40'in altindaysa hafta ici 12:00-17:00 kapali
        if (users.count(userId) && !users[userId].canBookAt(startMin, endMin, todayWeekday())) {
            cout << "[KURAL] " << users[userId].fullName << " adli ogrencinin guven puani " << users[userId].trustScore
                << ". 40'in altinda oldugu icin hafta ici 12:00-17:00 arasina rezervasyon yapamaz.\n"
                << "        Sabah veya aksam saatlerini deneyin. Her basarili check-in +5 puan kazandirir.\n";
            return;
        }

        // Çakışma kontrolü
        bool conflict = false;
        for (const auto& existing : reservationTree.getInOrderList()) {
            if (existing.facilityId == facId &&
                existing.status != ReservationStatus::CANCELLED_NOSHOW &&
                existing.overlapsWith(startMin, endMin)) {
                conflict = true;
                break;
            }
        }

        if (conflict) {
            string uName = users.count(userId) ? users[userId].fullName : userId;
            waitlists[facId].enqueue(WaitlistEntry(userId, uName, facId, startMin)); //Konsolda çakışan rezervasyonda kişi kuyruğa eklenir.
            cout << "[CAKISMA] Bu saatte alan dolu! " << uName
                << " bekleme kuyruguna (WaitlistQueue) eklendi. Siradaki kisi sayisi: "
                << waitlists[facId].size() << "\n";
            return;
        }

        auto t1 = chrono::high_resolution_clock::now();
        Reservation res(nextReservationId++, userId, facId, startMin, endMin, 1);
        reservationTree.insert(res.reservationId, res);
        auto t2 = chrono::high_resolution_clock::now();

        ghostBuster.watchNewReservation(res, 15);
        undoStack.push(UserAction(ActionType::CREATE_RESERVATION, res.reservationId, facId,
            "Rezervasyon #" + to_string(res.reservationId) + " (" + facId + ")"));

        if (users.count(userId)) users[userId].activeReservationCount++;

        OperationRecord rec;
        rec.operationName = "AVL Rezervasyon Ekle";
        rec.dataStructure = "AVLTree";
        rec.dataSize = reservationTree.size();
        rec.stepCount = reservationTree.getLastOpComparisons();
        rec.elapsedMicros = chrono::duration<double, micro>(t2 - t1).count();
        rec.memoryBytes = reservationTree.getMemoryUsageBytes();
        rec.timeBigO = "O(log N)";
        rec.spaceBigO = "O(N)";
        profiler.addRecord(rec);

        cout << "[BASARILI] Rezervasyon #" << res.reservationId << " olusturuldu! (AVL Yukseklik: "
            << reservationTree.height() << ")\n";
    }

    // HAYALET MASA (SİLGİ BIRAKMA) KALKANI TESTİ
    void CLIMenu::handleGhostBusterDemo() {
        cout << "\n--- HAYALET MASA / SILGI BIRAKMA KALKANI ---\n";
        cout << "Mevcut Rezervasyonlar:\n";
        for (const auto& r : reservationTree.getInOrderList()) {
            cout << "  #" << r.reservationId << " | " << r.facilityId
                << " | Ogrenci: " << r.userId << " | Baslangic: " << r.startTimeMinutes << ". dk\n";
        }
        int resId, currentTime;
        cout << "Ihbar edilecek Rezervasyon ID: "; cin >> resId;
        cout << "Su anki saat (dakika, ornek 610): "; cin >> currentTime;

        if (ghostBuster.reportGhostDesk(resId, currentTime, reservationTree)) {
            cout << "[IHBAR] 10 dakikalik uyari sayaci baslatildi! Simdi zamani +15 dk ileri sariyoruz...\n";
            auto logs = ghostBuster.processExpiredTimers(currentTime + 15, reservationTree, users, waitlists);
            for (const string& msg : logs) {
                cout << " >> " << msg << "\n";
            }
        }
        else {
            cout << "[UYARI] Rezervasyon bulunamadi veya zaten iptal edilmis.\n";
        }
    }

    // KAMPÜS NAVİGASYON VE ÇOK DURAKLI ROTA (DIJKSTRA)
    void CLIMenu::handleCampusNavigation() {
        cout << "\n--- KAMPUS NAVIGASYON (DIJKSTRA) ---\n";
        cout << "Noktalar: ANA-GIRIS, OTOPARK-A, A-BLOK-101, B-BLOK-204, DOLAP-MERKEZ, YEMEKHANE, LIB-D01, SAHA-FUTBOL\n";
        cout << "1. Iki nokta arasi en kisa yol\n";
        cout << "2. Cok durakli gorev rotasi (ANA-GIRIS -> DOLAP-MERKEZ -> YEMEKHANE -> LIB-D01)\n";
        int mode;
        cout << "Secim: "; cin >> mode;

        RouteResult res;
        if (mode == 2) {
            res = campusGraph.findMultiStopRoute({ "ANA-GIRIS", "DOLAP-MERKEZ", "YEMEKHANE", "LIB-D01" }, false);
        }
        else {
            string startId, endId;
            bool accessible;
            cout << "Baslangic ID: "; cin >> startId;
            cout << "Hedef ID: "; cin >> endId;
            cout << "Sadece engelsiz/rampali yollar mi? (1/0): "; cin >> accessible;
            res = campusGraph.findShortestPath(startId, endId, accessible);
        }

        OperationRecord rec;
        rec.operationName = "Dijkstra Rota Bul";
        rec.dataStructure = "CampusGraph";
        rec.dataSize = campusGraph.getNodeCount();
        rec.stepCount = res.visitedNodes;
        rec.elapsedMicros = res.elapsedMicros;
        rec.memoryBytes = sizeof(CampusGraph);
        rec.timeBigO = "O((V+E) log V)";
        rec.spaceBigO = "O(V + E)";
        profiler.addRecord(rec);

        if (res.found) {
            cout << "\n[ROTA BULUNDU] Toplam: " << res.totalDistance << " metre (~" << res.totalSeconds << " sn)\nRota: ";
            for (size_t i = 0; i < res.path.size(); i++) {
                cout << res.path[i] << (i + 1 < res.path.size() ? " -> " : "\n");
            }
        }
        else {
            cout << "[HATA] Rota bulunamadi (ID'leri buyuk harfle dogru yazdiginizdan emin olun).\n";
        }
    }

    // AKILLI DOLAP A -> B -> C -> A DÖNGÜSEL TAKAS TESTİ
    void CLIMenu::handleBarterCycleAndLocker() {
        cout << "\n--- AKILLI DOLAP DONGUSEL TAKAS (A -> B -> C -> A) ---\n";
        cout << "Mevcut Takas Ilanlari:\n";
        for (const auto& item : barterGraph.getAllListings()) {
            cout << "  Ilan #" << item.itemId << " | " << item.ownerName
                << " | Veriyor: [" << item.offeredItem << "] -> Istiyor: [" << item.requestedItem
                << "] | Dolap: " << item.assignedLockerId << "\n";
        }

        auto cycles = barterGraph.detectAllBarterCycles(5);

        OperationRecord rec;
        rec.operationName = "Takas Dongusu Bul";
        rec.dataStructure = "BarterGraph(DFS)";
        rec.dataSize = barterGraph.getListingCount();
        rec.stepCount = barterGraph.getLastOpSteps();
        rec.elapsedMicros = barterGraph.getLastSearchMicroseconds();
        rec.memoryBytes = barterGraph.getMemoryUsageBytes();
        rec.timeBigO = "O(V + E)";
        rec.spaceBigO = "O(V + E)";
        profiler.addRecord(rec);

        if (cycles.empty()) {
            cout << "\nSu an aktif bir takas dongusu bulunamadi.\n";
            return;
        }

        cout << "\n[BULUNAN DONGULER]:\n";
        for (const auto& c : cycles) {
            cout << " Dongu #" << c.cycleId << ": " << c.summaryText << "\n";
        }

        cout << "\nIlk dongu icin Atomik Akilli Dolap Kilidini simule edelim mi? (1: Evet, 0: Hayir): ";
        int sim; cin >> sim;
        if (sim == 1) {
            const auto& firstCycle = cycles[0];
            if (escrowManager.initiateCycleEscrow(firstCycle, barterGraph)) {
                cout << "[ASAMA 1] Dolaplar ve birakma PIN kodlari atandi!\n";
                for (const auto& p : firstCycle.participants) {
                    BarterItem* realItem = barterGraph.getListing(p.itemId);
                    cout << "  -> " << realItem->ownerName << " (" << realItem->offeredItem
                        << ") -> " << realItem->assignedLockerId
                        << " | Birakma PIN: " << realItem->dropOffPin << "\n";
                    cout << "     Sonuc: "
                        << escrowManager.confirmDropOff(firstCycle.cycleId, realItem->itemId, realItem->dropOffPin, barterGraph)
                        << "\n";
                }
                cout << "[ASAMA 2] Herkes biraktigi icin teslim alma PIN'leri acildi! Teslim aliniyor...\n";
                for (const auto& p : firstCycle.participants) {
                    BarterItem* realItem = barterGraph.getListing(p.itemId);
                    cout << "  -> Teslim PIN (" << realItem->pickUpPin << "): "
                        << escrowManager.confirmPickUp(realItem->itemId, realItem->pickUpPin, barterGraph) << "\n";
                }
            }
            else {
                cout << "[UYARI] Bu dongu zaten baslatilmis veya yeterli bos dolap yok.\n";
            }
        }
    }

    // CANLI ALGORİTMA YARIŞI (QUICKSORT vs MERGESORT + BINARY SEARCH)
    void CLIMenu::handleBenchmarkArena() {
        const int N = 5000;
        vector<int> data1(N), data2(N);
        vector<int> data3(N);
        for (int i = 0; i < N; i++) {
            int val = rand() % 50000;
            data1[i] = val;
            data2[i] = val;
            data3[i] = val;
        }

        auto qMetrics = SortSearchEngine::quickSort(data1, [](int a, int b) { return a < b; });
        auto mMetrics = SortSearchEngine::mergeSort(data2, [](int a, int b) { return a < b; });
        auto hMetrics = SortSearchEngine::heapSort(data3, [](int a, int b) { return a < b; });

        AlgorithmMetrics bMetrics;
        int target = data1[N / 2];
        int foundIdx = SortSearchEngine::binarySearch(data1, target, [](int x) { return x; }, bMetrics);

        profiler.recordFromMetrics(qMetrics, "Vector");
        profiler.recordFromMetrics(mMetrics, "Vector");
        profiler.recordFromMetrics(hMetrics, "Vector");
        profiler.recordFromMetrics(bMetrics, "SortedVector");

        cout << "\n--- CANLI BENCHMARK ARENASI (N = " << N << " Rastgele Veri) ---\n";
        cout << "1) QuickSort   : " << qMetrics.elapsedMicroseconds << " us | Karsilastirma: " << qMetrics.comparisons << "\n";
        cout << "2) MergeSort   : " << mMetrics.elapsedMicroseconds << " us | Karsilastirma: " << mMetrics.comparisons << "\n";
        cout << "3) HeapSort    : " << hMetrics.elapsedMicroseconds << " us | Karsilastirma: " << hMetrics.comparisons << "\n";
        cout << "4) BinarySearch: " << bMetrics.elapsedMicroseconds << " us | Adim: " << bMetrics.comparisons
            << " (Bulunan indeks: " << foundIdx << ")\n";
    }

    // ZAMAN / UZAY ANALİZ TABLOSU
    void CLIMenu::handleShowBigOTable() {
        cout << "\n--- CANLI ZAMAN / UZAY (BIG-O) ANALIZ TABLOSU ---\n";
        cout << profiler.formatTableText();
        auto slowest = profiler.getSlowestOperation();
        cout << "--------------------------------------------------------------------------------------------------------\n";
        cout << "Ortalama Islem Suresi: " << fixed << setprecision(2) << profiler.getAverageTimeMicros()
            << " us | En Yavas Islem: " << slowest.operationName << " (" << slowest.elapsedMicros << " us)\n";
    }

    // ActionStack ile Son İşlemi Geri Al (UNDO)
    void CLIMenu::handleUndoLastAction() {
        cout << "\n--- SON ISLEMI GERI AL (UNDO - STACK) ---\n";

        if (undoStack.isEmpty()) {
            cout << "Geri alinacak bir islem bulunamiyor." << endl;
            return;
        }
        UserAction lastAct = undoStack.pop();
        if (lastAct.type == ActionType::CREATE_RESERVATION) {
            reservationTree.remove(lastAct.targetId);
            cout << "[GERI ALINDI] " << lastAct.description << " iptal edildi.\n";
        }
 

    }

    // DIJKSTRA ve A* KARSILASTIRMASI
    void CLIMenu::handleAStarComparison() {
        cout << "\n--- DIJKSTRA ve A* KARSILASTIRMASI ---\n";
        vector<string> ids;
        for (const auto& p : campusGraph.getAllFacilities()) ids.push_back(p.first);
        SortSearchEngine::mergeSort(ids, TextAscending());
        cout << "Noktalar: ";
        for (size_t i = 0; i < ids.size(); i++) cout << ids[i] << (i + 1 < ids.size() ? ", " : "\n");

        string from, to;
        cout << "Baslangic ID (ornek ANA-GIRIS): "; cin >> from;
        cout << "Hedef ID (ornek SAHA-FUTBOL): "; cin >> to;

        RouteResult d = campusGraph.findShortestPath(from, to);
        RouteResult a = campusGraph.findShortestPathAStar(from, to);
        if (!d.found) {
            cout << "[HATA] Rota bulunamadi (ID'leri listedeki gibi yazin).\n";
            return;
        }
        printRouteRun("Dijkstra", d);
        printRouteRun("A*      ", a);
        cout << " Sezgi: kus ucusu mesafe x " << setprecision(2) << campusGraph.getHeuristicScale()
            << " (hicbir zaman gercek yoldan uzun degil, bu yuzden A* da en kisa yolu bulur)\n";

        OperationRecord rec;
        rec.operationName = "A* Rota Bul";
        rec.dataStructure = "CampusGraph";
        rec.dataSize = campusGraph.getNodeCount();
        rec.stepCount = a.visitedNodes;
        rec.elapsedMicros = a.elapsedMicros;
        rec.memoryBytes = sizeof(CampusGraph);
        rec.timeBigO = "O((V+E) log V)";
        rec.spaceBigO = "O(V)";
        profiler.addRecord(rec);
    }

    // SINAV HAFTASI ONCELIKLI BEKLEME LISTESI (MAX-HEAP)
    void CLIMenu::handleExamWeekPriority() {
        cout << "\n--- SINAV HAFTASI ONCELIKLI BEKLEME LISTESI (MAX-HEAP) ---\n";
        cout << "Normal gunlerde bekleme listesi FIFO'dur. Sinav haftasinda sira:\n"
            << "  1) ogrenci > misafir, 2) yuksek guven puani, 3) erken istek.\n\n";

        vector<string> ids;
        for (const auto& p : users) ids.push_back(p.first);
        SortSearchEngine::mergeSort(ids, TextAscending());

        WaitlistQueue<WaitlistEntry> queue;
        int t = 9 * 60;
        queue.enqueue(WaitlistEntry("M-0001", "Misafir Deniz", "LIB-D01", t++, 100, false));
        for (size_t i = 0; i < ids.size(); i++) {
            const User& u = users[ids[i]];
            queue.enqueue(WaitlistEntry(u.userId, u.fullName, "LIB-D01", t++, u.trustScore, true));
        }

        vector<WaitlistEntry> before = queue.toVector();
        cout << "[FIFO SIRA]\n";
        for (size_t i = 0; i < before.size(); i++) {
            cout << "  " << (i + 1) << ". " << setw(16) << left << before[i].userName << right
                << (before[i].isStudent ? " ogrenci" : " misafir") << " | puan " << setw(3) << before[i].userTrustScore
                << " | istek " << clockText(before[i].requestTimeMinutes) << "\n";
        }

        auto t1 = chrono::high_resolution_clock::now();
        PriorityWaitlist::reorder(queue);
        auto t2 = chrono::high_resolution_clock::now();

        vector<WaitlistEntry> after = queue.toVector();
        cout << "\n[SINAV HAFTASI SIRASI]\n";
        for (size_t i = 0; i < after.size(); i++) {
            cout << "  " << (i + 1) << ". " << setw(16) << left << after[i].userName << right
                << (after[i].isStudent ? " ogrenci" : " misafir") << " | puan " << setw(3) << after[i].userTrustScore
                << " | istek " << clockText(after[i].requestTimeMinutes) << "\n";
        }

        OperationRecord rec;
        rec.operationName = "Max-Heap Oncelik Sirala";
        rec.dataStructure = "PriorityWaitlist";
        rec.dataSize = static_cast<int>(after.size());
        rec.stepCount = static_cast<int>(after.size());
        rec.elapsedMicros = chrono::duration<double, micro>(t2 - t1).count();
        rec.memoryBytes = after.size() * sizeof(WaitlistEntry);
        rec.timeBigO = "O(n log n)";
        rec.spaceBigO = "O(n)";
        profiler.addRecord(rec);
    }

    // YOGUN SAAT KURALI
    void CLIMenu::handlePeakRuleCheck() {
        cout << "\n--- YOGUN SAAT KURALI (GUVEN PUANI) ---\n";
        cout << "Hafta ici 12:00-17:00 yogun saattir. Guven puani 40'in altindaki ogrenci\n"
            << "bu saatlere rezervasyon yapamaz. Gelmeme: -" << ghostBuster.getPenaltyPoints()
            << " puan, basarili check-in: +5 puan.\n\n";

        int day = todayWeekday();
        vector<string> ids;
        for (const auto& p : users) ids.push_back(p.first);
        SortSearchEngine::mergeSort(ids, TextAscending());
        for (size_t i = 0; i < ids.size(); i++) {
            const User& u = users[ids[i]];
            cout << "  " << u.userId << " | " << setw(16) << left << u.fullName << right << " | puan " << setw(3) << u.trustScore
                << " | yogun saat: " << (u.canMakePriorityReservation() ? "acik" : "KAPALI") << "\n";
        }

        string id;
        int start, end;
        cout << "\nOgrenci ID: "; cin >> id;
        if (!users.count(id)) { cout << "Bu ID ile ogrenci yok.\n"; return; }
        cout << "Baslangic dakikasi (ornek 13:00 icin 780): "; cin >> start;
        cout << "Bitis dakikasi (ornek 14:00 icin 840): "; cin >> end;

        const User& u = users[id];
        bool peak = User::isPeakTime(start, end, day);
        cout << "\n" << clockText(start) << "-" << clockText(end) << (peak ? " yogun saat." : " yogun saat degil.") << "\n";
        if (u.canBookAt(start, end, day))
            cout << "[UYGUN] " << u.fullName << " bu saate rezervasyon yapabilir.\n";
        else
            cout << "[KAPALI] " << u.fullName << " (puan " << u.trustScore << ") bu saate rezervasyon yapamaz. "
                << "40 puana ulasmak icin " << ((User::PEAK_TRUST_LIMIT - u.trustScore + 4) / 5) << " basarili check-in gerekir.\n";
    }

    // KAPASITEYE GORE YER BUL (MERGESORT + LOWERBOUND)
    void CLIMenu::handleCapacitySearch() {
        cout << "\n--- KAPASITEYE GORE YER BUL (MERGESORT + BINARY SEARCH) ---\n";
        vector<FacilityNode> places;
        for (const auto& p : campusGraph.getAllFacilities()) places.push_back(p.second);

        AlgorithmMetrics sortMetrics = SortSearchEngine::mergeSort(places,
            [](const FacilityNode& a, const FacilityNode& b) { return a.capacity < b.capacity; });
        cout << "Kapasiteye gore sirali (" << sortMetrics.comparisons << " karsilastirma):\n";
        for (size_t i = 0; i < places.size(); i++)
            cout << "  [" << i << "] " << setw(4) << places[i].capacity << " kisi | " << places[i].facilityId << "\n";

        int need;
        cout << "Kac kisilik yer lazim? "; cin >> need;
        AlgorithmMetrics m;
        int idx = SortSearchEngine::lowerBound(places, need, [](const FacilityNode& f) { return f.capacity; }, m);
        if (idx < 0) {
            cout << "[YOK] " << need << " kisiyi alabilecek yer bulunamadi.\n";
            return;
        }
        cout << "[BULUNDU] En kucuk uygun yer: " << places[idx].facilityId << " (" << places[idx].capacity
            << " kisi). Binary Search " << m.comparisons << " adimda buldu.\n";
        cout << "  Diger uygun yerler: ";
        for (size_t i = static_cast<size_t>(idx) + 1; i < places.size(); i++)
            cout << places[i].facilityId << (i + 1 < places.size() ? ", " : "");
        cout << "\n";
        profiler.recordFromMetrics(m, "SortedVector");
    }

    void CLIMenu::handleUnitTests() {
        cout << "\n";
        int failed = runAllTests(cout);
        if (failed == 0) cout << "Tum testler gecti.\n";
        else cout << failed << " test basarisiz!\n";
    }

    // Trie ile Otomatik Tamamlama (Autocomplete)

    void CLIMenu::handleAutocompleteSearch() {
        cout << "\n--- HIZLI ARAMA / OTOMATIK TAMAMLAMA (TRIE) ---\n";
        string prefix;
        cout << "Aramak istediginiz on ek (Ornek: LIB, B-BL, #Veri, Kul): ";
        cin >> prefix;

        vector<string> suggestions = searchTrie.getAutocompleteSuggestions(prefix, 10);
        if (suggestions.empty()) {
            cout << "Eslesen sonuc bulunamadi.\n"; return;
        } for (const string& word : suggestions) {
            vector<string> ids = searchTrie.getLinkedIds(word);
            cout << word << " (Bagli Kayit Sayisi : " << ids.size() << ")\n";
        }
    }

}