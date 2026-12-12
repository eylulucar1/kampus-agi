#include "LockerEscrowManager.h"

using namespace std;

namespace SmartCampus {

    // dongudeki tum ilanlar istenen durumda mi?
    static bool allItemsInState(const vector<int>& ids, BarterGraph& graph, EscrowState wanted) {
        for (int id : ids) {
            BarterItem* item = graph.getListing(id);
            if (item == nullptr || item->state != wanted) return false;
        }
        return true;
    }

    // Donguye dolap + birakma PIN'i ata
    bool LockerEscrowManager::initiateCycleEscrow(const BarterCycle& cycle, BarterGraph& graph) {
        size_t n = cycle.participants.size();

        // Gecersiz dongu / ayni dongu zaten var / yeterli bos dolap yok
        if (n < 2) return false;
        if (activeCycles.count(cycle.cycleId)) return false;
        if (availableLockers.size() < n) return false;

        // Once hepsini dogrula, sonra degistir (yarim kalan islem birakma)
        vector<BarterItem*> items;
        for (const BarterItem& p : cycle.participants) {
            BarterItem* item = graph.getListing(p.itemId);
            if (item == nullptr || item->state != EscrowState::WAITING_FOR_CYCLE) return false;
            items.push_back(item);
        }

        vector<int> ids;
        for (BarterItem* item : items) {
            item->assignedLockerId = availableLockers.back();
            availableLockers.pop_back();
            item->dropOffPin = generatePin();
            item->pickUpPin = "";
            item->state = EscrowState::CYCLE_FOUND_PENDING;
            ids.push_back(item->itemId);
        }

        activeCycles[cycle.cycleId] = ids;
        return true;
    }

    // Esyayi dolaba birakma onayi
    string LockerEscrowManager::confirmDropOff(int cycleId, int itemId, const string& enteredPin, BarterGraph& graph) {
        auto cycleIt = activeCycles.find(cycleId);
        if (cycleIt == activeCycles.end()) return "HATA: Boyle bir takas dongusu yok.";

        BarterItem* item = graph.getListing(itemId);
        if (item == nullptr) return "HATA: Ilan bulunamadi.";

        const vector<int>& ids = cycleIt->second;
        bool inCycle = false;
        for (int id : ids) if (id == itemId) { inCycle = true; break; }
        if (!inCycle) return "HATA: Bu ilan bu donguye ait degil.";

        if (item->state != EscrowState::CYCLE_FOUND_PENDING)
            return "HATA: Bu esya icin birakma islemi beklenmiyor.";
        if (item->dropOffPin != enteredPin)
            return "HATA: PIN yanlis.";

        // Dolap kapagi kilitlendi, tek kullanimlik PIN yakildi
        item->state = EscrowState::LOCKED_IN_LOCKER;
        item->dropOffPin = "";

        // Herkes biraktiysa teslim alma PIN'lerini uret
        if (allItemsInState(ids, graph, EscrowState::LOCKED_IN_LOCKER)) {
            for (int id : ids) {
                BarterItem* it = graph.getListing(id);
                it->pickUpPin = generatePin();
                it->state = EscrowState::READY_FOR_PICKUP;
            }
            return "TAMAM: Herkes esyasini birakti! Teslim alma PIN'leri uretildi.";
        }

        return "TAMAM: Esya " + item->assignedLockerId + " dolabina kilitlendi. Diger katilimcilar bekleniyor.";
    }

    // Yeni sahibinin esyayi teslim almasi
    string LockerEscrowManager::confirmPickUp(int itemId, const string& enteredPin, BarterGraph& graph) {
        BarterItem* item = graph.getListing(itemId);
        if (item == nullptr) return "HATA: Ilan bulunamadi.";

        if (item->state != EscrowState::READY_FOR_PICKUP)
            return "HATA: Esya henuz teslime hazir degil (donguden herkes birakmadi).";
        if (item->pickUpPin != enteredPin)
            return "HATA: PIN yanlis.";

        // Dolabi bosalt ve havuza geri ver
        string lockerId = item->assignedLockerId;
        availableLockers.push_back(lockerId);

        item->state = EscrowState::SWAP_COMPLETED;
        item->pickUpPin = "";
        item->assignedLockerId = "ATANMADI";

        // Dongudeki herkes teslim aldiysa donguyu kapat
        for (auto it = activeCycles.begin(); it != activeCycles.end(); ++it) {
            const vector<int>& ids = it->second;
            bool belongs = false;
            for (int id : ids) if (id == itemId) { belongs = true; break; }
            if (!belongs) continue;

            if (allItemsInState(ids, graph, EscrowState::SWAP_COMPLETED)) {
                int finishedCycleId = it->first;
                activeCycles.erase(finishedCycleId);
                return "TAMAM: " + lockerId + " bosaldi. Takas dongusu tamamlandi!";
            }
            break;
        }

        return "TAMAM: " + lockerId + " bosaldi. Esya teslim alindi.";
    }

}