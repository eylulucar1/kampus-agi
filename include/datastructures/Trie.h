#pragma once
#include <string>
#include <vector>
#include <cctype>
using namespace std;
// Kelimeleri harf harf saklayan ağaç.
// Arama kutusunda kü yazınca otomatik kütüphane algılaması için.
namespace SmartCampus {
    class Trie {
    private:
        static const int ALPHABET_SIZE = 128; // Standart ASCII karakter seti (Harf, Rakam, #, - dahil)

        struct TrieNode {
            TrieNode* children[ALPHABET_SIZE];
            bool isEndOfWord;
            string originalWord;         // Büyük/küçük harf korunmuş orijinal metin
            vector<string> linkedIds; // Bu kelimeye bağlı Derslik ID veya Takas İlan ID'leri

            TrieNode() : isEndOfWord(false), originalWord("") {
                for (int i = 0; i < ALPHABET_SIZE; ++i) {
                    children[i] = nullptr;
                }
            }
        };

        TrieNode* root;
        int wordCount;
        int totalNodes;
        mutable int lastOpSteps;

        // Büyük/küçük harf duyarsız indeksleme
        int charToIndex(unsigned char c) const {
            unsigned char lower = static_cast<unsigned char>(tolower(c));
            return (lower < ALPHABET_SIZE) ? static_cast<int>(lower) : static_cast<int>('?');
        }

        void collectSuggestions(TrieNode* node, vector<string>& results, int maxResults) const { // bir düğümün altındaki bütün kelimeleri toplar
            // ör: "kü" yazdığınızda kütüphane diye tamamlamak istemesi
            if (!node || static_cast<int>(results.size()) >= maxResults) return;
            lastOpSteps++;

            if (node->isEndOfWord) {
                results.push_back(node->originalWord);
            }

            for (int i = 0; i < ALPHABET_SIZE; ++i) {
                if (node->children[i]) {
                    collectSuggestions(node->children[i], results, maxResults);
                    if (static_cast<int>(results.size()) >= maxResults) return;
                }
            }
        }

        void destroyTrie(TrieNode* node) { // bütün ağacı sil
            if (!node) return;
            for (int i = 0; i < ALPHABET_SIZE; ++i) {
                if (node->children[i]) {
                    destroyTrie(node->children[i]);
                }
            }
            delete node;
        }

    public:
        Trie() : wordCount(0), totalNodes(1), lastOpSteps(0) {
            root = new TrieNode();
        }

        ~Trie() {
            destroyTrie(root);
        }

        // Kopyalama engelleme veya güvenli temizleme
        Trie(const Trie&) = delete;
        Trie& operator=(const Trie&) = delete;

        // O(L) Zaman Karmaşıklığı (L: Kelime Uzunluğu)
        void insert(const string& word, const string& associatedId = "") { // kelime ekleme
            lastOpSteps = 0;
            if (word.empty()) return;

            TrieNode* curr = root;
            for (unsigned char c : word) {
                lastOpSteps++;
                int idx = charToIndex(c);
                if (!curr->children[idx]) {
                    curr->children[idx] = new TrieNode();
                    totalNodes++;
                }
                curr = curr->children[idx];
            }

            if (!curr->isEndOfWord) {
                curr->isEndOfWord = true;
                curr->originalWord = word;
                wordCount++;
            }
            if (!associatedId.empty()) {
                curr->linkedIds.push_back(associatedId);
            }
        }

        // O(L) Tam Eşleşme Kontrolü
        bool searchExact(const std::string& word) const { // kelime trie de tam olarak var mı yok mu onu kontrol eder
            lastOpSteps = 0;
            if (word.empty()) return false;

            TrieNode* curr = root;
            for (unsigned char c : word) {
                lastOpSteps++;
                int idx = charToIndex(c);
                if (!curr->children[idx]) return false;
                curr = curr->children[idx];
            }
            return curr != nullptr && curr->isEndOfWord;
        }

        // O(L + K) Otomatik Tamamlama (Prefix Search)
        vector<string> getAutocompleteSuggestions(const string& prefix, int maxResults = 10) const { //önek e uyan kelimeleri listeler uyan kelime yoksa boş liste döner
            lastOpSteps = 0;
            vector<string> results;
            if (prefix.empty()) return results;

            TrieNode* curr = root;
            for (unsigned char c : prefix) {
                lastOpSteps++;
                int idx = charToIndex(c);
                if (!curr->children[idx]) {
                    return results; // Eşleşen önek yok
                }
                curr = curr->children[idx];
            }

            collectSuggestions(curr, results, maxResults);
            return results;
        }

        // Bir kelimeye veya etikete (#MAT102 gibi) bağlı tüm ID'leri getirir
        vector<string> getLinkedIds(const string& word) const { // ör: "#VeriYapilari" etiketine bağlı masaların kodları
            lastOpSteps = 0;
            TrieNode* curr = root;
            for (unsigned char c : word) {
                lastOpSteps++;
                int idx = charToIndex(c);
                if (!curr->children[idx]) return {};
                curr = curr->children[idx];
            }
            if (curr && curr->isEndOfWord) {
                return curr->linkedIds;
            }
            return {};
        }

        void clear() {
            destroyTrie(root);
            root = new TrieNode();
            wordCount = 0;
            totalNodes = 1;
        }

        int getWordCount() const { return wordCount; }
        int getLastOpSteps() const { return lastOpSteps; }

        size_t getMemoryUsageBytes() const {
            return sizeof(*this) + (static_cast<size_t>(totalNodes) * sizeof(TrieNode));
        }
    };

}