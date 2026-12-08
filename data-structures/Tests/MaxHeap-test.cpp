#include "MaxHeap.h"
#include <iostream>
#include <cstdlib>
#include <cmath>
using namespace std;

// Counts results without global variables
class TestResults
{
public:
    int passed;
    int failed;

    TestResults()
    {
        passed = 0;
        failed = 0;
    }

    void check(bool condition, const char *name)
    {
        if (condition)
        {
            passed++;
        }
        else
        {
            cout << "[FAIL] " << name << endl;
            failed++;
        }
    }
};

// Trusted reference sort (insertion sort, written independently of the heap)
void referenceSort(int A[], int n)
{
    for (int i = 1; i < n; i++)
    {
        int key = A[i];
        int j = i - 1;
        while (j >= 0 && A[j] > key)
        {
            A[j + 1] = A[j];
            j--;
        }
        A[j + 1] = key;
    }
}

bool sameArray(const int A[], const int B[], int n)
{
    for (int i = 0; i < n; i++)
    {
        if (A[i] != B[i])
        {
            return false;
        }
    }
    return true;
}

// Sorts with heapSort and compares against the reference
bool heapSortMatches(const int input[], int n)
{
    int *mine = new int[n + 1];
    int *expected = new int[n + 1];

    for (int i = 0; i < n; i++)
    {
        mine[i] = input[i];
        expected[i] = input[i];
    }

    MaxHeap heap;
    heap.setRecording(false);
    heap.heapSort(mine, n);
    referenceSort(expected, n);

    bool ok = sameArray(mine, expected, n) && heap.isSorted() && heap.getHeapSize() == 0;

    delete[] mine;
    delete[] expected;
    return ok;
}

void testIndexArithmetic(TestResults &t)
{
    cout << "=== Index arithmetic ===" << endl;
    t.check(MaxHeap::leftChild(0) == 1, "left(0) = 1");
    t.check(MaxHeap::rightChild(0) == 2, "right(0) = 2");
    t.check(MaxHeap::parent(1) == 0, "parent(1) = 0");
    t.check(MaxHeap::parent(2) == 0, "parent(2) = 0");
    t.check(MaxHeap::parent(5) == 2, "parent(5) = 2");
    t.check(MaxHeap::leftChild(3) == 7, "left(3) = 7");
}

