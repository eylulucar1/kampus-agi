#pragma once
#include <string>
using namespace std;
namespace SmartCampus {

    // Takas Kilidi durumları
    enum class EscrowState {
        WAITING_FOR_CYCLE,     // Henüz takas döngüsü (A->B->C->A) bulunmadı
        CYCLE_FOUND_PENDING,   // Döngü bulundu, katılımcıların eşyayı dolaba bırakması bekleniyor
        LOCKED_IN_LOCKER,      // Öğrenci eşyayı dolaba koydu ve kapak kilitlendi
        READY_FOR_PICKUP,      // Döngüdeki HERKES eşyasını koydu, yeni alıcılara PIN üretildi
        SWAP_COMPLETED         // Eşya yeni sahibi tarafından teslim alındı
    };

    struct BarterItem {
        int itemId;                  // Benzersiz takas ilan numarası
        string ownerUserId;          // Eşyayı veren öğrenci (Örn: A Kişisi)
        string ownerName;            // Görsel ekranda göstermek için isim

        string offeredItem;          // Elindeki eşya (Örn: "Suluk")
        string requestedItem;        // İstediği eşya (Örn: "Kulaklik")

        string assignedLockerId;     // Örn: "DOLAP-B04"
        string dropOffPin;           // Eşyayı bırakırken kullanacağı PIN
        string pickUpPin;            // Döngü tamamlanınca alıcıya verilen PIN
        EscrowState state;

        BarterItem()
            : itemId(0), ownerUserId(""), ownerName(""),
            offeredItem(""), requestedItem(""),
            assignedLockerId("ATANMADI"), dropOffPin(""), pickUpPin(""),
            state(EscrowState::WAITING_FOR_CYCLE) {
        }

        BarterItem(int id, const string& uId, const string& uName,
            const string& offered, const string& requested)
            : itemId(id), ownerUserId(uId), ownerName(uName),
            offeredItem(offered), requestedItem(requested),
            assignedLockerId("ATANMADI"), dropOffPin(""), pickUpPin(""),
            state(EscrowState::WAITING_FOR_CYCLE) {
        }
    };

}