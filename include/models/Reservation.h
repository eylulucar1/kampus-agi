#pragma once
#include <string>
#include <vector>
using namespace std;
namespace SmartCampus {

    enum class ReservationStatus {
        PENDING_CHECKIN,   // Rezerve edildi, 15 dk içinde QR/PIN girişi bekleniyor
        ACTIVE,            // Öğrenci masada / sahada aktif
        GHOST_REPORTED,    // "Bu masa boş / silgi bırakılmış" ihbarı yapıldı (10 dk sayaç)
        COMPLETED,         // Süre bitti, normal tamamlandı
        CANCELLED_NOSHOW   // Süresinde gelinmediği için GhostBuster tarafından düşürüldü
    };

    struct Reservation {
        int reservationId;                     // AVL Ağacı ve Binary Search için benzersiz anahtar
        string userId;                         // Rezervasyonu yapan öğrenci ID
        string facilityId;                     // Hangi masa/derslik/saha/otopark
        int startTimeMinutes;                  // Gün içi dakika (Örn: 09:30 -> 9*60 + 30 = 570)
        int endTimeMinutes;                    // Örn: 11:30 -> 11*60 + 30 = 690
        ReservationStatus status;

        // Grup odaları ve spor sahaları için çoğunluk onayı
        int requiredQuorumCount;               // Gerekli minimum kişi sayısı (Bireysel: 1, Saha: 6)
        string date;                           // "YYYY-AA-GG" (bos ise: bugun). JSON'a kaydedilir
        string purpose;                        // Kullanim amaci (Ders calisma, Spor...). JSON'a kaydedilir
        vector<string> checkedInUsers;         // Onay veren öğrencilerin ID listesi

        Reservation()
            : reservationId(0), userId(""), facilityId(""),
            startTimeMinutes(0), endTimeMinutes(0),
            status(ReservationStatus::PENDING_CHECKIN), requiredQuorumCount(1), date(""), purpose("") {
        }

        Reservation(int resId, const string& uId, const string& facId,
            int startMin, int endMin, int quorum = 1)
            : reservationId(resId), userId(uId), facilityId(facId),
            startTimeMinutes(startMin), endTimeMinutes(endMin),
            status(ReservationStatus::PENDING_CHECKIN), requiredQuorumCount(quorum), date(""), purpose("") {
        }

        // Katılımcı Check-In yaptığında çağrılır
        bool performCheckIn(const string& participantId) {
            // Daha once check-in yaptiysa tekrar ekleme (dogrusal arama, O(K))
            bool already = false;
            for (size_t i = 0; i < checkedInUsers.size(); i++) {
                if (checkedInUsers[i] == participantId) { already = true; break; }
            }
            if (!already) {
                checkedInUsers.push_back(participantId);
            }
            if (static_cast<int>(checkedInUsers.size()) >= requiredQuorumCount) {
                status = ReservationStatus::ACTIVE;
                return true; // Çoğunluk sağlandı, rezervasyon kesinleşti
            }
            return false; // Henüz yeterli kişi onaylamadı
        }

        // İki rezervasyonun saatleri çakışıyor mu? (AVL Ağacı kontrolü için)
        bool overlapsWith(int otherStart, int otherEnd) const {
            return (startTimeMinutes < otherEnd) && (otherStart < endTimeMinutes);
        }

        // Sıralama (QuickSort/MergeSort) ve AVL Ağacı için karşılaştırma operatörleri
        bool operator<(const Reservation& other) const {
            return this->reservationId < other.reservationId;
        }
        bool operator>(const Reservation& other) const {
            return this->reservationId > other.reservationId;
        }
        bool operator==(const Reservation& other) const {
            return this->reservationId == other.reservationId;
        }
    };

}