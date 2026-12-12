#pragma once
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include "SortSearchEngine.h"

using namespace std;

namespace SmartCampus {

    // Zaman / Uzay Analiz Tablosunun tek bir satırı
    struct OperationRecord {
        string operationName = "";   // Örn: "AVL Arama", "Dijkstra En Kisa Yol"
        string dataStructure = "";   // Örn: "AVLTree", "CampusGraph"
        int dataSize = 0;            // Veri boyutu (N)
        long long stepCount = 0;     // Adım / karşılaştırma sayısı
        double elapsedMicros = 0.0;  // Süre (mikrosaniye)
        size_t memoryBytes = 0;      // Bellek kullanımı (Byte)
        string timeBigO = "";        // Örn: "O(log N)"
        string spaceBigO = "";       // Örn: "O(N)"
    };

    class ComplexityProfiler {
    private:
        vector<OperationRecord> records;

    public:
        // Yeni bir performans kaydını listeye ekle
        void addRecord(const OperationRecord& rec) {

            records.push_back(rec);
            if (records.size() > 100) {
                records.erase(records.begin()); //ram sismesin diye en eski kayit silinir
            }


        }

        // SortSearchEngine'den gelen AlgorithmMetrics'i kaydet
        void recordFromMetrics(const AlgorithmMetrics& m, const string& dsName) {
            // TODO 2:
            OperationRecord rec;
            rec.operationName = m.algorithmName;
            rec.dataStructure = dsName;
            rec.dataSize = m.dataSize;
            rec.stepCount = m.comparisons;
            rec.elapsedMicros = m.elapsedMicroseconds;
            rec.memoryBytes = m.auxiliaryMemoryBytes;
            rec.timeBigO = m.timeComplexityBigO;
            rec.spaceBigO = m.spaceComplexityBigO;
            addRecord(rec);

        }

        double getAverageTimeMicros() const {
            if (records.empty()) return 0.0;
            double total = 0.0;
            for (const OperationRecord& rec : records) {
                total += rec.elapsedMicros;
            }
            return total / records.size();
        }

        OperationRecord getSlowestOperation() const {
            if (records.empty()) return OperationRecord{};
            // En uzun sureni dogrusal arama ile bul: O(N)
            size_t slowest = 0;
            for (size_t i = 1; i < records.size(); i++) {
                if (records[i].elapsedMicros > records[slowest].elapsedMicros) slowest = i;
            }
            return records[slowest];
        }

        const vector<OperationRecord>& getAllRecords() const {
            return records;
        }

        void clear() {
            records.clear();
        }

        // CLI ve WinForms için hizalı Zaman/Uzay analiz tablosu üretir (Hazır)
        string formatTableText() const {
            ostringstream out;
            out << left
                << setw(26) << "OPERASYON"
                << setw(16) << "VERI YAPISI"
                << setw(6) << "N"
                << setw(10) << "ADIM"
                << setw(12) << "SURE(us)"
                << setw(10) << "RAM(B)"
                << setw(14) << "ZAMAN"
                << setw(10) << "UZAY" << "\n";
            out << string(104, '-') << "\n";

            for (const OperationRecord& r : records) {
                out << left
                    << setw(26) << r.operationName.substr(0, 25)
                    << setw(16) << r.dataStructure.substr(0, 15)
                    << setw(6) << r.dataSize
                    << setw(10) << r.stepCount
                    << setw(12) << fixed << setprecision(2) << r.elapsedMicros
                    << setw(10) << r.memoryBytes
                    << setw(14) << r.timeBigO
                    << setw(10) << r.spaceBigO << "\n";
            }
            return out.str();
        }
    };

}