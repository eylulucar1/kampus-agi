#pragma once
#include <string>
#include <vector>
#include <chrono>
#include <cmath>
#include "FacilityNode.h"
#include "HashTable.h"  
#include "MinHeap.h"  
/*Dijkstra her yöne eşit yayılır. A* önceliğe hedefe olan tahmini mesafeyi ekler , bu yüzden
hedefe doğru gider ve daha az nokta gezer.
*/
using namespace std;

namespace SmartCampus {

    // Sonsuz mesafe yerine basit ve okunaklı bir büyük sayı
    const double INF = 999999.0;

    // İki bina arasındaki yürüyüş yolu (Kenar / Edge)
    struct CampusEdge {
        string toId;          // Gidilen bina/alan ID'si
        double distance;      // Mesafe (metre)
        int walkSeconds;      // Yürüme süresi (saniye)
        bool isAccessible;    // Engelsiz / Rampalı yol mu?
    };

    // Min-heap'e konan kayit: (oncelik, nokta). Kucuk oncelik once cikar.
    // Oncelik esitse ID'ye gore (her calismada ayni sonuc icin).
    struct HeapEntry {
        double priority;
        string id;
        bool operator<(const HeapEntry& other) const {
            if (priority != other.priority) return priority < other.priority;
            return id < other.id;
        }
    };

    // Yolu sondan basa toplayip ters cevirir
    inline void reversePath(vector<string>& path) {
        int i = 0;
        int j = (int)path.size() - 1;
        while (i < j) {
            string temp = path[i];
            path[i] = path[j];
            path[j] = temp;
            i++;
            j--;
        }
    }

    // Yol bulma sonucunu tek pakette döndüren yapı
    struct RouteResult {
        bool found = false;
        vector<string> path;          // Geçilecek noktalar: ["GIRIS", "B-BLOK", "KUTUPHANE"]
        double totalDistance = 0.0;   // Toplam metre
        int totalSeconds = 0;         // Toplam saniye
        int visitedNodes = 0;         // Big-O analizi için bakılan düğüm sayısı
        vector<string> visitedOrder;  // Algoritmanin kesinlestirdigi dugumler, siraya gore (haritada gosterilir)
        double elapsedMicros = 0.0;   // Çalışma süresi (mikrosaniye)
    };

    class CampusGraph {
    private:
        HashTable<string, FacilityNode> nodes;          // Tüm binalar / alanlar
        HashTable<string, vector<CampusEdge>> adjList;  // Her binanın komşu yolları
        double heuristicScale = -1.0;                       // A* icin: (yol / kus ucusu) oraninin en kucugu

        double straightLine(const string& a, const string& b) const { // iki nokta arasındaki kuş uçuşu mesafe
            auto ia = nodes.find(a);
            auto ib = nodes.find(b);
            if (ia == nodes.end() || ib == nodes.end()) return 0.0;
            double dx = ia->second.coordX - ib->second.coordX;
            double dy = ia->second.coordY - ib->second.coordY;
            return sqrt(dx * dx + dy * dy);
        }

    public:
        // A* sezgiseli h(n) = k * kus_ucusu(n, hedef).
        // k = tum kenarlarda min(gercek mesafe / kus ucusu). Boylece h hicbir zaman gercek
        // mesafeyi gecmez (kabul edilebilir + tutarli) ve A* her zaman EN KISA yolu bulur.
        double getHeuristicScale() {
            if (heuristicScale >= 0.0) return heuristicScale;
            double k = -1.0;
            for (auto& pair : adjList) {
                for (const CampusEdge& e : pair.second) {
                    double s = straightLine(pair.first, e.toId);
                    if (s <= 0.0001) continue;
                    double ratio = e.distance / s;
                    if (k < 0.0 || ratio < k) k = ratio;
                }
            }
            heuristicScale = (k < 0.0) ? 0.0 : k;
            return heuristicScale;
        }

        // 1. Haritaya yeni bina, derslik, saha veya dolap ekle
        void addFacility(const FacilityNode& node) {
            nodes[node.facilityId] = node;
            heuristicScale = -1.0;
        }

        // 2. İki nokta arasına çift yönlü yürüyüş yolu ekle
        void addPath(string fromId, string toId, double dist, int seconds, bool accessible = true) {
            adjList[fromId].push_back({ toId, dist, seconds, accessible });
            adjList[toId].push_back({ fromId, dist, seconds, accessible });
            heuristicScale = -1.0;
        }

