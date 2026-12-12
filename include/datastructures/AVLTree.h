#pragma once
#include <vector>
using namespace std;
// Sol yükseklik − sağ yükseklik. -1, 0, +1 normal; +2 veya -2 olunca döndürme yapılır.
namespace SmartCampus {

    template <typename Key, typename Value> //Aynı veri yapısını diğer dosyalarda da kullanabilmek için.
    class AVLTree {
    private:
        struct AVLNode {
            Key key;
            Value value;
            int height;
            AVLNode* left;
            AVLNode* right;

            AVLNode(const Key& k, const Value& v)
                : key(k), value(v), height(1), left(nullptr), right(nullptr) {
            }
        };

        AVLNode* root;
        int nodeCount; // dugum sayısı
        mutable int lastOpComparisons; // son islemde kac dügüme bakıldı
        int totalRotations; // toplam döndürme sayısı

        int getHeight(AVLNode* node) const {
            return node ? node->height : 0;
        }

        int getBalanceFactor(AVLNode* node) const { // denge faktörü sol-sağ
            return node ? (getHeight(node->left) - getHeight(node->right)) : 0;
        }

        void updateHeight(AVLNode* node) { // yuksekligi güncelle
            if (node) {
                int leftH = getHeight(node->left);
                int rightH = getHeight(node->right);
                node->height = 1 + (leftH > rightH ? leftH : rightH);
            }
        }

        // Sağa Döndürme (LL Dengesizliği) sol sol dengesizliğinde kullanılır
        AVLNode* rotateRight(AVLNode* y) {
            totalRotations++;
            AVLNode* x = y->left;
            AVLNode* T2 = x->right;
            // y nin sol cocuğu kök olur. y asağı iner. T2 y nin sol cocugu olur
            x->right = y;
            y->left = T2;

            updateHeight(y); // y nin ve x in yuksekligi güncellenir.
            updateHeight(x);
            return x;
        }

        // Sola Döndürme (RR Dengesizliği)
        AVLNode* rotateLeft(AVLNode* x) {
            totalRotations++;
            AVLNode* y = x->right;
            AVLNode* T2 = y->left;

            y->left = x;
            x->right = T2;

            updateHeight(x);
            updateHeight(y);
            return y;
        }

        AVLNode* balance(AVLNode* node) {
            updateHeight(node);
            int bf = getBalanceFactor(node);

            // Sol-Sol (LL)
            if (bf > 1 && getBalanceFactor(node->left) >= 0)
                return rotateRight(node);

            // Sol-Sağ (LR) Fazlalık sol cocuğun sağındaysa
            if (bf > 1 && getBalanceFactor(node->left) < 0) {
                node->left = rotateLeft(node->left);
                return rotateRight(node);
            }

            // Sağ-Sağ (RR)
            if (bf < -1 && getBalanceFactor(node->right) <= 0)
                return rotateLeft(node);

            // Sağ-Sol (RL)
            if (bf < -1 && getBalanceFactor(node->right) > 0) {
                node->right = rotateRight(node->right);
                return rotateLeft(node);
            }

            return node;
        }

        AVLNode* insertNode(AVLNode* node, const Key& key, const Value& value) { // alt ağaca ekleme yapar ve alt ağacın yeni kökünü döndürür.
            lastOpComparisons++;
            if (!node) {
                nodeCount++;
                return new AVLNode(key, value);
            }
            //kücükse sola büyükse sağa eklenir.
            if (key < node->key) {
                node->left = insertNode(node->left, key, value);
            }
            else if (key > node->key) {
                node->right = insertNode(node->right, key, value);
            }
            else { // esitse değer güncellenir
                node->value = value; 
                return node;
            }

            return balance(node); // eklendikten sonra dengeleme islemi
        }

        AVLNode* getMinValueNode(AVLNode* node) const { // en soldaki düğümü getirir.
            AVLNode* current = node;
            while (current && current->left != nullptr) {
                current = current->left;
            }
            return current;
        }

