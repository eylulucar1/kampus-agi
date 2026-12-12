#pragma once
#include <string>
#include <vector>
#include "HashTable.h"   // kendi hash tablomuz (unordered_map yerine)
#include <cstdlib>
#include <ctime>
#include "BarterGraph.h"

using namespace std;

namespace SmartCampus {

    class LockerEscrowManager {
    private:
        vector<string> availableLockers;                // Boş akıllı dolaplar
        HashTable<int, vector<int>> activeCycles;   // cycleId -> bu döngüdeki itemId'ler

        // 100000 ile 999999 arasinda 6 haneli tek kullanimlik PIN
        // (Windows'ta RAND_MAX = 32767 oldugu icin iki rand() birlestirilir)
        string generatePin() {
            int pin = 100000 + (rand() % 900) * 1000 + (rand() % 1000);
            return to_string(pin);
        }

    public:
        // Kurucu fonksiyon: Başlangıçta 10 tane boş akıllı dolap oluşturur
        LockerEscrowManager() {
            srand((unsigned int)time(nullptr));
            for (int i = 10; i >= 1; i--) {
                availableLockers.push_back("DOLAP-B" + to_string(i));
            }
        }

        // Bulunan döngüdeki herkese dolap ve bırakma PIN'i ata
        bool initiateCycleEscrow(const BarterCycle& cycle, BarterGraph& graph);

        // Eşyayı dolaba bırakma onayı (Herkes bırakırsa teslim alma PIN'lerini açar!)
        string confirmDropOff(int cycleId, int itemId, const string& enteredPin, BarterGraph& graph);

        // Yeni sahibinin eşyayı teslim alması ve dolabın boşa çıkması
        string confirmPickUp(int itemId, const string& enteredPin, BarterGraph& graph);

        int getAvailableLockerCount() const {
            return (int)availableLockers.size();
        }
    };

}