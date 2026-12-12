#pragma once

#include "HashTable.h"         
#include "SortSearchEngine.h"  
#include <vector>
#include <string>
#include <sstream>
#include <chrono>
#include <cctype>
#include "../models/BarterItem.h"
using namespace std;
namespace SmartCampus {

	// Bulunan bir takas dongusu. participants[i], participants[i+1]'in esyasini ister;
	// sonuncu da ilkinin esyasini ister (A -> B -> C -> A).
	struct BarterCycle {
		int cycleId;
		vector<BarterItem> participants;
		string summaryText;
	};

	// =====================================================================
	//  COKLU DONGUSEL TAKAS GRAFI
	//  - Dugum: her takas ilani
	//  - Yonlu kenar X -> Y: X'in istedigi esyayi Y veriyor
	//  - Hash tablosu (itemProviders): esya -> o esyayi veren ilanlar, O(1) erisim
	//  - DFS 3 renk: WHITE (0) ziyaret edilmedi, GRAY (1) aktif yigin, BLACK (2) bitti
	//    GRAY bir dugume geri donulurse kapali bir takas dongusu bulunmustur.
	//  Zaman: O(V + E), Uzay: O(V + E)
	// =====================================================================
	// Siralama kurallari (karsilastirma nesneleri)
	struct IntAscending {
		bool operator()(int a, int b) const { return a < b; }
	};
	struct LongerCycleFirst {
		bool operator()(const vector<int>& a, const vector<int>& b) const { return a.size() > b.size(); }
	};

	class BarterGraph {
	private:
		HashTable<int, BarterItem> listings;
		long long lastOpSteps = 0;
		double lastSearchMicroseconds = 0.0;

		enum Color { WHITE = 0, GRAY = 1, BLACK = 2 };

		// "  Kulaklik " ile "kulaklik" ayni esya sayilsin, büyük kücük harf duyarliligi
		static string normalize(const string& s) {
			size_t b = 0, e = s.size();
			while (b < e && isspace(static_cast<unsigned char>(s[b]))) b++;
			while (e > b && isspace(static_cast<unsigned char>(s[e - 1]))) e--;
			string out;
			for (size_t i = b; i < e; i++) {
				unsigned char c = static_cast<unsigned char>(s[i]);
				out.push_back(c < 128 ? static_cast<char>(tolower(c)) : static_cast<char>(c));
			}
			return out;
		}

		void dfs(int u,
			const HashTable<int, vector<int>>& adj,
			HashTable<int, int>& color,
			vector<int>& path,
			vector<vector<int>>& found,
			int maxLength) {
			color[u] = GRAY;
			path.push_back(u);
			auto it = adj.find(u);
			if (it != adj.end()) {
				for (int v : it->second) {
					lastOpSteps++;
					if (color[v] == GRAY) {
						// Geri kenar: yigindaki v'den u'ya kadar olan kisim bir dongu
						// v'nin yigindaki yerini bul (hazir find yerine basit dongu)
						size_t pos = 0;
						while (pos < path.size() && path[pos] != v) pos++;
						vector<int> cyc;
						for (size_t k = pos; k < path.size(); k++) cyc.push_back(path[k]);
						if (cyc.size() >= 2 && static_cast<int>(cyc.size()) <= maxLength) found.push_back(cyc); 
						// döngü en az 2 kişiyse ve sınırı aşmıyorsa bulunanlara eklenir
					}
					else if (color[v] == WHITE) { // ziyaret edilmediginden V'nin altına bakılır
						dfs(v, adj, color, path, found, maxLength);
					}
				}
			}
			path.pop_back();
			color[u] = BLACK; // döngü bitti
		}

	public:
		BarterItem* getListing(int itemId) { // ID i hash tablosunda arayıp adresini getir
			auto it = listings.find(itemId);
			return it == listings.end() ? nullptr : &it->second;
		}

		void addListing(const BarterItem& item) { // ilanı ekle
			listings[item.itemId] = item;
		}

		void addOrUpdateListing(const BarterItem& item) { // aynı ilan varsa üzerine yaz
			listings[item.itemId] = item;
		}

		bool removeListing(int itemId) { // sil
			return listings.erase(itemId) > 0;
		}

