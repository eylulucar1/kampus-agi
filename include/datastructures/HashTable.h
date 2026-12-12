#pragma once
#include <string>
#include <stdexcept> //Olmayan anahtar istenirse out_of_range fırlatmak için

// =====================================================================
//  HASH TABLOSU
//
//  Fikir: anahtari (ornegin "2026001" ya da 42) bir sayiya ceviririz
//  (hash fonksiyonu). Bu sayinin kova sayisina bolumunden kalan,
//  elemanin hangi KOVAYA (bucket) gidecegini soyler.
//
//  Ayni kovaya dusen elemanlar bir BAGLI LISTE ile zincirlenir
//  ("separate chaining" / ayri zincirleme).
//
//      kova 0 -> [ "B-BLOK" | ... ] -> null
//      kova 1 -> null
//      kova 2 -> [ "KUTUPHANE" | ... ] -> [ "YEMEKHANE" | ... ] -> null
//      ...
//
//  Eleman sayisi kova sayisinin 3/4'unu gecince kova sayisi 2 katina
//  cikarilir (rehash). Boylece zincirler kisa kalir.
//
//  Islem                 Ortalama   En kotu (hepsi ayni kovada)
//  ekle  (operator[])    O(1)       O(N)
//  ara   (find/count)    O(1)       O(N)
//  sil   (erase)         O(1)       O(N)
//  gez   (begin..end)    O(N + kova sayisi)
//  Uzay: O(N + kova sayisi)
// =====================================================================

/*Ayrı zincirleme ile: aynı kovaya düşen kayıtlar o kovanın bağlı listesine eklenir (satır 189). Aramada
sadece o zincir gezilir.*/

namespace SmartCampus {

    // ---------------- HASH FONKSIYONLARI ----------------
    // Metin icin "djb2": h = h * 33 + harf
 
    // inline : Başlık dosyasında tanımlı fonksiyonun birden çok yerde eklenmesine izin verir.

    inline unsigned long hashOf(const std::string& text) { // metni sayıya çevirir.
        unsigned long h = 5381;
        for (size_t i = 0; i < text.size(); i++) {
            h = h * 33 + (unsigned char)text[i]; // türkçe karakterlerde negatif sayı çıkması önlenir.
        }
        return h;
    }

    // Tam sayi icin: sayinin kendisi (negatifse isaretsize cevrilir)
    inline unsigned long hashOf(int number) {
        return (unsigned long)(unsigned int)number; // negatifi pozitive çevir sonra unsigned long olarak döndür
    }

    template <typename K, typename V>
    class HashTable {
    public:
        // Zincirdeki bir kutu. Alan adlari std::pair gibi: first = anahtar, second = deger
        struct Node {
            K first; // anahtar tipi
            V second; // değer tipi
            Node* next;
        };

        // ---------------- GEZINTI (iterator) ----------------
        // for (auto& kayit : tablo) { kayit.first ... kayit.second ... }
        // Kovalari sirayla gezer, her kovadaki zinciri bastan sona dolasir.
        class iterator {
        public:
            iterator() : buckets(nullptr), capacity(0), index(0), node(nullptr) {}
            iterator(Node** b, int cap, int idx, Node* n) : buckets(b), capacity(cap), index(idx), node(n) {}

            Node& operator*() const { return *node; }
            Node* operator->() const { return node; }

            // Sonraki elemana gec
            iterator& operator++() {
                node = node->next;                 // once ayni zincirde ilerle
                while (node == nullptr) {          // zincir bittiyse sonraki dolu kovaya atla
                    index++;
                    if (index >= capacity) break;
                    node = buckets[index];
                }
                return *this;
            }

            bool operator==(const iterator& other) const { return node == other.node; }
            bool operator!=(const iterator& other) const { return node != other.node; }

        private:
            Node** buckets;
            int capacity;
            int index;
            Node* node;
        };
        typedef iterator const_iterator;   // basitlik icin tek tur gezici

    private:
        Node** buckets;    // kova dizisi: her kova bir zincirin basini tutar
        int capacity;      // kova sayisi
        int itemCount;     // tablodaki eleman sayisi

        int bucketOf(const K& key) const {
            return (int)(hashOf(key) % (unsigned long)capacity);
        }

        void createBuckets(int cap) {
            capacity = cap;
            itemCount = 0;
            buckets = new Node*[capacity];
            for (int i = 0; i < capacity; i++) buckets[i] = nullptr;
        }

