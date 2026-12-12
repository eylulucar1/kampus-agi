#pragma once
#include <vector>
#include <string>
#include <chrono> // kaç mikrosaniye sürdü?

using namespace std;

namespace SmartCampus {

    struct AlgorithmMetrics { // Big O değerini kaydeder.
        string algorithmName;
        int dataSize;
        long long comparisons; // algoritma kaç karşılaştırma yaptı?
        long long swapsOrCopies; // algoritma kaç yer değiştirme yaptı?
        double elapsedMicroseconds;
        size_t auxiliaryMemoryBytes;
        string timeComplexityBigO;
        string spaceComplexityBigO;

        AlgorithmMetrics()
            : algorithmName(""), dataSize(0), comparisons(0), swapsOrCopies(0),
            elapsedMicroseconds(0.0), auxiliaryMemoryBytes(0),
            timeComplexityBigO(""), spaceComplexityBigO("") {
        }
    };

    class SortSearchEngine {
    private:
        // Iki elemanin yerini degistir
        template <typename T>
        static void swapValues(T& a, T& b) {
            T temp = a;
            a = b;
            b = temp;
        }

        // --- HEAPSORT YARDIMCISI ---
        // i. elemani, cocuklarindan kucuk oldugu surece asagi indirir (MAX-heap: en buyuk ustte)
        // n: heap'in su anki boyu (dizinin sonu siralanmis kisim olarak ayrilir)
        template <typename T, typename Compare>
        static void siftDown(vector<T>& arr, int i, int n, Compare comp,
            long long& comparisons, long long& swaps) {
            while (true) {
                int largest = i;
                int left = 2 * i + 1;
                int right = 2 * i + 2;
                if (left < n) {
                    comparisons++;
                    if (comp(arr[largest], arr[left])) largest = left;
                }
                if (right < n) {
                    comparisons++;
                    if (comp(arr[largest], arr[right])) largest = right;
                }
                if (largest == i) break;
                swapValues(arr[i], arr[largest]);
                swaps++;
                i = largest;
            }
        }

    // Hızlı Sıralama
        // --- QUICKSORT YARDIMCILARI ---
        template <typename T, typename Compare>
        /*Üstteki template... kısmının kullanılma sebebi dosyayı esnek yapmaktır. 
        Böylece aynı quickSort fonksiyonunu hem masaları desibel seviyesine göre, 
        hem doluluk oranına göre, hem de rezervasyonları ID'sine göre sıralamak için tek satır kural vererek tekrar tekrar kullanabiliyoruz.*/
        static int partition(vector<T>& arr, int low, int high, Compare comp,
            long long& comparisons, long long& swaps) {
            // Ortanca elemanı pivot seçerek sıralı dizilerde O(N^2) tuzağını önler
            int mid = low + (high - low) / 2;
            swapValues(arr[mid], arr[high]);
            swaps++;

            T pivot = arr[high];
            int i = low - 1;

            for (int j = low; j < high; ++j) {
                comparisons++;
                if (comp(arr[j], pivot)) {
                    i++;
                    swapValues(arr[i], arr[j]);
                    swaps++;
                }
            }
            swapValues(arr[i + 1], arr[high]);
            swaps++;
            return i + 1;
        }