void testBuild(TestResults &t)
{
    cout << "=== Build Max Heap ===" << endl;

    MaxHeap empty;
    empty.buildMaxHeap(NULL, 0);
    t.check(empty.isMaxHeap() && empty.getSize() == 0, "Build: empty array");

    int one[] = {42};
    MaxHeap single;
    single.buildMaxHeap(one, 1);
    t.check(single.isMaxHeap() && single.get(0) == 42, "Build: one element");

    int dups[] = {5, 5, 5, 1, 5, 1, 5};
    MaxHeap d;
    d.buildMaxHeap(dups, 7);
    t.check(d.isMaxHeap() && d.get(0) == 5, "Build: duplicates");

    int already[] = {9, 7, 8, 3, 5, 6, 4};
    MaxHeap a;
    a.buildMaxHeap(already, 7);
    t.check(a.isMaxHeap() && a.getSwaps() == 0, "Build: already a heap needs no swaps");

    int reverse[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    MaxHeap r;
    r.buildMaxHeap(reverse, 10);
    t.check(r.isMaxHeap() && r.get(0) == 10, "Build: ascending input");

    int example[] = {3, 9, 2, 7, 5};
    MaxHeap e;
    e.buildMaxHeap(example, 5);
    int expected[] = {9, 7, 2, 3, 5};
    bool exact = true;
    for (int i = 0; i < 5; i++)
    {
        if (e.get(i) != expected[i])
        {
            exact = false;
        }
    }
    t.check(exact, "Build: [3,9,2,7,5] -> [9,7,2,3,5]");

    srand(42);
    bool allRandomOk = true;
    for (int trial = 0; trial < 50; trial++)
    {
        int n = rand() % 200;
        int *arr = new int[n + 1];
        for (int i = 0; i < n; i++)
        {
            arr[i] = rand() % 1000 - 500;
        }
        MaxHeap h;
        h.setRecording(false);
        h.buildMaxHeap(arr, n);
        if (!h.isMaxHeap() || !h.isValidState())
        {
            allRandomOk = false;
        }
        delete[] arr;
    }
    t.check(allRandomOk, "Build: 50 random arrays");
}

void testInsertAndExtract(TestResults &t)
{
    cout << "=== Insert and extract ===" << endl;

    MaxHeap h;
    int values[] = {15, 3, 22, 8, 22, -4, 10};
    bool heapAfterEachInsert = true;
    for (int i = 0; i < 7; i++)
    {
        h.insert(values[i]);
        if (!h.isMaxHeap())
        {
            heapAfterEachInsert = false;
        }
    }
    t.check(heapAfterEachInsert, "Insert: heap property after every insert");
    t.check(h.getHeapSize() == 7, "Insert: heap size is 7");

    int top = 0;
    t.check(h.peekMax(top) && top == 22, "Peek: max is 22");

    int expectedOrder[] = {22, 22, 15, 10, 8, 3, -4};
    bool orderOk = true;
    bool validAfterEach = true;
    for (int i = 0; i < 7; i++)
    {
        int v = 0;
        if (!h.extractMax(v) || v != expectedOrder[i])
        {
            orderOk = false;
        }
        if (!h.isValidState())
        {
            validAfterEach = false;
        }
    }
    t.check(orderOk, "Extract: values come out largest first");
    t.check(validAfterEach, "Extract: heap + sorted region valid after each extraction");

    int dummy = 0;
    t.check(!h.extractMax(dummy), "Extract: empty heap returns false");
    t.check(h.isSorted(), "Extract: array is ascending once heap is empty");
    t.check(!h.insert(5), "Insert: refused while a sorted region exists");

    MaxHeap fresh;
    t.check(!fresh.peekMax(dummy), "Peek: empty heap returns false");
}

void testHeapify(TestResults &t)
{
    cout << "=== Heapify ===" << endl;

    // Valid heap with a disturbed root (level 4.2 style)
    int disturbed[] = {1, 9, 8, 7, 6, 5, 4};
    MaxHeap h;
    h.loadArray(disturbed, 7);
    t.check(!h.isMaxHeap(), "Heapify: disturbed heap is invalid");
    t.check(h.hasViolationAt(1) && h.hasViolationAt(2), "Heapify: violations shown at children of root");
    h.heapify();
    t.check(h.isMaxHeap() && h.get(0) == 9, "Heapify: root sifted down, heap restored");

    // Bad value at a leaf -> siftUp
    int leaf[] = {9, 7, 8, 3, 5, 6, 20};
    MaxHeap u;
    u.loadArray(leaf, 7);
    u.siftUp(6);
    t.check(u.isMaxHeap() && u.get(0) == 20, "SiftUp: leaf value rises to root");
}

void testHeapSort(TestResults &t)
{
    cout << "=== Heap Sort ===" << endl;

    t.check(heapSortMatches(NULL, 0), "Sort: empty");

    int single[] = {7};
    t.check(heapSortMatches(single, 1), "Sort: singleton");

    int dups[] = {4, 1, 4, 4, 2, 1, 4, 2};
    t.check(heapSortMatches(dups, 8), "Sort: duplicates");

    int negatives[] = {-3, 10, -50, 0, 7, -1};
    t.check(heapSortMatches(negatives, 6), "Sort: negative numbers");

    int sorted[] = {1, 2, 3, 4, 5, 6, 7, 8};
    t.check(heapSortMatches(sorted, 8), "Sort: already sorted");

    int reverse[] = {8, 7, 6, 5, 4, 3, 2, 1};
    t.check(heapSortMatches(reverse, 8), "Sort: reverse sorted");

    srand(7);
    bool randomOk = true;
    for (int trial = 0; trial < 100; trial++)
    {
        int n = rand() % 300;
        int *arr = new int[n + 1];
        for (int i = 0; i < n; i++)
        {
            arr[i] = rand() % 100 - 50; // small range = many duplicates
        }
        if (!heapSortMatches(arr, n))
        {
            randomOk = false;
        }
        delete[] arr;
    }
    t.check(randomOk, "Sort: 100 random arrays");
}

void testPlayerMoves(TestResults &t)
{
    cout << "=== Player moves ===" << endl;

    int arr[] = {3, 9, 2, 7, 5};
    MaxHeap h;
    h.loadArray(arr, 5);

    t.check(!h.playerSwap(0, 2), "Player: swapping with the smaller child is invalid");
    t.check(!h.playerSwap(0, 3), "Player: swapping non parent-child pair is invalid");
    t.check(!h.playerSwap(3, 4), "Player: swapping siblings is invalid");
    t.check(!h.playerSwap(0, 0), "Player: swapping a cell with itself is invalid");
    t.check(!h.playerExtract(), "Player: extracting from an invalid heap is invalid");

    t.check(h.playerSwap(1, 0), "Player: swap root with bigger child (either order)");
    t.check(h.playerSwap(1, 3), "Player: continue sift-down");
    t.check(h.isMaxHeap(), "Player: heap is now valid");

    t.check(h.playerExtract(), "Player: extract on valid heap");
    t.check(h.getHeapSize() == 4 && h.get(4) == 9, "Player: 9 moved to sorted region");
    t.check(!h.playerSwap(0, 4), "Player: cannot swap into the sorted region");
}

void testEvents(TestResults &t)
{
    cout << "=== Events ===" << endl;

    int arr[] = {3, 9, 2, 7, 5};
    MaxHeap h;
    h.buildMaxHeap(arr, 5);

    const EventLog &log = h.getLog();
    t.check(log.size() > 0, "Events: build records events");
    t.check(log.get(0).type == GameEvent::HEAP_BUILD, "Events: first event is HEAP_BUILD");

    int swapEvents = 0;
    for (int i = 0; i < log.size(); i++)
    {
        if (log.get(i).type == GameEvent::HEAP_SWAP)
        {
            swapEvents++;
        }
    }
    t.check(swapEvents == h.getSwaps(), "Events: one HEAP_SWAP per swap");

    h.clearLog();
    h.heapSort();
    const GameEvent &last = h.getLog().get(h.getLog().size() - 1);
    t.check(last.type == GameEvent::DONE, "Events: heap sort ends with DONE");

    MaxHeap quiet;
    quiet.setRecording(false);
    quiet.heapSort(arr, 5);
    t.check(quiet.getLog().size() == 0, "Events: recording off records nothing");
}

void testComplexity(TestResults &t)
{
    cout << "=== Complexity checks ===" << endl;

    int n = 10000;
    int *arr = new int[n];
    srand(99);
    for (int i = 0; i < n; i++)
    {
        arr[i] = rand();
    }

    MaxHeap h;
    h.setRecording(false);
    h.buildMaxHeap(arr, n);
    cout << "  build n=10000: " << h.getComparisons() << " comparisons" << endl;
    t.check(h.getComparisons() <= 2LL * n, "Build is O(n): comparisons <= 2n");

    h.resetStats();
    h.heapSort(arr, n);
    double bound = 2.0 * n * log2((double)n);
    cout << "  heap sort n=10000: " << h.getComparisons() << " comparisons, " << h.getSwaps() << " swaps" << endl;
    t.check(h.getComparisons() <= bound, "Heap sort is O(n log n): comparisons <= 2n log2 n");

    delete[] arr;
}

int main()
{
    TestResults t;

    testIndexArithmetic(t);
    testBuild(t);
    testInsertAndExtract(t);
    testHeapify(t);
    testHeapSort(t);
    testPlayerMoves(t);
    testEvents(t);
    testComplexity(t);

    cout << endl
         << "Passed: " << t.passed << endl;
    cout << "Failed: " << t.failed << endl;

    return 0;
}
