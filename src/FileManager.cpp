#include "FileManager.h"
#include <fstream>
#include <sstream>
#include <direct.h> // Windows'ta klasör oluşturmak için (_mkdir)

namespace SmartCampus {

    // =========================================================================
    // YARDIMCI METİN PARÇALAYICILAR (Harici JSON kütüphanesine gerek kalmaz)
    // =========================================================================
    // Dosya var VE bos degilse true. (0 baytlik dosyalar "yok" sayilir, ornek veri yeniden uretilir)
    static bool fileExists(const string& path) {
        ifstream f(path, ios::binary | ios::ate);
        return f.good() && f.tellg() > 0;
    }

    static vector<string> splitCSVLine(const string& line) {
        vector<string> parts;
        stringstream ss(line);
        string token;
        while (getline(ss, token, ',')) {
            parts.push_back(token);
        }
        return parts;
    }

    // Bir JSON objesi içinden "key": "deger" şeklinde metin çeker
    static string extractJsonString(const string& obj, const string& key) {
        string pattern = "\"" + key + "\"";
        size_t pos = obj.find(pattern);
        if (pos == string::npos) return "";
        pos = obj.find(':', pos + pattern.size());
        if (pos == string::npos) return "";
        size_t firstQuote = obj.find('"', pos + 1);
        if (firstQuote == string::npos) return "";
        size_t secondQuote = obj.find('"', firstQuote + 1);
        if (secondQuote == string::npos) return "";
        return obj.substr(firstQuote + 1, secondQuote - firstQuote - 1);
    }

    // Bir JSON objesi içinden sayısal veya bool değerin ham metnini çeker
    static string extractJsonRaw(const string& obj, const string& key) {
        string pattern = "\"" + key + "\"";
        size_t pos = obj.find(pattern);
        if (pos == string::npos) return "";
        pos = obj.find(':', pos + pattern.size());
        if (pos == string::npos) return "";
        size_t start = obj.find_first_not_of(" \t\r\n", pos + 1);
        if (start == string::npos) return "";
        size_t end = obj.find_first_of(",}\r\n", start);
        return obj.substr(start, end - start);
    }

    static int extractJsonInt(const string& obj, const string& key, int defVal = 0) {
        string raw = extractJsonRaw(obj, key);
        if (raw.empty()) return defVal;
        try { return stoi(raw); }
        catch (...) { return defVal; }
    }

    static double extractJsonDouble(const string& obj, const string& key, double defVal = 0.0) {
        string raw = extractJsonRaw(obj, key);
        if (raw.empty()) return defVal;
        try { return stod(raw); }
        catch (...) { return defVal; }
    }

    static bool extractJsonBool(const string& obj, const string& key, bool defVal = false) {
        string raw = extractJsonRaw(obj, key);
        if (raw.empty()) return defVal;   // alan yoksa varsayilan deger
        return (raw == "true" || raw == "1");
    }

    // JSON dosyasındaki tüm { ... } bloklarını parça parça okur
    static vector<string> readJsonObjects(const string& filePath) {
        vector<string> objects;
        ifstream file(filePath);
        if (!file.is_open()) return objects;

        string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
        size_t pos = 0;
        while (true) {
            size_t openBrace = content.find('{', pos);
            if (openBrace == string::npos) break;
            size_t closeBrace = content.find('}', openBrace);
            if (closeBrace == string::npos) break;
            objects.push_back(content.substr(openBrace, closeBrace - openBrace + 1));
            pos = closeBrace + 1;
        }
        return objects;
    }

