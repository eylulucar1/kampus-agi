#pragma once
#include <string>
#include <vector>
using namespace std;
namespace SmartCampus {

    // Kampüsteki tüm alan tipleri
    enum class FacilityType {
        BLOCK_CLASSROOM,   // A, B, C Blok Derslikleri
        LIBRARY_DESK,      // Kütüphane Bireysel / Grup Masaları
        CAFETERIA,         // Yemekhane Masaları / Sırası
        SPORTS_FIELD,      // Futbol, Voleybol, Basketbol Sahaları
        PARKING_LOT,       // Okul Otopark Alanları
        SMART_LOCKER       // Döngüsel Takas Dolapları
    };

    struct FacilityNode {
        string facilityId;      // Örn: "B-BLOK-204", "PARK-A05"
        string name;            // Örn: "Merkez Kütüphane Sessiz Masa 12"
        string blockName;       // Örn: "Kütüphane", "B Blok", "Spor Kompleksi"
        FacilityType type;

        int capacity;                // Toplam kapasite (Bireysel masa: 1, Grup odası: 6, Saha: 14)
        int currentOccupancy;        // Anlık doluluk
        bool isAvailable;            // Şu an boş mu?

        int noiseLevelDb;            // Örn: 25 dB (Tam sessiz), 45 dB (Fısıltı), 65 dB (Grup/Ortak)
        bool hasPowerOutlet;         // 220V Priz var mı?
        bool hasTypeCPort;           // Hızlı şarj USB/Type-C var mı?
        bool isWindowSide;           // Pencere kenarı / Doğal ışık alıyor mu?
        string studyTag;        // Ortak çalışma etiketi (Örn: "#MAT102", "#VeriYapilari")
        /*Bir öğrenci kütüphanede masa seçip bu alana "#VeriYapilari" yazdığında, sistem bu etiketi Trie ağacına kaydeder. Başka bir öğrenci arama kutusuna 
        "#Veri" yazdığında Trie onu anında bu masaya yönlendirir; böylece aynı sınava çalışan öğrenciler yan yana gelebilir.*/
        // Harita ve Graf (Dijkstra / A*) koordinatları
        double coordX;
        double coordY;

        FacilityNode()
            : facilityId(""), name(""), blockName(""), type(FacilityType::BLOCK_CLASSROOM),
            capacity(1), currentOccupancy(0), isAvailable(true),
            noiseLevelDb(35), hasPowerOutlet(false), hasTypeCPort(false),
            isWindowSide(false), studyTag(""), coordX(0.0), coordY(0.0) {
        }

        FacilityNode(const string& id, const string& n, const string& block,
            FacilityType t, int cap, int noise, bool outlet, bool typeC, bool window,
            double x = 0.0, double y = 0.0)
            : facilityId(id), name(n), blockName(block), type(t),
            capacity(cap), currentOccupancy(0), isAvailable(true),
            noiseLevelDb(noise), hasPowerOutlet(outlet), hasTypeCPort(typeC),
            isWindowSide(window), studyTag(""), coordX(x), coordY(y) {
        }

        // Doluluk yüzdesini hesapla
        double getOccupancyRate() const {
            if (capacity <= 0) return 100.0;
            return (static_cast<double>(currentOccupancy) / capacity) * 100.0;
        }

        // Alan türünü metin olarak döndür (UI ve CLI tabloları için)
        string getTypeString() const {
            switch (type) {
            case FacilityType::BLOCK_CLASSROOM: return "Derslik";
            case FacilityType::LIBRARY_DESK:    return "Kutuphane";
            case FacilityType::CAFETERIA:       return "Yemekhane";
            case FacilityType::SPORTS_FIELD:    return "Spor Sahasi";
            case FacilityType::PARKING_LOT:     return "Otopark";
            case FacilityType::SMART_LOCKER:    return "Akilli Dolap";
            default:                            return "Bilinmeyen";
            }
        }
    };

}