        // 3 yollu bolme (Dijkstra'nin Hollanda bayragi):
        //   [low..lt-1] < pivot | [lt..gt] == pivot | [gt+1..high] > pivot
        // Esit anahtarlar (ayni kapasite, ayni puan) tek geciste ortaya toplanir,
        // boylece "hepsi ayni" verisinde O(n^2) yerine O(n) calisir.
        // Kucuk parcaya ozyineleme, buyuk parcaya dongu: yigin derinligi O(log n).
        template <typename T, typename Compare>
        static void quickSortRecursive(vector<T>& arr, int low, int high, Compare comp,
            long long& comparisons, long long& swaps) {
            while (low < high) {
                T pivot = arr[low + (high - low) / 2];
                int lt = low, i = low, gt = high;
                while (i <= gt) {
                    comparisons++;
                    if (comp(arr[i], pivot)) {
                        swapValues(arr[lt], arr[i]);
                        swaps++;
                        lt++;
                        i++;
                    }
                    else {
                        comparisons++;
                        if (comp(pivot, arr[i])) {
                            swapValues(arr[i], arr[gt]);
                            swaps++;
                            gt--;
                        }
                        else {
                            i++;
                        }
                    }
                }
                if (lt - low < high - gt) {
                    quickSortRecursive(arr, low, lt - 1, comp, comparisons, swaps);
                    low = gt + 1;
                }
                else {
                    quickSortRecursive(arr, gt + 1, high, comp, comparisons, swaps);
                    high = lt - 1;
                }
            }
        }
        // Birleştirmeli Sıralama
        // --- MERGESORT YARDIMCILARI ---
        template <typename T, typename Compare>
        static void merge(vector<T>& arr, int left, int mid, int right, Compare comp,
            long long& comparisons, long long& copies) {
            int n1 = mid - left + 1;
            int n2 = right - mid;

            vector<T> L(n1);
            vector<T> R(n2);

            for (int i = 0; i < n1; ++i) { L[i] = arr[left + i]; copies++; }
            for (int j = 0; j < n2; ++j) { R[j] = arr[mid + 1 + j]; copies++; }

            int i = 0, j = 0, k = left;
            while (i < n1 && j < n2) {
                comparisons++;
                // Kararlilik (stable): esitlikte SOL taraftaki eleman once gelir
                if (!comp(R[j], L[i])) {
                    arr[k++] = L[i++];
                }
                else {
                    arr[k++] = R[j++];
                }
                copies++;
            }

            while (i < n1) { arr[k++] = L[i++]; copies++; }
            while (j < n2) { arr[k++] = R[j++]; copies++; }
        }

        template <typename T, typename Compare>
        static void mergeSortRecursive(vector<T>& arr, int left, int right, Compare comp,
            long long& comparisons, long long& copies) {
            if (left < right) {
                int mid = left + (right - left) / 2;
                mergeSortRecursive(arr, left, mid, comp, comparisons, copies);
                mergeSortRecursive(arr, mid + 1, right, comp, comparisons, copies);
                merge(arr, left, mid, right, comp, comparisons, copies);
            }
        }

    public:
        // QUICKSORT: O(N log N) Ortalama Zaman, O(log N) Uzay
        template <typename T, typename Compare>
        static AlgorithmMetrics quickSort(vector<T>& arr, Compare comp) {
            AlgorithmMetrics metrics;
            metrics.algorithmName = "QuickSort (3 yollu, ortanca pivot)";
            metrics.dataSize = static_cast<int>(arr.size());
            metrics.timeComplexityBigO = "O(N log N)";
            metrics.spaceComplexityBigO = "O(log N)";
            metrics.auxiliaryMemoryBytes = sizeof(T) * 16; 

            auto start = chrono::high_resolution_clock::now();
            if (!arr.empty()) {
                quickSortRecursive(arr, 0, static_cast<int>(arr.size()) - 1, comp,
                    metrics.comparisons, metrics.swapsOrCopies);
            }
            auto end = chrono::high_resolution_clock::now();
            metrics.elapsedMicroseconds = chrono::duration<double, micro>(end - start).count();
            return metrics;
        }

        // O(N log N) Kesin Zaman, O(N) Uzay (Kararlı / Stable Sıralama)
        template <typename T, typename Compare>
        static AlgorithmMetrics mergeSort(vector<T>& arr, Compare comp) {
            AlgorithmMetrics metrics;
            metrics.algorithmName = "MergeSort (Kararli / Stable)";
            metrics.dataSize = static_cast<int>(arr.size());
            metrics.timeComplexityBigO = "O(N log N)";
            metrics.spaceComplexityBigO = "O(N)";
            metrics.auxiliaryMemoryBytes = arr.size() * sizeof(T);

            auto start = chrono::high_resolution_clock::now();
            if (!arr.empty()) {
                mergeSortRecursive(arr, 0, static_cast<int>(arr.size()) - 1, comp,
                    metrics.comparisons, metrics.swapsOrCopies);
            }
            auto end = chrono::high_resolution_clock::now();
            metrics.elapsedMicroseconds = chrono::duration<double, micro>(end - start).count();
            return metrics;
        }

