#pragma once
#include <string>
#include <vector>
#include <stdexcept>

// KUYRUK YAPISI: FIRST IN FIRST OUT 
// Yer boşalınca en önce giren kişi sırayı almalı.
using namespace std;
namespace SmartCampus {

    // Iki elemanin yerini degistirir
    template <typename T> // Her tipten iki elemanı değiştirebilsin diye.
    inline void swapEntries(T& a, T& b) {
        T temp = a;
        a = b;
        b = temp;
    }

    struct WaitlistEntry { // Bekleme listesindeki kişinin bilgileri
        string userId;
        string userName;
        string facilityId; // Beklediği yerin kodu SAHA-FUTBOL vs.
        int requestTimeMinutes; // Sıraya girdiği zaman.
        int userTrustScore; // Güven skoru.
        bool isStudent;             // Sinav haftasinda ogrenciler misafirlerden once gelir

        WaitlistEntry()
            : userId(""), userName(""), facilityId(""), requestTimeMinutes(0), userTrustScore(100), isStudent(true) {
        } // Parametresiz constructor

        WaitlistEntry(const string& uId, const string& uName, const string& facId,
            int reqTime, int trust = 100, bool student = true)
            : userId(uId), userName(uName), facilityId(facId),
            requestTimeMinutes(reqTime), userTrustScore(trust), isStudent(student) {
        } // Parametreli Constructor.
    };

    // STANDART FIFO KUYRUK (Bağlı Liste Tabanlı)
#pragma region Kuyruk Sinifi
    template <typename T>
    class WaitlistQueue {
    private:
        struct Node { 
            T data;
            Node* next;
            Node(const T& val) : data(val), next(nullptr) {}
        };

        Node* frontNode;
        Node* rearNode; 
        /*Kuyruğun arkası. Yeni gelen buraya eklenir. Arkayı ayrıca tuttuğumuz için sona eklemek O(1);
        tutmasaydık her seferinde sona kadar yürümek gerekirdi O(N) */
        int currentSize; // Eleman Sayısı
        int lastOpSteps; // BigO hesabı için son işlem sayısı

    public:
        WaitlistQueue() : frontNode(nullptr), rearNode(nullptr), currentSize(0), lastOpSteps(0) {} // Parametresiz  Constructor

        ~WaitlistQueue() { // Tüm diziyi temizleyen destructor(yıkıcı)
            clear();
        }

        WaitlistQueue(const WaitlistQueue& other) : frontNode(nullptr), rearNode(nullptr), currentSize(0), lastOpSteps(0) { // Parametreli Constructor
            Node* curr = other.frontNode;
            while (curr) {
                enqueue(curr->data);
                curr = curr->next;
            }
        }

        WaitlistQueue& operator=(const WaitlistQueue& other) {
            if (this != &other) {
                clear();
                Node* curr = other.frontNode;
                while (curr) {
                    enqueue(curr->data);
                    curr = curr->next;
                }
            }
            return *this; // Zincir atama için kendini döndürür
        }

        // O(1) Zaman Karmaşıklığı
        void enqueue(const T& item) { // arkadan eleman eklenir.
            lastOpSteps = 1;
            Node* newNode = new Node(item);
            if (isEmpty()) {
                frontNode = rearNode = newNode;
            }
            else {
                rearNode->next = newNode;
                rearNode = newNode;
            }
            currentSize++;
        }

        // O(1) Zaman Karmaşıklığı
        T dequeue() { // önden eleman alınır.
            lastOpSteps = 1;
            if (isEmpty()) {
                throw runtime_error("Kuyruk bos: Bekleyen ogrenci yok!");
            }
            Node* temp = frontNode;
            T val = temp->data;
            frontNode = frontNode->next;
            if (frontNode == nullptr) {
                rearNode = nullptr;
            }
            delete temp;
            currentSize--;
            return val; // çıkan kişi döndürülür.
        }

        const T& front() const { //Sıradaki kişiye çıkarmadan bakar.
            if (isEmpty()) {
                throw runtime_error("Kuyruk bos!");
            }
            return frontNode->data; //Öndeki verinin referansı döner.
        }

        bool isEmpty() const { return frontNode == nullptr; }
        int size() const { return currentSize; }
        int getLastOpSteps() const { return lastOpSteps; }

        size_t getMemoryUsageBytes() const {
            return sizeof(*this) + (static_cast<size_t>(currentSize) * sizeof(Node));
        }//Yaklaşık bellek = sınıf + (eleman sayısı × kutu boyutu). Uzay O(N).