    // =========================================================================
    // 1. ÖRNEK KAMPÜS VERİLERİNİ OTOMATİK OLUŞTURMA
    // =========================================================================
    void FileManager::ensureSampleDataExists(const string& dataDir) {
        _mkdir(dataDir.c_str());

        // 1) users_trust_score.csv
        string usersPath = dataDir + "/users_trust_score.csv";
        if (!fileExists(usersPath)) {
            ofstream f(usersPath);
            f << "userId,fullName,department,trustScore,activeReservationCount,noShowCount\n";
            f << "2026001,Eylul Ucar,Bilgisayar Muhendisligi,100,0,0\n";
            f << "2026002,Ahmet Yilmaz,Elektrik Elektronik,95,0,0\n";
            f << "2026003,Zeynep Kaya,Endustri Muhendisligi,90,0,1\n";
            f << "2026004,Mert Demir,Mimarlik,85,0,1\n";
            f << "2026005,Selin Aydin,Bilgisayar Muhendisligi,100,0,0\n";
        }

        // 2) campus_locations.json
        string locPath = dataDir + "/campus_locations.json";
        if (!fileExists(locPath)) {
            ofstream f(locPath);
            f << "[\n";
            f << "  { \"facilityId\": \"ANA-GIRIS\", \"name\": \"Kampus Ana Giris\", \"blockName\": \"Giris\", \"type\": 0, \"capacity\": 100, \"currentOccupancy\": 10, \"isAvailable\": true, \"noiseLevelDb\": 60, \"hasPowerOutlet\": false, \"hasTypeCPort\": false, \"isWindowSide\": false, \"studyTag\": \"\", \"coordX\": 0, \"coordY\": 0 },\n";
            f << "  { \"facilityId\": \"A-BLOK-101\", \"name\": \"A Blok Derslik 101\", \"blockName\": \"A Blok\", \"type\": 0, \"capacity\": 40, \"currentOccupancy\": 5, \"isAvailable\": true, \"noiseLevelDb\": 35, \"hasPowerOutlet\": true, \"hasTypeCPort\": false, \"isWindowSide\": true, \"studyTag\": \"#MAT105\", \"coordX\": 60, \"coordY\": 20 },\n";
            f << "  { \"facilityId\": \"B-BLOK-204\", \"name\": \"B Blok Bilgisayar Lab\", \"blockName\": \"B Blok\", \"type\": 0, \"capacity\": 30, \"currentOccupancy\": 12, \"isAvailable\": true, \"noiseLevelDb\": 40, \"hasPowerOutlet\": true, \"hasTypeCPort\": true, \"isWindowSide\": false, \"studyTag\": \"#VeriYapilari\", \"coordX\": 120, \"coordY\": 40 },\n";
            f << "  { \"facilityId\": \"LIB-D01\", \"name\": \"Kutuphane Sessiz Masa 1\", \"blockName\": \"Kutuphane\", \"type\": 1, \"capacity\": 1, \"currentOccupancy\": 0, \"isAvailable\": true, \"noiseLevelDb\": 22, \"hasPowerOutlet\": true, \"hasTypeCPort\": true, \"isWindowSide\": true, \"studyTag\": \"#VeriYapilari\", \"coordX\": 150, \"coordY\": 100 },\n";
            f << "  { \"facilityId\": \"LIB-G03\", \"name\": \"Kutuphane Grup Odasi 3\", \"blockName\": \"Kutuphane\", \"type\": 1, \"capacity\": 6, \"currentOccupancy\": 2, \"isAvailable\": true, \"noiseLevelDb\": 48, \"hasPowerOutlet\": true, \"hasTypeCPort\": true, \"isWindowSide\": true, \"studyTag\": \"#Proje\", \"coordX\": 160, \"coordY\": 105 },\n";
            f << "  { \"facilityId\": \"YEMEKHANE\", \"name\": \"Merkez Yemekhane\", \"blockName\": \"Sosyal Tesis\", \"type\": 2, \"capacity\": 200, \"currentOccupancy\": 130, \"isAvailable\": true, \"noiseLevelDb\": 70, \"hasPowerOutlet\": false, \"hasTypeCPort\": false, \"isWindowSide\": true, \"studyTag\": \"\", \"coordX\": 90, \"coordY\": 120 },\n";
            f << "  { \"facilityId\": \"SAHA-FUTBOL\", \"name\": \"Acik Hali Saha\", \"blockName\": \"Spor Kompleksi\", \"type\": 3, \"capacity\": 14, \"currentOccupancy\": 0, \"isAvailable\": true, \"noiseLevelDb\": 75, \"hasPowerOutlet\": false, \"hasTypeCPort\": false, \"isWindowSide\": false, \"studyTag\": \"\", \"coordX\": 220, \"coordY\": 160 },\n";
            f << "  { \"facilityId\": \"SAHA-BASKET\", \"name\": \"Kapali Basketbol & Voleybol\", \"blockName\": \"Spor Kompleksi\", \"type\": 3, \"capacity\": 12, \"currentOccupancy\": 0, \"isAvailable\": true, \"noiseLevelDb\": 70, \"hasPowerOutlet\": false, \"hasTypeCPort\": false, \"isWindowSide\": false, \"studyTag\": \"\", \"coordX\": 230, \"coordY\": 140 },\n";
            f << "  { \"facilityId\": \"OTOPARK-A\", \"name\": \"Ogrenci Otoparki A Alani\", \"blockName\": \"Otopark\", \"type\": 4, \"capacity\": 50, \"currentOccupancy\": 38, \"isAvailable\": true, \"noiseLevelDb\": 65, \"hasPowerOutlet\": false, \"hasTypeCPort\": false, \"isWindowSide\": false, \"studyTag\": \"\", \"coordX\": 30, \"coordY\": -40 },\n";
            f << "  { \"facilityId\": \"DOLAP-MERKEZ\", \"name\": \"B Blok Akilli Takas Dolaplari\", \"blockName\": \"B Blok\", \"type\": 5, \"capacity\": 10, \"currentOccupancy\": 3, \"isAvailable\": true, \"noiseLevelDb\": 45, \"hasPowerOutlet\": true, \"hasTypeCPort\": false, \"isWindowSide\": false, \"studyTag\": \"\", \"coordX\": 115, \"coordY\": 45 }\n";
            f << "]\n";
        }

        // 3) campus_edges.csv (fromId,toId,distanceMeters,walkingSeconds,isAccessible)
        string edgesPath = dataDir + "/campus_edges.csv";
        if (!fileExists(edgesPath)) {
            ofstream f(edgesPath);
            f << "fromId,toId,distance,walkSeconds,isAccessible\n";
            f << "ANA-GIRIS,OTOPARK-A,60,45,1\n";
            f << "ANA-GIRIS,A-BLOK-101,85,65,1\n";
            f << "A-BLOK-101,B-BLOK-204,70,55,1\n";
            f << "A-BLOK-101,YEMEKHANE,110,90,0\n";
            f << "B-BLOK-204,DOLAP-MERKEZ,15,15,1\n";
            f << "DOLAP-MERKEZ,YEMEKHANE,95,75,1\n";
            f << "DOLAP-MERKEZ,LIB-D01,80,60,1\n";
            f << "YEMEKHANE,LIB-D01,65,50,1\n";
            f << "LIB-D01,LIB-G03,20,20,1\n";
            f << "LIB-G03,SAHA-BASKET,120,95,1\n";
            f << "SAHA-BASKET,SAHA-FUTBOL,40,30,1\n";
        }

        // 4) active_reservations.json
        string resPath = dataDir + "/active_reservations.json";
        if (!fileExists(resPath)) {
            ofstream f(resPath);
            f << "[\n";
            f << "  { \"reservationId\": 1001, \"userId\": \"2026001\", \"facilityId\": \"LIB-D01\", \"startTimeMinutes\": 540, \"endTimeMinutes\": 660, \"status\": 1, \"requiredQuorumCount\": 1 },\n";
            f << "  { \"reservationId\": 1002, \"userId\": \"2026002\", \"facilityId\": \"B-BLOK-204\", \"startTimeMinutes\": 600, \"endTimeMinutes\": 720, \"status\": 0, \"requiredQuorumCount\": 1 },\n";
            f << "  { \"reservationId\": 1003, \"userId\": \"2026003\", \"facilityId\": \"SAHA-FUTBOL\", \"startTimeMinutes\": 960, \"endTimeMinutes\": 1020, \"status\": 0, \"requiredQuorumCount\": 6 }\n";
            f << "]\n";
        }

        // 5) barter_items.json (Hazır 3 kişilik A -> B -> C -> A Takas Döngüsü!)
        string barterPath = dataDir + "/barter_items.json";
        if (!fileExists(barterPath)) {
            ofstream f(barterPath);
            f << "[\n";
            f << "  { \"itemId\": 1, \"ownerUserId\": \"2026001\", \"ownerName\": \"Eylul (A)\", \"offeredItem\": \"Suluk\", \"requestedItem\": \"Kulaklik\", \"assignedLockerId\": \"ATANMADI\", \"state\": 0 },\n";
            f << "  { \"itemId\": 2, \"ownerUserId\": \"2026002\", \"ownerName\": \"Ahmet (B)\", \"offeredItem\": \"Kulaklik\", \"requestedItem\": \"Kitap\", \"assignedLockerId\": \"ATANMADI\", \"state\": 0 },\n";
            f << "  { \"itemId\": 3, \"ownerUserId\": \"2026003\", \"ownerName\": \"Zeynep (C)\", \"offeredItem\": \"Kitap\", \"requestedItem\": \"Suluk\", \"assignedLockerId\": \"ATANMADI\", \"state\": 0 },\n";
            f << "  { \"itemId\": 4, \"ownerUserId\": \"2026004\", \"ownerName\": \"Mert (D)\", \"offeredItem\": \"HesapMakinesi\", \"requestedItem\": \"Powerbank\", \"assignedLockerId\": \"ATANMADI\", \"state\": 0 }\n";
            f << "]\n";
        }
    }