        void deleteAll() {
            for (int i = 0; i < capacity; i++) {
                Node* n = buckets[i];
                while (n != nullptr) {
                    Node* next = n->next;
                    delete n;
                    n = next;
                }
            }
            delete[] buckets;
            buckets = nullptr;
            itemCount = 0;
        }

        // Kova sayisini 2 katina cikar, tum kutulari yeni kovalarina tasi: O(N)
        void grow() {
            int oldCapacity = capacity;
            Node** oldBuckets = buckets;
            capacity = oldCapacity * 2;
            buckets = new Node*[capacity];
            for (int i = 0; i < capacity; i++) buckets[i] = nullptr;

            for (int i = 0; i < oldCapacity; i++) {
                Node* n = oldBuckets[i];
                while (n != nullptr) {
                    Node* next = n->next;
                    int b = bucketOf(n->first);
                    n->next = buckets[b];          // yeni kovanin basina tak
                    buckets[b] = n;
                    n = next;
                }
            }
            delete[] oldBuckets;
        }

        Node* findNode(const K& key) const {
            Node* n = buckets[bucketOf(key)];
            while (n != nullptr) {
                if (n->first == key) return n;
                n = n->next;
            }
            return nullptr;
        }

        void copyFrom(const HashTable& other) {
            for (int i = 0; i < other.capacity; i++) {
                for (Node* n = other.buckets[i]; n != nullptr; n = n->next) {
                    (*this)[n->first] = n->second;
                }
            }
        }

    public:
        HashTable() { createBuckets(16); }
        ~HashTable() { deleteAll(); }

        HashTable(const HashTable& other) {
            createBuckets(other.capacity);
            copyFrom(other);
        }

        HashTable& operator=(const HashTable& other) {
            if (this != &other) {
                deleteAll();
                createBuckets(other.capacity);
                copyFrom(other);
            }
            return *this;
        }

        // EKLE / GUNCELLE: tablo[anahtar] = deger
        // Anahtar yoksa varsayilan degerle eklenir (unordered_map ile ayni davranis). O(1) ortalama
        V& operator[](const K& key) {
            Node* n = findNode(key);
            if (n != nullptr) return n->second;

            if ((itemCount + 1) * 4 > capacity * 3) grow();   // doluluk %75'i gecerse buyu

            int b = bucketOf(key);
            Node* fresh = new Node{ key, V(), buckets[b] };     // zincirin basina ekle
            buckets[b] = fresh;
            itemCount++;
            return fresh->second;
        }

        // ARA: deger yoksa hata firlatir. O(1) ortalama
        V& at(const K& key) {
            Node* n = findNode(key);
            if (n == nullptr) throw std::out_of_range("HashTable: anahtar yok");
            return n->second;
        }

        const V& at(const K& key) const {
            Node* n = findNode(key);
            if (n == nullptr) throw std::out_of_range("HashTable: anahtar yok");
            return n->second;
        }

        // ARA: varsa 1, yoksa 0. O(1) ortalama
        size_t count(const K& key) const { return findNode(key) != nullptr ? 1 : 0; }
        bool contains(const K& key) const { return findNode(key) != nullptr; }

        // ARA: bulunan elemanin gezicisi, yoksa end(). O(1) ortalama
        iterator find(const K& key) const {
            int b = bucketOf(key);
            for (Node* n = buckets[b]; n != nullptr; n = n->next) {
                if (n->first == key) return iterator(buckets, capacity, b, n);
            }
            return end();
        }

        // SIL: silindiyse 1, anahtar yoksa 0. O(1) ortalama
        size_t erase(const K& key) {
            int b = bucketOf(key);
            Node* prev = nullptr;
            Node* n = buckets[b];
            while (n != nullptr) {
                if (n->first == key) {
                    if (prev == nullptr) buckets[b] = n->next;   // zincirin basiydi
                    else prev->next = n->next;                    // aradan cikar
                    delete n;
                    itemCount--;
                    return 1;
                }
                prev = n;
                n = n->next;
            }
            return 0;
        }

        void clear() {
            deleteAll();
            createBuckets(16);
        }

        size_t size() const { return (size_t)itemCount; }
        bool empty() const { return itemCount == 0; }

        iterator begin() const {
            for (int i = 0; i < capacity; i++) {
                if (buckets[i] != nullptr) return iterator(buckets, capacity, i, buckets[i]);
            }
            return end();
        }

        iterator end() const { return iterator(buckets, capacity, capacity, nullptr); }
    };

}
