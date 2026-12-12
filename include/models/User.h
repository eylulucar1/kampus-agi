#pragma once
#include <string>
#include <vector>
using namespace std;
namespace SmartCampus {

    struct User {
        string userId;          // Örn: "202601001"
        string fullName;        // Örn: "Eylül Uçar"
        string department;      // Örn: "Bilgisayar Mühendisliği"
        int trustScore;              // Başlangıç: 100 (Hayalet masa ihlalinde düşer)
        int activeReservationCount;  // Bir öğrencinin o an aktif olarak tuttuğu toplam rezervasyon sayısını saklayan sayaçtır. Bir öğrencinin tüm kütüphaneyi veya 4 farklı dersliği aynı anda kendi üzerine kapatıp sistemi kilitlemesini engeller.
        int noShowCount;             // Gelinmeyen rezervasyon sayısı

        User()
            : userId(""), fullName(""), department(""),
            trustScore(100), activeReservationCount(0), noShowCount(0) {
        }

        User(const string& id, const string& name, const string& dept, int trust = 100)
            : userId(id), fullName(name), department(dept),
            trustScore(trust), activeReservationCount(0), noShowCount(0) {
        }

        // Hayalet masa cezası uygula
        // Ceza miktari Rektorluk ayarindan gelir (varsayilan 15)
        void applyNoShowPenalty(int points = 15) {
            noShowCount++;
            trustScore -= points;
            if (trustScore < 0) trustScore = 0;
        }

        // Başarılı check-in ödülü
        void rewardCheckIn() {
            trustScore += 5;
            if (trustScore > 100) trustScore = 100;
        }

        // ---- YOGUN SAAT KURALI ----
        // Hafta ici 12:00-17:00 yogun saattir. Guven puani 40'in altindaki kullanici
        // bu saatlere DOKUNAN rezervasyon yapamaz. Her basarili check-in +5 puan getirir.
        enum { PEAK_TRUST_LIMIT = 40, PEAK_START = 12 * 60, PEAK_END = 17 * 60 };

        // Güven puanı 40'ın altındaysa yoğun saatlerde rezervasyon kısıtlanır
        bool canMakePriorityReservation() const {
            return trustScore >= PEAK_TRUST_LIMIT;
        }

        // dayOfWeek: 0 Pazar, 1 Pazartesi ... 6 Cumartesi, -1 bilinmiyor (hafta ici sayilir)
        static bool isPeakTime(int startMinutes, int endMinutes, int dayOfWeek) {
            if (dayOfWeek == 0 || dayOfWeek == 6) return false;   // hafta sonu yogun degil
            return startMinutes < PEAK_END && endMinutes > PEAK_START;   // aralik cakisiyor mu?
        }

        // Bu kullanici bu saat araligina rezervasyon yapabilir mi?
        bool canBookAt(int startMinutes, int endMinutes, int dayOfWeek) const {
            return canMakePriorityReservation() || !isPeakTime(startMinutes, endMinutes, dayOfWeek);
        }
    };

}