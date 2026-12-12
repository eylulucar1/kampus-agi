#pragma once
#include <string>
#include <vector>
#include "HashTable.h"   // kendi hash tablomuz (unordered_map yerine)
#include "User.h"
#include "FacilityNode.h"
#include "Reservation.h"
#include "BarterItem.h"
#include "AVLTree.h"
#include "CampusGraph.h"
#include "BarterGraph.h"

using namespace std;

namespace SmartCampus {

    class FileManager {
    public:
        // data/ klasörü veya dosyalar yoksa örnek kampüs verilerini otomatik oluşturur
        static void ensureSampleDataExists(const string& dataDir = "data");

        // Kullanıcılar (CSV)
        static bool loadUsersCSV(const string& filePath, HashTable<string, User>& users);
        static bool saveUsersCSV(const string& filePath, const HashTable<string, User>& users);

        // Kampüs Noktaları (JSON) ve Yollar (CSV)
        static bool loadFacilitiesJSON(const string& filePath, CampusGraph& graph);
        static bool loadEdgesCSV(const string& filePath, CampusGraph& graph);

        // Rezervasyonlar (JSON)
        static bool loadReservationsJSON(const string& filePath, AVLTree<int, Reservation>& resTree);
        static bool saveReservationsJSON(const string& filePath, const AVLTree<int, Reservation>& resTree);

        // Akıllı Dolap Takas İlanları (JSON)
        static bool loadBarterItemsJSON(const string& filePath, BarterGraph& barterGraph);
        static bool saveBarterItemsJSON(const string& filePath, const BarterGraph& barterGraph);
    };

}