		vector<BarterItem> getAllListings() const { // bütün ilanları listele
			vector<BarterItem> result;
			for (const auto& pair : listings) result.push_back(pair.second);
			return result;
		}

		int getListingCount() const { return static_cast<int>(listings.size()); }
		long long getLastOpSteps() const { return lastOpSteps; }
		double getLastSearchMicroseconds() const { return lastSearchMicroseconds; }
		size_t getMemoryUsageBytes() const { return listings.size() * sizeof(BarterItem); }

		// Bekleyen ilanlar arasindaki takas dongulerini bulur.
		// Donen donguler birbiriyle dugum paylasmaz (bir kisi ayni anda tek takasa girer).
		// maxLength: en fazla kac kisilik zincir (2-6). Kisa zincir = bozulursa az kisi etkilenir.
		vector<BarterCycle> detectAllBarterCycles(int maxLength) {
			auto started = chrono::high_resolution_clock::now();
			lastOpSteps = 0;
			if (maxLength < 2) maxLength = 2;

			// 1) Hash indeks: esya -> veren ilanlar (yalnizca dongu bekleyenler)
			vector<int> ids;
			for (const auto& pair : listings)
				if (pair.second.state == EscrowState::WAITING_FOR_CYCLE) ids.push_back(pair.first);
			SortSearchEngine::quickSort(ids, IntAscending());   // her calismada ayni sonuc

			HashTable<string, vector<int>> itemProviders;
			for (int id : ids) {
				itemProviders[normalize(listings[id].offeredItem)].push_back(id);
				lastOpSteps++;
			}

			// 2) Komsuluk listesi: X -> Y (X'in istedigini Y veriyor; kendi kendine takas yok)
			HashTable<int, vector<int>> adj;
			for (int id : ids) {
				const BarterItem& x = listings[id];
				auto it = itemProviders.find(normalize(x.requestedItem)); // x'in istediği eşyayı veren ilanlar hash tablosunda bulunur. O(1)
				if (it == itemProviders.end()) continue; // kimse vermiyorsa bu ilandan kenar çıkmaz
				for (int y : it->second) {
					lastOpSteps++;
					if (y != id && listings[y].ownerUserId != x.ownerUserId) adj[id].push_back(y);
				}
			}

			// 3) DFS ile geri kenarlari (donguleri) yakala
			HashTable<int, int> color;
			for (int id : ids) color[id] = WHITE;
			vector<int> path;
			vector<vector<int>> found;
			for (int id : ids)
				if (color[id] == WHITE) dfs(id, adj, color, path, found, maxLength);
			/*Hâlâ BEYAZ olan her düğümden DFS başlatılır (graf parça parça olabilir). Her düğüm ve kenar bir kez
            işlenir: O(V + E).*/

			// 4) Dugum paylasmayan donguleri sec (once cok kisiyi kapsayanlar)
			SortSearchEngine::mergeSort(found, LongerCycleFirst());   // MergeSort kararli: esitlerde sira korunur
			HashTable<int, bool> used;
			vector<BarterCycle> cycles;
			for (const vector<int>& cyc : found) {
				bool clash = false;
				for (int id : cyc) if (used[id]) clash = true;
				if (clash) continue;

				BarterCycle cycle;
				cycle.cycleId = static_cast<int>(cycles.size()) + 1;
				ostringstream summary;
				for (size_t i = 0; i < cyc.size(); i++) {
					used[cyc[i]] = true;
					cycle.participants.push_back(listings.at(cyc[i]));
					// Esya, istedigi kisiye akar: (i+1). kisi -> i. kisi
					const BarterItem& receiver = listings.at(cyc[i]);
					const BarterItem& giver = listings.at(cyc[(i + 1) % cyc.size()]);
					if (i > 0) summary << " | ";
					summary << giver.ownerName << " -> " << receiver.ownerName << ": " << giver.offeredItem;
				}
				cycle.summaryText = summary.str();
				cycles.push_back(cycle);
			}
			
			lastSearchMicroseconds = chrono::duration<double, micro>(
				chrono::high_resolution_clock::now() - started).count();
			return cycles;
		}
	};

}