        void clear() {
            while (!isEmpty()) { //Boş olana kadar dequeue çağrılır; her çağrı bir kutuyu siler. N eleman için O(N).
                dequeue();
            }
        }


        // Diziye kopyalamanın sebebi kuyruk yapısında ortadan eleman silemiyor oluşumuz. Örneğin rezervasyon sırasında ortalarda bir kişi
        // sıradan çıkmaya karar verirse onu silmek için diziye dönüştürmemiz gerek. Sonra yine kuyruk oluştururuz yeni diziyle.
        vector<T> toVector() const { // Kuyruğu önden arkaya bir diziye kopyalar. 
            vector<T> result;
            Node* curr = frontNode;
            while (curr) {
                result.push_back(curr->data);
                curr = curr->next;
            }
            return result;
        }
    };

#pragma endregion
#pragma region Max_Hesap Sinifi
    // ÖNCELİKLİ BEKLEME LİSTESİ (Sinav haftasi) - ikili MAX-HEAP
    // Oncelik: 1) ogrenci > misafir  2) yuksek guven puani  3) erken istek
    // push / pop O(log N), top O(1)
    // Heap her zaman tam ağaç olduğundan dizide boşluk olmaz yani pointer a gerek yoktur.
    class PriorityWaitlist {
    private:
        vector<WaitlistEntry> heap; // Heap in elemanları dizide tutulur.
        int lastOpSteps; // Big O hesabı için.

        static bool higher(const WaitlistEntry& a, const WaitlistEntry& b) { // a, b'den daha mı öncelikli ?
            if (a.isStudent != b.isStudent) return a.isStudent;
            if (a.userTrustScore != b.userTrustScore) return a.userTrustScore > b.userTrustScore;
            return a.requestTimeMinutes < b.requestTimeMinutes; // daha mı erken istek attı
        }

    public:
        PriorityWaitlist() : lastOpSteps(0) {}

        void push(const WaitlistEntry& e) { // yeni kişiyi öncelikli listeye ekle
            lastOpSteps = 1;
            heap.push_back(e); // yeni eleman dizinin sonuna eklenir. (ağaçta en sağ alt)
            int i = static_cast<int>(heap.size()) - 1; // yeni elemanın indeksi.
            while (i > 0) { // kökte değilken yukarı çıkmaya devam et.
                lastOpSteps++;
                int parent = (i - 1) / 2; 
                // eleman üstteki ebeveyninden daha öncelikliyse yer değiştir değilse dur.
                if (!higher(heap[i], heap[parent])) break;
                swapEntries(heap[i], heap[parent]);
                i = parent;
            }
        }

        WaitlistEntry pop() { // en öncelikliyi çıkart
            if (heap.empty()) throw runtime_error("Oncelikli liste bos!");
            lastOpSteps = 1;
            WaitlistEntry top = heap.front(); // kökteki eleman saklanır
            heap[0] = heap.back(); // en sondaki eleman kök olur
            heap.pop_back(); // son eleman artık kökte olduğundan silinir.
            int n = static_cast<int>(heap.size());
            int i = 0;
            while (true) {
                lastOpSteps++;
                int best = i, l = 2 * i + 1, r = 2 * i + 2; // kendisi, sol çocuk, sağ çocuk
                if (l < n && higher(heap[l], heap[best])) best = l; // sol çocuk var ve daha öncelikliyse best sol çocuk olur
                if (r < n && higher(heap[r], heap[best])) best = r; // sağ çocuk var ve daha öncelikliyse best sağ çocuk olur
                if (best == i) break; // bunlar değilse kendisidir..
                swapEntries(heap[i], heap[best]); // kendiside değilse en öncelikli çocukla yer degistir.
                i = best;
            }
            return top; // en öncelikli kişi döndürülür.
        }

        const WaitlistEntry& top() const { // En öncelikli kişiye çıkarmadan bakar.
            if (heap.empty()) throw runtime_error("Oncelikli liste bos!");
            return heap.front();
        }

        bool isEmpty() const { return heap.empty(); }
        int size() const { return static_cast<int>(heap.size()); }
        int getLastOpSteps() const { return lastOpSteps; }

