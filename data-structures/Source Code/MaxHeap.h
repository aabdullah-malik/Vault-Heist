#pragma once
#include "EventLog.h"

// Array-based Max Heap (zero-based)
//   parent(i) = (i - 1) / 2
//   left(i)   = 2i + 1
//   right(i)  = 2i + 2
//
// The array has two regions:
//   data[0 .. heapSize-1]     -> active heap
//   data[heapSize .. size-1]  -> sorted region (extracted maxima)
class MaxHeap
{
private:
	int* data;
	int capacity;
	int size;      // total elements in the array (heap + sorted region)
	int heapSize;  // elements still in the active heap

	long long comparisons;
	long long swaps;

	bool recording;  // false = no events (used for benchmarks)
	EventLog log;

	void grow();
	void record(int type, int a = 0, int b = 0, int c = 0, int d = 0, int e = 0);
	bool isGreater(int i, int j);            // data[i] > data[j], counts a comparison
	void swapAt(int i, int j, int reason);   // swaps two cells, counts a swap

public:
	// Why a swap happened (stored in HEAP_SWAP event field e)
	static const int REASON_SIFT_DOWN = 1;
	static const int REASON_SIFT_UP = 2;
	static const int REASON_EXTRACT = 3;
	static const int REASON_PLAYER = 4;

	MaxHeap();
	~MaxHeap();

	// Index arithmetic
	static int parent(int i);
	static int leftChild(int i);
	static int rightChild(int i);

	// Loading (copies the array as-is, no heap ordering yet)
	void loadArray(const int A[], int n);
	void clear();

	// Core operations
	void buildMaxHeap();                       // bottom-up, O(n)
	void buildMaxHeap(const int A[], int n);   // load + build
	void siftDown(int i, int limit);           // O(log n)
	void siftUp(int i);                        // O(log n)
	void heapify();                            // siftDown from the root on the active heap
	bool extractMax(int& value);               // false if the heap is empty
	bool insert(int value);                    // false if a sorted region exists
	bool peekMax(int& value) const;
	void heapSort();                           // sorts the loaded array ascending, O(n log n)
	void heapSort(int A[], int n);             // sorts A in place

	// Checks (used by the Validator, win conditions and tests)
	bool isMaxHeap() const;       // every parent >= its existing children (active region)
	bool isSorted() const;        // whole array ascending
	bool isValidState() const;    // heap valid + sorted region consistent
	bool hasViolationAt(int i) const;  // true if data[i] is bigger than its parent (GUI shows red)

	// Player moves for Act 4 levels (return false = invalid move -> +1 alarm)
	bool playerSwap(int i, int j);
	bool playerExtract();

	// Getters
	int get(int i) const;
	int getSize() const;
	int getHeapSize() const;
	bool isEmpty() const;

	// Statistics (benchmarks, alarm meter)
	long long getComparisons() const;
	long long getSwaps() const;
	void resetStats();

	// Events
	void setRecording(bool on);
	bool isRecording() const;
	const EventLog& getLog() const;
	void clearLog();
};
