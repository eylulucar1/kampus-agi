#pragma once

// YIĞIN : LAST IN FIRTS OUT
/* Rezervasyon yapınca, iptal edince ya da takas ilanı
verince işlem yığına itilir. "Geri al" deyince en üstteki işlem çıkarılır ve tersi yapılır: yeni
rezervasyon silinir, iptal edilen geri gelir, ilan kaldırılır. */
#include <string>
#include <vector>  /*listeyi arayüze verirken geçici dizi olarak kullanılıyor*/
#include <stdexcept> /*boş yığından eleman çekilmek istenirse fırlatılan runtime_error hatası buradan gelir.*/
using namespace std;
namespace SmartCampus {

    enum class ActionType { // Kullanıcı hangi işlemi yaptı? Bunu elinde tut.
        CREATE_RESERVATION, // rezervasyon oluşturdu
        CANCEL_RESERVATION, // rezervasyonu geri aldı
        ADD_BARTER_ITEM, // takas ilanı ekledi
        LOCK_LOCKER_ESCROW, // akıllı dolabı takas için kilitledi
        NAVIGATE_SCREEN // ekran değiştirdi
    };

    struct UserAction { // yığının her kutusuna konulan 'ne yaptım' bilgisi
        ActionType type;
        int targetId;               // Rezervasyon ID veya Takas İlan ID. İşlemin yapıldığı kaydın numarasıdır. Geri alırken bu numarayla kayıt bulunur.
        string targetCode;     // Derslik/Dolap Kodu (Örn: "LIB-D12")
        string description;    // UI ve CLI'da görünecek kısa açıklama.

        UserAction() : type(ActionType::NAVIGATE_SCREEN), targetId(0), targetCode(""), description("") {} // parametresiz kurucu, güvenli başlangıç değeri.
        UserAction(ActionType t, int id, const string& code, const string& desc) // parametreli kurucu
            : type(t), targetId(id), targetCode(code), description(desc) {
        }
    };

#pragma region Yigin Sinifi
    template <typename T> // Yığın her tipten veri tutabilsin.
     

    class ActionStack {
    private: // bu elemanlara dısarıdan erisim kapalıdır.
        struct Node {
            T data;
            Node* next;
            Node(const T& val, Node* nxt = nullptr) : data(val), next(nxt) {} //constructor , son kutu nullptr
        };

        Node* topNode; // Yığının en üstteki kutusu. Bağlı liste olduğundan en üstün bilinmesi yeterlidir.
        int currentSize; // Yığında kaç eleman var?
        int lastOpSteps; // BigO ölçmek için işlem sayacı

    public:
        ActionStack() : topNode(nullptr), currentSize(0), lastOpSteps(0) {} // boş yığın oluşturuldu

        ~ActionStack() { // destructor : yığın temizlendi.
            clear();
        }

        // Kopyalama güvenliği
        ActionStack(const ActionStack& other) : topNode(nullptr), currentSize(0), lastOpSteps(0) {
            vector<T> temp; // gecici dizi
            Node* curr = other.topNode; // diger yığının tepesinden başlar
            while (curr) { // Sondan başa push edilir. Kopyalama yapıyoruz.
                temp.push_back(curr->data);
                curr = curr->next;
            }
            for (int i = static_cast<int>(temp.size()) - 1; i >= 0; --i) {
                push(temp[i]);
            }
        }

        ActionStack& operator=(const ActionStack& other) {
            if (this != &other) { // yığınlar zaten eşitse hiçbir şey yapma
                clear(); // mevcut kutuları sil
                vector<T> temp; // geçici dizi
                Node* curr = other.topNode; // diğer yığının tepesi
                while (curr) { // kopyala
                    temp.push_back(curr->data);
                    curr = curr->next;
                }
                for (int i = static_cast<int>(temp.size()) - 1; i >= 0; --i) {
                    push(temp[i]);
                }
            }
            return *this; //a = b = c; gibi zincir atama çalışsın diye *this döndürülür.
        }

        // O(1) Zaman Karmaşıklığı
        void push(const T& item) {
            lastOpSteps = 1;
            topNode = new Node(item, topNode);
            currentSize++;
        }

        // O(1) Zaman Karmaşıklığı
        T pop() {
            lastOpSteps = 1;
            if (isEmpty()) {
                throw runtime_error("Yigin bos: Geri alinacak islem yok!");
            }
            Node* temp = topNode;
            T val = temp->data;
            topNode = topNode->next;
            delete temp;
            currentSize--;
            return val;
        }

        // O(1) Zaman Karmaşıklığı
        const T& peek() const { // tepe değeri döndür
            if (isEmpty()) {
                throw runtime_error("Yigin bos!");
            }
            return topNode->data;
        }

        bool isEmpty() const { return topNode == nullptr; }
        int size() const { return currentSize; }
        int getLastOpSteps() const { return lastOpSteps; }

        size_t getMemoryUsageBytes() const {
            return sizeof(*this) + (static_cast<size_t>(currentSize) * sizeof(Node));
        }
        /*Yaklaşık bellek kullanımı = sınıfın kendisi + (eleman sayısı × bir kutunun
        boyutu). Uzay karmaşıklığı O(N) olduğunu ekranda göstermek için.*/

        void clear() { // tüm elemanları siler.
            lastOpSteps = 0;
            while (!isEmpty()) {
                Node* temp = topNode;
                topNode = topNode->next;
                delete temp;
                lastOpSteps++;
            }
            currentSize = 0;
        }

        // UI geçmiş listesini göstermek için yukarıdan aşağıya tüm elemanları döndürür
        vector<T> toVector() const { //Yığını tepeden dibe okuyup bir diziye koyar. Yığını değiştirmez (const)
            vector<T> result;
            Node* curr = topNode;
            while (curr) {
                result.push_back(curr->data);
                curr = curr->next;
            }
            return result;
        }/*WinForms arayüzünde kullanıcının son işlemlerini liste halinde gösterebilmek için yığını tepeden dibe okuyup vektöre çevirir.*/
    };
#pragma endregion
}