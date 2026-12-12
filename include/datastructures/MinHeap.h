#pragma once
#include <vector>
#include <stdexcept>
using namespace std;
// =====================================================================
//  MIN-HEAP (Kendi yazdigimiz - hazir priority_queue KULLANILMAZ)
//
//  En KUCUK eleman her zaman en ustte (heap[0]) durur.
//  Dizi icinde tutulan tam ikili agactir:
//      i. elemanin ebeveyni  : (i - 1) / 2
//      i. elemanin sol cocugu: 2 * i + 1
//      i. elemanin sag cocugu: 2 * i + 2
//
//  Dijkstra ve A* bunu "siradaki en yakin noktayi ver" diye kullanir.
//
//  Islem    Zaman      Aciklama
//  push     O(log N)   sona ekle, ebeveyninden kucukse yukari tasi
//  pop      O(log N)   en ustu al, sonuncuyu basa koy, asagi tasi
//  top      O(1)       en ustteki eleman
//  Uzay: O(N)
//
//  T tipinin "<" operatoru olmalidir (kucuk olan once cikar).
// =====================================================================

namespace SmartCampus {

    template <typename T>
    class MinHeap {
    private:
        vector<T> heap;   // agacin dizi hali (sadece duz dizi olarak kullanilir)

        void swapItems(int a, int b) {
            T temp = heap[a];
            heap[a] = heap[b];
            heap[b] = temp;
        }

        // Yeni eleman ebeveyninden kucuk oldukca yukari cikar
        void moveUp(int i) {
            while (i > 0) {
                int parent = (i - 1) / 2;
                if (heap[i] < heap[parent]) {
                    swapItems(i, parent);
                    i = parent;
                }
                else {
                    break;
                }
            }
        }

        // Ustteki eleman cocuklarindan buyuk oldukca asagi indir
        void moveDown(int i) {
            int n = (int)heap.size();
            while (true) {
                int smallest = i;
                int left = 2 * i + 1;
                int right = 2 * i + 2;
                if (left < n && heap[left] < heap[smallest]) smallest = left;
                if (right < n && heap[right] < heap[smallest]) smallest = right;
                if (smallest == i) break;
                swapItems(i, smallest);
                i = smallest;
            }
        }

    public:
        void push(const T& item) { // yeni elemanı heap e ekler. (en sona)
            heap.push_back(item);
            moveUp((int)heap.size() - 1);
        }

        T pop() { // en küçüğü çıkartır.
            if (heap.empty()) throw runtime_error("MinHeap bos!");
            T top = heap[0];
            heap[0] = heap[heap.size() - 1];   // sonuncuyu basa al
            heap.pop_back();
            if (!heap.empty()) moveDown(0);
            return top;
        }

        const T& top() const { // en kücük elemana cıkartmadan bakar.
            if (heap.empty()) throw runtime_error("MinHeap bos!");
            return heap[0];
        }

        bool empty() const { return heap.empty(); } // bos mu?
        int size() const { return (int)heap.size(); } // eleman sayisi
    };

}