        // HEAPSORT: O(N log N) Her Durumda Zaman, O(1) Ek Uzay (yerinde, kararli degil)
        // 1) Diziyi MAX-heap'e cevir (en buyuk eleman arr[0]'a gelir)
        // 2) arr[0]'i sona at, heap'i 1 kucult, kalan kismi tekrar duzelt; N kez tekrarla
        template <typename T, typename Compare>
        static AlgorithmMetrics heapSort(vector<T>& arr, Compare comp) {
            AlgorithmMetrics metrics;
            metrics.algorithmName = "HeapSort (yerinde)";
            metrics.dataSize = static_cast<int>(arr.size());
            metrics.timeComplexityBigO = "O(N log N)";
            metrics.spaceComplexityBigO = "O(1)";
            metrics.auxiliaryMemoryBytes = sizeof(T);

            auto start = chrono::high_resolution_clock::now();
            int n = static_cast<int>(arr.size());
            // 1) Heap kur: son ebeveynden koke dogru her dugumu asagi indir
            for (int i = n / 2 - 1; i >= 0; i--)
                siftDown(arr, i, n, comp, metrics.comparisons, metrics.swapsOrCopies);
            // 2) En buyugu sona tasi, heap'i kucult
            for (int end = n - 1; end > 0; end--) {
                swapValues(arr[0], arr[end]);
                metrics.swapsOrCopies++;
                siftDown(arr, 0, end, comp, metrics.comparisons, metrics.swapsOrCopies);
            }
            auto stop = chrono::high_resolution_clock::now();
            metrics.elapsedMicroseconds = chrono::duration<double, micro>(stop - start).count();
            return metrics;
        }

        // LOWER BOUND: siralı dizide anahtari >= hedef olan ILK elemanin indeksi (yoksa -1)
        // Ornek: kapasiteye gore sirali odalarda "en az 6 kisilik ilk oda". O(log N) zaman, O(1) uzay
        template <typename T, typename Key, typename KeyExtractor>
        static int lowerBound(const vector<T>& sortedArr, const Key& targetKey,
            KeyExtractor getKey, AlgorithmMetrics& outMetrics) {
            outMetrics.algorithmName = "Lower Bound (Ikili Arama)";
            outMetrics.dataSize = static_cast<int>(sortedArr.size());
            outMetrics.comparisons = 0;
            outMetrics.swapsOrCopies = 0;
            outMetrics.timeComplexityBigO = "O(log N)";
            outMetrics.spaceComplexityBigO = "O(1)";
            outMetrics.auxiliaryMemoryBytes = sizeof(int) * 3;

            auto start = chrono::high_resolution_clock::now();
            int left = 0;
            int right = static_cast<int>(sortedArr.size());
            while (left < right) {
                outMetrics.comparisons++;
                int mid = left + (right - left) / 2;
                if (getKey(sortedArr[mid]) < targetKey) left = mid + 1;
                else right = mid;
            }
            auto end = chrono::high_resolution_clock::now();
            outMetrics.elapsedMicroseconds = chrono::duration<double, micro>(end - start).count();
            return (left < static_cast<int>(sortedArr.size())) ? left : -1;
        }

        // BINARY SEARCH (İKİLİ ARAMA): Sıralı dizide O(log N) Zaman, O(1) Uzay
        template <typename T, typename Key, typename KeyExtractor>
        static int binarySearch(const vector<T>& sortedArr, const Key& targetKey,
            KeyExtractor getKey, AlgorithmMetrics& outMetrics) {
            outMetrics.algorithmName = "Binary Search (Ikili Arama)";
            outMetrics.dataSize = static_cast<int>(sortedArr.size());
            outMetrics.comparisons = 0;
            outMetrics.swapsOrCopies = 0;
            outMetrics.timeComplexityBigO = "O(log N)";
            outMetrics.spaceComplexityBigO = "O(1)";
            outMetrics.auxiliaryMemoryBytes = sizeof(int) * 3;

            auto start = chrono::high_resolution_clock::now();

            int left = 0;
            int right = static_cast<int>(sortedArr.size()) - 1;
            int foundIndex = -1;

            while (left <= right) {
                outMetrics.comparisons++;
                int mid = left + (right - left) / 2;
                Key midKey = getKey(sortedArr[mid]);

                if (midKey == targetKey) {
                    foundIndex = mid;
                    break;
                }
                else if (midKey < targetKey) {
                    left = mid + 1;
                }
                else {
                    right = mid - 1;
                }
            }

            auto end = chrono::high_resolution_clock::now();
            outMetrics.elapsedMicroseconds = chrono::duration<double, micro>(end - start).count();
            return foundIndex;
        }
    };

}