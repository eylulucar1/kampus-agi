#include "GhostBusterEngine.h"

namespace SmartCampus {

    //Yeni rezervasyonu takip listesine (watchHeap) ekle

    void GhostBusterEngine::watchNewReservation(const Reservation& res, int checkInLimitMinutes) {

        int deadline = res.startTimeMinutes + checkInLimitMinutes;
        GhostWatchItem item(res.reservationId, res.facilityId, res.userId, deadline, false);
        watchHeap.push(item);

    }

    // "Silgi Bırakma" ihbarını işle (10 dakika uyarı süresi)

    bool GhostBusterEngine::reportGhostDesk(int reservationId, int currentTimeMinutes, AVLTree<int, Reservation>& resTree) {
        Reservation* res = resTree.search(reservationId);
        if (res == nullptr) return false;
        if (res->status == ReservationStatus::ACTIVE || res->status == ReservationStatus::PENDING_CHECKIN) {
            res->status = ReservationStatus::GHOST_REPORTED;
            int warningDeadline = currentTimeMinutes + 10;
            GhostWatchItem item(res->reservationId, res->facilityId, res->userId, warningDeadline, true);
            watchHeap.push(item);
            return true;
        }
        return false;
    }

    // Süresi dolan masaları iptal et ve sıradakine devret
    vector<string> GhostBusterEngine::processExpiredTimers(
        int currentTimeMinutes,
        AVLTree<int, Reservation>& resTree,
        HashTable<string, User>& users,
        HashTable<string, WaitlistQueue<WaitlistEntry>>& waitlists
    ) {
        vector<string> eventsLog;

        while ((!watchHeap.isEmpty()) && (watchHeap.peekMin().deadlineMinutes <= currentTimeMinutes)) {
            GhostWatchItem item = watchHeap.popMin();
            Reservation* res = resTree.search(item.reservationId);
            if (res == nullptr) continue;
            if ((res->status == ReservationStatus::PENDING_CHECKIN) || (res->status == ReservationStatus::GHOST_REPORTED)) {
                res->status = ReservationStatus::CANCELLED_NOSHOW;

                // Kullanıcı kayıtlıysa cezasını kes ve bu bloğu HEMEN kapat
                if (users.count(res->userId)) {
                    users[res->userId].applyNoShowPenalty(penaltyPoints);
                    if (users[res->userId].activeReservationCount > 0) {
                        users[res->userId].activeReservationCount--;
                    }
                }

                // Yer bekleme kuyrugundaki ilk UYGUN kisiye devredilir: yeni rezervasyon acilir
                int newStart = res->startTimeMinutes > currentTimeMinutes ? res->startTimeMinutes : currentTimeMinutes;
                int newEnd = res->endTimeMinutes;
                // AVL'ye ekleme yapilacagi icin gerekli alanlar once kopyalanir (isaretci gecersizlesebilir)
                const string facId = res->facilityId;
                const string resDate = res->date;
                const int quorum = res->requiredQuorumCount;
                WaitlistQueue<WaitlistEntry>& queue = waitlists[facId];
                bool handedOver = false;
                while (!queue.isEmpty() && newEnd - newStart >= 15) {
                    WaitlistEntry next = queue.dequeue();
                    // Yogun saat kurali: guven puani dusuk kisi atlanir, siradaki denenir
                    if (users.count(next.userId) && !users[next.userId].canBookAt(newStart, newEnd, currentDay)) {
                        eventsLog.push_back("ATLANDI: " + next.userName + " (guven puani 40'in altinda, yogun saat)");
                        continue;
                    }
                    Reservation handoff(nextHandoffId++, next.userId, facId, newStart, newEnd, quorum);
                    handoff.date = resDate;
                    resTree.insert(handoff.reservationId, handoff);
                    // Check-in suresi devir anindan itibaren baslar (Min-Heap'e eklenir)
                    GhostWatchItem fresh(handoff.reservationId, handoff.facilityId, handoff.userId,
                        currentTimeMinutes + checkInLimit, false);
                    watchHeap.push(fresh);
                    if (users.count(next.userId)) users[next.userId].activeReservationCount++;
                    handoffIds.push_back(handoff.reservationId);
                    eventsLog.push_back("DEVIR: " + facId + " dusuruldu -> sirada bekleyen " + next.userName
                        + " adina #" + to_string(handoff.reservationId) + " acildi.");
                    handedOver = true;
                    break;
                }
                if (!handedOver) {
                    eventsLog.push_back("IPTAL: " + facId + " suresinde onaylanmadi, alan bosa cikti.");
                }
            }
        }
        return eventsLog;
    }

    int GhostBusterEngine::getWatchedCount() const {
        return watchHeap.size();
    }

}