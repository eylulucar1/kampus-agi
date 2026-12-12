#pragma once
#include <string>
#include <vector>
#include "FacilityNode.h"
#include "SortSearchEngine.h"

using namespace std;

namespace SmartCampus {

    // Öğrencinin arama yaparken seçtiği tercihler
    struct SensoryPreferences {
        int maxNoiseDb = 40;           // İstenen maksimum gürültü (dB)
        bool needPowerOutlet = false;  // 220V priz şart mı?
        bool needTypeC = false;        // Type-C şarj portu ister mi?
        bool preferWindow = false;     // Pencere kenarı ister mi?
        string wantedStudyTag = "";    // Örn: "#MAT102" (boşsa dikkate alınmaz)
    };

    // Bir alanı ve o alanın aldığı uyum puanını bir arada tutan paket
    struct ScoredFacility {
        FacilityNode facility;
        double matchScore;
    };

    class SensoryFilter {
    public:

        static double calculateMatchScore(const FacilityNode& node, const SensoryPreferences& pref) {
            double score = 50.0; // Her alan 50 başlangıç puanıyla başlar

            if (node.noiseLevelDb <= pref.maxNoiseDb) {
                score += 20;
            }
            else {
                score -= 25;
            }
            
            if (pref.needPowerOutlet == true) {
                if (node.hasPowerOutlet == true) {
                    score += 15;
                }
                else {
                    score -= 20;
                }
            }
            

            if (pref.needTypeC == true && node.hasTypeCPort == true) {
                score += 10;
            }
            if (pref.preferWindow == true && node.isWindowSide == true) {
                score += 10;
            }
            if ((!pref.wantedStudyTag.empty()) && node.studyTag == pref.wantedStudyTag) {
                score += 15;
            }
            if (node.getOccupancyRate() >= 80.0) {
                score -= 10;
            }
            if (score > 100) {
                score = 100;
            }
            if (score < 0) {
                score = 0;
            }
            
            return score;
        }

        static vector<ScoredFacility> filterAndRank(
            const vector<FacilityNode>& allNodes,
            const SensoryPreferences& pref,
            bool onlyAvailable,
            AlgorithmMetrics& outMetrics
        ) {
            vector<ScoredFacility> results;

            for (const FacilityNode& node : allNodes) {
                if (onlyAvailable == true && !(node.isAvailable)) continue;
                double puan = calculateMatchScore(node, pref);
                results.push_back({ node, puan });
            }
            
            outMetrics = SortSearchEngine::quickSort(results, [](const ScoredFacility& a, const ScoredFacility& b) {
                return a.matchScore > b.matchScore;
                });
            return results;
        }
    };

}