    // =========================================================================
    // 2. KULLANICILARI OKU / KAYDET (CSV)
    // =========================================================================
    bool FileManager::loadUsersCSV(const string& filePath, HashTable<string, User>& users) {
        ifstream file(filePath);
        if (!file.is_open()) return false;

        string line;
        getline(file, line); // Başlık satırını atla
        while (getline(file, line)) {
            if (line.empty()) continue;
            auto cols = splitCSVLine(line);
            if (cols.size() >= 6) {
                try {
                    User u(cols[0], cols[1], cols[2], stoi(cols[3]));
                    u.activeReservationCount = stoi(cols[4]);
                    u.noShowCount = stoi(cols[5]);
                    users[u.userId] = u;
                }
                catch (...) {
                    // Bozuk satir atlanir, dosyanin geri kalani okunur
                }
            }
        }
        return true;
    }

    bool FileManager::saveUsersCSV(const string& filePath, const HashTable<string, User>& users) {
        ofstream file(filePath);
        if (!file.is_open()) return false;

        file << "userId,fullName,department,trustScore,activeReservationCount,noShowCount\n";
        for (const auto& pair : users) {
            const User& u = pair.second;
            file << u.userId << "," << u.fullName << "," << u.department << ","
                << u.trustScore << "," << u.activeReservationCount << "," << u.noShowCount << "\n";
        }
        return true;
    }

