#pragma once
#include <string>
#include <vector>
#include "HashTable.h"   // kendi hash tablomuz (unordered_map yerine)
#include "User.h"
#include "FacilityNode.h"
#include "Reservation.h"
#include "BarterItem.h"
#include "AVLTree.h"
#include "Trie.h"
#include "CampusGraph.h"
#include "BarterGraph.h"
#include "ActionStack.h"
#include "WaitlistQueue.h"
#include "SortSearchEngine.h"
#include "SensoryFilter.h"
#include "GhostBusterEngine.h"
#include "LockerEscrowManager.h"
#include "ComplexityProfiler.h"
#include "FileManager.h"

using namespace std;

namespace SmartCampus {

    class CLIMenu {
    private:
        HashTable<string, User> users;
        CampusGraph campusGraph;
        AVLTree<int, Reservation> reservationTree;
        Trie searchTrie;
        BarterGraph barterGraph;
        ActionStack<UserAction> undoStack;
        HashTable<string, WaitlistQueue<WaitlistEntry>> waitlists;

        GhostBusterEngine ghostBuster;
        LockerEscrowManager escrowManager;
        ComplexityProfiler profiler;

        int nextReservationId = 1004;
        int nextBarterItemId = 5;

        void loadAllData();
        void saveAllData();
        void rebuildTrieIndex();

        // Menü İşlemleri
        void handleSensorySearch();
        void handleCreateReservation();
        void handleGhostBusterDemo();
        void handleCampusNavigation();
        void handleBarterCycleAndLocker();
        void handleBenchmarkArena();
        void handleShowBigOTable();

        void handleUndoLastAction();
        void handleAutocompleteSearch();

        // Yeni algoritmalar
        void handleAStarComparison();      // Dijkstra ve A* yan yana
        void handleExamWeekPriority();     // Max-Heap ile sinav haftasi onceligi
        void handlePeakRuleCheck();        // Guven puani / yogun saat kurali
        void handleCapacitySearch();       // MergeSort + lowerBound (Binary Search)
        void handleUnitTests();            // Tum cekirdek birim testleri

    public:
        CLIMenu();
        void run();
    };

}