        // ID'ye göre bina bilgisini getir
        FacilityNode* getFacility(string id) {
            if (nodes.count(id)) return &nodes[id];
            return nullptr;
        }

        const HashTable<string, FacilityNode>& getAllFacilities() const {
            return nodes;
        }

        // 3. DIJKSTRA EN KISA YOL ALGORİTMASI - O((V + E) log V)
        RouteResult findShortestPath(string startId, string targetId, bool onlyAccessible = false) {
            RouteResult result;
            auto startTime = chrono::high_resolution_clock::now();

            // Başlangıç veya hedef haritada yoksa boş dön
            if (!nodes.count(startId) || !nodes.count(targetId)) {
                return result;
            }

            HashTable<string, double> dist;      // En kısa mesafeler
            HashTable<string, int> timeSpent;    // Toplam yürüme süreleri
            HashTable<string, string> parent;    // Yolu geriye doğru çizmek için "nereden geldim?" kaydı

            // Başta tüm mesafeleri sonsuz (INF) yap
            for (auto& pair : nodes) {
                dist[pair.first] = INF;
                timeSpent[pair.first] = 0;
            }

            // Min-Heap: Her zaman en kısa mesafeli noktayı en tepede tutar
            MinHeap<HeapEntry> pq;

            dist[startId] = 0.0;
            pq.push({ 0.0, startId });

            while (!pq.empty()) {
                HeapEntry top = pq.pop();
                double currentDist = top.priority;
                string current = top.id;

                // Daha kısa bir yol zaten bulunduysa bu eski kaydı atla
                if (currentDist > dist[current]) continue;

                result.visitedNodes++;
                result.visitedOrder.push_back(current);

                // Hedefe ulaştıysak aramayı bitir
                if (current == targetId) break;

                // Mevcut binanın tüm komşularına bak
                for (CampusEdge& edge : adjList[current]) {
                    // Engelsiz rota seçildiyse merdivenli yolu atla
                    if (onlyAccessible && !edge.isAccessible) continue;

                    double newDist = dist[current] + edge.distance;

                    // Eğer bu yol daha kısaysa güncelle ve kuyruğa ekle
                    if (newDist < dist[edge.toId]) {
                        dist[edge.toId] = newDist;
                        timeSpent[edge.toId] = timeSpent[current] + edge.walkSeconds;
                        parent[edge.toId] = current;
                        pq.push({ newDist, edge.toId });
                    }
                }
            }

            // Hedefe ulaşılabildiyse yolu sondan başa toplayıp ters çevir
            if (dist[targetId] < INF) {
                result.found = true;
                result.totalDistance = dist[targetId];
                result.totalSeconds = timeSpent[targetId];

                string step = targetId;
                while (step != startId) {
                    result.path.push_back(step);
                    step = parent[step];
                }
                result.path.push_back(startId);
                reversePath(result.path);
            }

            auto endTime = chrono::high_resolution_clock::now();
            result.elapsedMicros = chrono::duration<double, micro>(endTime - startTime).count();
            return result;
        }

        // 3b. A* EN KISA YOL - Dijkstra ile ayni sonucu verir ama hedefe yonelerek
        //     daha az dugum gezer. f(n) = g(n) + h(n). O((V + E) log V) en kotu durum.
        RouteResult findShortestPathAStar(string startId, string targetId, bool onlyAccessible = false) {
            RouteResult result;
            auto startTime = chrono::high_resolution_clock::now();
            if (!nodes.count(startId) || !nodes.count(targetId)) return result;

            double k = getHeuristicScale();
            HashTable<string, double> g;
            HashTable<string, int> timeSpent;
            HashTable<string, string> parent;
            HashTable<string, bool> closed;
            for (auto& pair : nodes) {
                g[pair.first] = INF;
                timeSpent[pair.first] = 0;
            }

            MinHeap<HeapEntry> open;

            g[startId] = 0.0;
            open.push({ k * straightLine(startId, targetId), startId });

            while (!open.empty()) {
                string current = open.pop().id;
                if (closed[current]) continue;
                closed[current] = true;
                result.visitedNodes++;
                result.visitedOrder.push_back(current);
                if (current == targetId) break;

                for (CampusEdge& edge : adjList[current]) {
                    if (onlyAccessible && !edge.isAccessible) continue;
                    if (closed[edge.toId]) continue;
                    double tentative = g[current] + edge.distance;
                    if (tentative < g[edge.toId]) {
                        g[edge.toId] = tentative;
                        timeSpent[edge.toId] = timeSpent[current] + edge.walkSeconds;
                        parent[edge.toId] = current;
                        open.push({ tentative + k * straightLine(edge.toId, targetId), edge.toId });
                    }
                }
            }

            if (g[targetId] < INF) {
                result.found = true;
                result.totalDistance = g[targetId];
                result.totalSeconds = timeSpent[targetId];
                string step = targetId;
                while (step != startId) {
                    result.path.push_back(step);
                    step = parent[step];
                }
                result.path.push_back(startId);
                reversePath(result.path);
            }

            auto endTime = chrono::high_resolution_clock::now();
            result.elapsedMicros = chrono::duration<double, micro>(endTime - startTime).count();
            return result;
        }