    // =========================================================================
    // 3. KAMPÜS ALANLARI (JSON) VE YOLLARI (CSV) OKU
    // =========================================================================
    bool FileManager::loadFacilitiesJSON(const string& filePath, CampusGraph& graph) {
        auto objects = readJsonObjects(filePath);
        if (objects.empty()) return false;

        for (const string& obj : objects) {
            FacilityNode node;
            node.facilityId = extractJsonString(obj, "facilityId");
            node.name = extractJsonString(obj, "name");
            node.blockName = extractJsonString(obj, "blockName");
            node.type = static_cast<FacilityType>(extractJsonInt(obj, "type", 0));
            node.capacity = extractJsonInt(obj, "capacity", 1);
            node.currentOccupancy = extractJsonInt(obj, "currentOccupancy", 0);
            node.isAvailable = extractJsonBool(obj, "isAvailable", true);
            node.noiseLevelDb = extractJsonInt(obj, "noiseLevelDb", 35);
            node.hasPowerOutlet = extractJsonBool(obj, "hasPowerOutlet", false);
            node.hasTypeCPort = extractJsonBool(obj, "hasTypeCPort", false);
            node.isWindowSide = extractJsonBool(obj, "isWindowSide", false);
            node.studyTag = extractJsonString(obj, "studyTag");
            node.coordX = extractJsonDouble(obj, "coordX", 0.0);
            node.coordY = extractJsonDouble(obj, "coordY", 0.0);

            if (!node.facilityId.empty()) {
                graph.addFacility(node);
            }
        }
        return true;
    }

    bool FileManager::loadEdgesCSV(const string& filePath, CampusGraph& graph) {
        ifstream file(filePath);
        if (!file.is_open()) return false;

        string line;
        getline(file, line); // Başlık satırını atla
        while (getline(file, line)) {
            if (line.empty()) continue;
            auto cols = splitCSVLine(line);
            if (cols.size() >= 5) {
                graph.addPath(cols[0], cols[1], stod(cols[2]), stoi(cols[3]), (cols[4] == "1"));
            }
        }
        return true;
    }

