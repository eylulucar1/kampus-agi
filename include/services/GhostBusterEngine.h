#pragma once
#include <string>
#include <vector>
#include "HashTable.h"   // kendi hash tablomuz (unordered_map yerine)
#include "Reservation.h"
#include "User.h"
#include "AVLTree.h"
#include "WaitlistQueue.h"

using namespace std;

namespace SmartCampus {

    class GhostBusterEngine {
    private:
        GhostTimerMinHeap watchHeap; // Süresi en erken bitecek masayı tepede tutar
        int penaltyPoints = 15;      // Gelmeme cezasi (Rektorluk panelinden ayarlanir)
        int checkInLimit = 15;       // Devredilen yer icin check-in suresi (dk)
        int currentDay = -1;         // Haftanin gunu (0 Pazar ... 6 Cumartesi), yogun saat kurali icin
        int nextHandoffId = 900000;  // Devirle olusan rezervasyonlarin ID araligi (cakismasin diye)
        vector<int> handoffIds;      // Son islemde devirle olusan rezervasyonlar

    public:
        // 1. Yeni yapılan rezervasyonu 15 dakikalık check-in takibine al
        void watchNewReservation(const Reservation& res, int checkInLimitMinutes = 15);

        // 2. Başka bir öğrenci "Bu masada sadece çanta/havlu var" ihbarı yaparsa 10 dk sayaç başlat
        bool reportGhostDesk(int reservationId, int currentTimeMinutes, AVLTree<int, Reservation>& resTree);

        // 3. Süresi dolan hayalet masaları düşür, ceza kes ve bekleme kuyruğundaki ilk kişiye devret
        vector<string> processExpiredTimers(
            int currentTimeMinutes,
            AVLTree<int, Reservation>& resTree,
            HashTable<string, User>& users,
            HashTable<string, WaitlistQueue<WaitlistEntry>>& waitlists
        );

        int getWatchedCount() const;

        // Gelmeme cezasi ayari (0-50 arasi)
        void setPenaltyPoints(int points) {
            if (points < 0) points = 0;
            if (points > 50) points = 50;
            penaltyPoints = points;
        }
        int getPenaltyPoints() const { return penaltyPoints; }

        void setCheckInLimit(int minutes) {
            if (minutes < 5) minutes = 5;
            if (minutes > 60) minutes = 60;
            checkInLimit = minutes;
        }
        int getCheckInLimit() const { return checkInLimit; }
        void setCurrentDay(int dayOfWeek) { currentDay = dayOfWeek; }

        // Devirle yeni olusan rezervasyonlari verir ve listeyi bosaltir (arayuz bildirim gostersin diye)
        vector<int> takeHandoffs() {
            vector<int> out = handoffIds;
            handoffIds.clear();
            return out;
        }
    };

}