        // Normal FIFO kuyrugu oncelik sirasina gore yeniden dizer (heap sort mantıgı): O(N log N)
        static void reorder(WaitlistQueue<WaitlistEntry>& queue) { /*Sınav haftası açıldığında bekleme kuyruğu bu fonksiyonla yeniden sıralanır*/
            PriorityWaitlist pq; // geçici öncelikli liste
            vector<WaitlistEntry> all = queue.toVector(); 
            for (size_t i = 0; i < all.size(); i++) pq.push(all[i]);// herkesi şimdilik listeye al.
            queue.clear(); // asıl kuyruğu boşalt
            while (!pq.isEmpty()) queue.enqueue(pq.pop()); //Heap'ten en öncelikliden başlayarak sırayla çıkarılıp kuyruğa geri eklenir.
            // Kuyruğun en önünde en öncelikli kişi olur.
        }
    };
#pragma endregion
#pragma region Min_Heap Sinifi
    // MIN-HEAP ÖNCELİKLİ KUYRUK (Hayalet Masa 15 dk Check-In ve 10 dk İhbar Sayacı)
    struct GhostWatchItem {
        int reservationId;
        string facilityId;
        string userId;
        int deadlineMinutes;   // Bu dakikaya kadar check-in yapılmazsa masa düşer (En küçük en üstte)
        bool isReportedGhost;  // Başka öğrenci tarafından "silgi bırakılmış" ihbarı mı?

        GhostWatchItem() // parametresiz constructor
            : reservationId(0), facilityId(""), userId(""), deadlineMinutes(0), isReportedGhost(false) {
        }
        
        GhostWatchItem(int resId, const string& facId, const string& uId, int deadline, bool reported) // parametreli constructor.
            : reservationId(resId), facilityId(facId), userId(uId),
            deadlineMinutes(deadline), isReportedGhost(reported) {
        }

        bool operator<(const GhostWatchItem& other) const {
            return this->deadlineMinutes < other.deadlineMinutes;
        } // küçük olanı bul.
    };

    class GhostTimerMinHeap { // sadece rezervasyon sayaçları için yazılmıştır.
    private:
        vector<GhostWatchItem> heap;
        int lastOpSteps;

        void heapifyUp(int index) { // sona eklenen elemanı doğru yerine kadar yukarı çıkart.
            while (index > 0) {
                lastOpSteps++;
                int parent = (index - 1) / 2;
                if (heap[index] < heap[parent]) {
                    swapEntries(heap[index], heap[parent]);
                    index = parent;
                }
                else {
                    break;
                }
            }
        }

        void heapifyDown(int index) { // Köke konan elemanı doğru yerine kadar aşağı indirir.
            int n = static_cast<int>(heap.size());
            while (true) {
                lastOpSteps++;
                int smallest = index;
                int left = 2 * index + 1;
                int right = 2 * index + 2;

                if (left < n && heap[left] < heap[smallest]) smallest = left;
                if (right < n && heap[right] < heap[smallest]) smallest = right;

                if (smallest != index) {
                    swapEntries(heap[index], heap[smallest]);
                    index = smallest;
                }
                else {
                    break;
                }
            }
        }

    public:
        GhostTimerMinHeap() : lastOpSteps(0) {}

        // O(log N) Ekleme
        void push(const GhostWatchItem& item) { //  Yeni rezervasyon yapıldığında veya ihbar geldiğinde sayaç buraya eklenir.
            lastOpSteps = 1;
            heap.push_back(item);
            heapifyUp(static_cast<int>(heap.size()) - 1);
        }

        // O(log N) En Yakın Süreli Elemanı Çıkarma
        GhostWatchItem popMin() {
            lastOpSteps = 1;
            if (heap.empty()) {
                throw runtime_error("MinHeap bos!");
            }
            GhostWatchItem minItem = heap.front();
            heap[0] = heap.back();
            heap.pop_back();
            if (!heap.empty()) {
                heapifyDown(0);
            }
            return minItem;
        }

        const GhostWatchItem& peekMin() const { // en erken dolan kayda çıkartmadan bakar.
            if (heap.empty()) {
                throw runtime_error("MinHeap bos!");
            }
            return heap.front();
        }

        bool isEmpty() const { return heap.empty(); }
        int size() const { return static_cast<int>(heap.size()); } // eleman sayısı
        int getLastOpSteps() const { return lastOpSteps; }
        const vector<GhostWatchItem>& getRawData() const { return heap; } // Heap dizisinin kendisi (testlerde ve ekranda listelemek için)
    };
#pragma endregion
}