    // =========================================================================
    // 4. REZERVASYONLARI OKU / KAYDET (JSON)
    // =========================================================================
    bool FileManager::loadReservationsJSON(const string& filePath, AVLTree<int, Reservation>& resTree) {
        auto objects = readJsonObjects(filePath);
        if (objects.empty()) return false;

        for (const string& obj : objects) {
            int id = extractJsonInt(obj, "reservationId", 0);
            if (id == 0) continue;

            Reservation res(
                id,
                extractJsonString(obj, "userId"),
                extractJsonString(obj, "facilityId"),
                extractJsonInt(obj, "startTimeMinutes", 540),
                extractJsonInt(obj, "endTimeMinutes", 600),
                extractJsonInt(obj, "requiredQuorumCount", 1)
            );
            res.status = static_cast<ReservationStatus>(extractJsonInt(obj, "status", 0));
            res.date = extractJsonString(obj, "date");
            res.purpose = extractJsonString(obj, "purpose");
            resTree.insert(res.reservationId, res);
        }
        return true;
    }

    bool FileManager::saveReservationsJSON(const string& filePath, const AVLTree<int, Reservation>& resTree) {
        ofstream file(filePath);
        if (!file.is_open()) return false;

        auto list = resTree.getInOrderList();
        file << "[\n";
        for (size_t i = 0; i < list.size(); i++) {
            const auto& r = list[i];
            file << "  { \"reservationId\": " << r.reservationId
                << ", \"userId\": \"" << r.userId
                << "\", \"facilityId\": \"" << r.facilityId
                << "\", \"startTimeMinutes\": " << r.startTimeMinutes
                << ", \"endTimeMinutes\": " << r.endTimeMinutes
                << ", \"status\": " << static_cast<int>(r.status)
                << ", \"requiredQuorumCount\": " << r.requiredQuorumCount
                << ", \"date\": \"" << r.date
                << "\", \"purpose\": \"" << r.purpose << "\" }";
            if (i + 1 < list.size()) file << ",";
            file << "\n";
        }
        file << "]\n";
        return true;
    }

    // =========================================================================
    // 5. TAKAS İLANLARINI OKU / KAYDET (JSON)
    // =========================================================================
    bool FileManager::loadBarterItemsJSON(const string& filePath, BarterGraph& barterGraph) {
        auto objects = readJsonObjects(filePath);
        if (objects.empty()) return false;

        for (const string& obj : objects) {
            int id = extractJsonInt(obj, "itemId", 0);
            if (id == 0) continue;

            BarterItem item(
                id,
                extractJsonString(obj, "ownerUserId"),
                extractJsonString(obj, "ownerName"),
                extractJsonString(obj, "offeredItem"),
                extractJsonString(obj, "requestedItem")
            );
            item.assignedLockerId = extractJsonString(obj, "assignedLockerId");
            if (item.assignedLockerId.empty()) item.assignedLockerId = "ATANMADI";
            item.state = static_cast<EscrowState>(extractJsonInt(obj, "state", 0));

            barterGraph.addOrUpdateListing(item);
        }
        return true;
    }

    bool FileManager::saveBarterItemsJSON(const string& filePath, const BarterGraph& barterGraph) {
        ofstream file(filePath);
        if (!file.is_open()) return false;

        auto list = barterGraph.getAllListings();
        file << "[\n";
        for (size_t i = 0; i < list.size(); i++) {
            const auto& item = list[i];
            file << "  { \"itemId\": " << item.itemId
                << ", \"ownerUserId\": \"" << item.ownerUserId
                << "\", \"ownerName\": \"" << item.ownerName
                << "\", \"offeredItem\": \"" << item.offeredItem
                << "\", \"requestedItem\": \"" << item.requestedItem
                << "\", \"assignedLockerId\": \"" << item.assignedLockerId
                << "\", \"state\": " << static_cast<int>(item.state) << " }";
            if (i + 1 < list.size()) file << ",";
            file << "\n";
        }
        file << "]\n";
        return true;
    }

}