        // 3c. TEK KAYNAKTAN TUM DUGUMLERE MESAFE (tek Dijkstra kosusu)
        HashTable<string, double> distancesFrom(string startId, bool onlyAccessible = false) {
            HashTable<string, double> dist;
            for (auto& pair : nodes) dist[pair.first] = INF;
            if (!nodes.count(startId)) return dist;
            MinHeap<HeapEntry> pq;
            dist[startId] = 0.0;
            pq.push({ 0.0, startId });
            while (!pq.empty()) {
                HeapEntry top = pq.pop();
                double d = top.priority;
                string u = top.id;
                if (d > dist[u]) continue;
                for (CampusEdge& e : adjList[u]) {
                    if (onlyAccessible && !e.isAccessible) continue;
                    double nd = d + e.distance;
                    if (nd < dist[e.toId]) {
                        dist[e.toId] = nd;
                        pq.push({ nd, e.toId });
                    }
                }
            }
            return dist;
        }

        // 4. ÇOK DURAKLI ROTA (Örn: Giriş -> Akıllı Dolap -> Yemekhane -> Kütüphane)
        RouteResult findMultiStopRoute(vector<string> stops, bool onlyAccessible = false) {
            RouteResult totalRoute;
            if (stops.size() < 2) return totalRoute;

            for (size_t i = 0; i < stops.size() - 1; i++) {
                RouteResult part = findShortestPath(stops[i], stops[i + 1], onlyAccessible);
                if (!part.found) {
                    totalRoute.found = false;
                    return totalRoute;
                }

                totalRoute.totalDistance += part.totalDistance;
                totalRoute.totalSeconds += part.totalSeconds;
                totalRoute.visitedNodes += part.visitedNodes;
                totalRoute.elapsedMicros += part.elapsedMicros;

                // Durakların iki kez yazılmaması için ilk parçadan sonra 1. indeksten ekle
                size_t startIdx = (i == 0) ? 0 : 1;
                for (size_t j = startIdx; j < part.path.size(); j++) {
                    totalRoute.path.push_back(part.path[j]);
                }
            }

            totalRoute.found = true;
            return totalRoute;
        }

        // 5. BULUNDUĞUN YERE EN YAKIN BOŞ ALANI BUL (Derslik, Otopark, Masa vb.)
        // Tek Dijkstra ile tum mesafeler hesaplanir, en yakin uygun aday secilir,
        // sonra yalnizca o hedefe yol cizilir: O((V + E) log V) (eskisi aday basina 1 Dijkstra idi)
        RouteResult findNearestAvailable(string currentLocationId, FacilityType wantedType, bool onlyAccessible = false) {
            RouteResult bestRoute;
            bestRoute.totalDistance = INF;
            HashTable<string, double> dist = distancesFrom(currentLocationId, onlyAccessible);

            string bestId = "";
            double bestDist = INF;
            for (auto& pair : nodes) {
                FacilityNode& facility = pair.second;
                if (facility.type == wantedType && facility.isAvailable &&
                    facility.currentOccupancy < facility.capacity && dist[pair.first] < bestDist) {
                    bestDist = dist[pair.first];
                    bestId = pair.first;
                }
            }
            if (!bestId.empty()) bestRoute = findShortestPath(currentLocationId, bestId, onlyAccessible);
            return bestRoute;
        }

        int getNodeCount() const { return (int)nodes.size(); }
    };

}