        AVLNode* removeNode(AVLNode* node, const Key& key, bool& removed) { // düğüm silme.
            lastOpComparisons++;
            if (!node) return nullptr;

            //anahtar kücükse soldan büyükse sağdan sil.
            if (key < node->key) {
                node->left = removeNode(node->left, key, removed);
            }
            else if (key > node->key) {
                node->right = removeNode(node->right, key, removed);
            }
            else { // esitse bulundu sil.
                removed = true;
                
                if (!node->left || !node->right) { // düğümün max 1 çocuğu varsa
                    AVLNode* temp = node->left ? node->left : node->right;
                    delete node;
                    nodeCount--;
                    return temp;
                }
                else { // iki çocuğu varsa sağ alt ağacın en kücüğü bulunup anahtarı ve değeri bu düğüme kopyalanır
                    AVLNode* temp = getMinValueNode(node->right);
                    node->key = temp->key;
                    node->value = temp->value;
                    bool dummy = false;
                    node->right = removeNode(node->right, temp->key, dummy);
                }
            }

            return balance(node); // dönüste her düğüm dengelenir.
        }

        AVLNode* searchNode(AVLNode* node, const Key& key) const { // O(logN)
            lastOpComparisons++;
            if (!node || node->key == key) return node;
            if (key < node->key) return searchNode(node->left, key);
            return searchNode(node->right, key);
        }

        void inOrderCollect(AVLNode* node, std::vector<Value>& outList) const { // ağacı inorder gezer ve listeye ekler(kücükten büyüğe)
            if (!node) return;
            inOrderCollect(node->left, outList);
            outList.push_back(node->value);
            inOrderCollect(node->right, outList);
        }

        void destroyTree(AVLNode* node) { // bütün agacı siler
            if (!node) return;
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }

        AVLNode* cloneTree(AVLNode* node) const { // agacın birebir kopyasını olusturur
            if (!node) return nullptr;
            AVLNode* newNode = new AVLNode(node->key, node->value);
            newNode->height = node->height;
            newNode->left = cloneTree(node->left);
            newNode->right = cloneTree(node->right);
            return newNode;
        }

    public:
        AVLTree() : root(nullptr), nodeCount(0), lastOpComparisons(0), totalRotations(0) {}

        ~AVLTree() {
            clear();
        }

        AVLTree(const AVLTree& other)
            : root(nullptr), nodeCount(other.nodeCount),
            lastOpComparisons(other.lastOpComparisons), totalRotations(other.totalRotations) {
            root = cloneTree(other.root); // agac kopyalandı.
        }

        AVLTree& operator=(const AVLTree& other) {
            if (this != &other) { // "Bu ikisi bellekte farklı nesneler mi?" Eğer bu kontrol olmasaydı ağac kendini silerdi ve veriler kaybolurdu.
                clear();
                root = cloneTree(other.root);
                nodeCount = other.nodeCount;
                lastOpComparisons = other.lastOpComparisons;
                totalRotations = other.totalRotations;
            }
            return *this;
        }

        // O(log N) Ekleme veya Güncelleme
        void insert(const Key& key, const Value& value) {
            lastOpComparisons = 0;
            root = insertNode(root, key, value);
        }

        // O(log N) Silme
        bool remove(const Key& key) {
            lastOpComparisons = 0;
            bool removed = false;
            root = removeNode(root, key, removed);
            return removed;
        }

        // O(log N) Arama (Bulunursa pointer, bulunamazsa nullptr döner)
        Value* search(const Key& key) {
            lastOpComparisons = 0;
            AVLNode* res = searchNode(root, key);
            return res ? &(res->value) : nullptr;
        }

        const Value* search(const Key& key) const {
            lastOpComparisons = 0;
            AVLNode* res = searchNode(root, key);
            return res ? &(res->value) : nullptr;
        }

        // Sıralı (In-Order) tüm elemanları döndürür - O(N)
        vector<Value> getInOrderList() const {
            vector<Value> result;
            result.reserve(nodeCount);
            inOrderCollect(root, result);
            return result;
        }
        
        void clear() {
            destroyTree(root);
            root = nullptr;
            nodeCount = 0;
            totalRotations = 0;
        }

        int size() const { return nodeCount; }
        int height() const { return getHeight(root); }
        int getLastOpComparisons() const { return lastOpComparisons; }
        int getTotalRotations() const { return totalRotations; }

        size_t getMemoryUsageBytes() const {
            return sizeof(*this) + (static_cast<size_t>(nodeCount) * sizeof(AVLNode));
        }
    };

}