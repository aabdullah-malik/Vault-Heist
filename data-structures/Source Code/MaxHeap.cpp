#include "MaxHeap.h"

// ---------------- Constructor and destructor ----------------

MaxHeap::MaxHeap()
{
	capacity = 16;
	data = new int[capacity];
	size = 0;
	heapSize = 0;

	comparisons = 0;
	swaps = 0;
	recording = true;
}

MaxHeap::~MaxHeap()
{
	delete[] data;
}

// ---------------- Private helpers ----------------

void MaxHeap::grow()
{
	int newCapacity = capacity * 2;
	int* bigger = new int[newCapacity];

	for (int i = 0; i < size; i++)
	{
		bigger[i] = data[i];
	}

	delete[] data;
	data = bigger;
	capacity = newCapacity;
}

void MaxHeap::record(int type, int a, int b, int c, int d, int e)
{
	if (recording)
	{
		log.add(type, a, b, c, d, e);
	}
}

bool MaxHeap::isGreater(int i, int j)
{
	comparisons++;
	record(GameEvent::HEAP_COMPARE, i, j);

	return data[i] > data[j];
}

void MaxHeap::swapAt(int i, int j, int reason)
{
	if (i == j)
	{
		return;
	}

	// Old values are stored so the swap can be undone later
	record(GameEvent::HEAP_SWAP, i, j, data[i], data[j], reason);

	int temp = data[i];
	data[i] = data[j];
	data[j] = temp;

	swaps++;
}

// ---------------- Index arithmetic ----------------

int MaxHeap::parent(int i)
{
	return (i - 1) / 2;
}

int MaxHeap::leftChild(int i)
{
	return 2 * i + 1;
}

int MaxHeap::rightChild(int i)
{
	return 2 * i + 2;
}

// ---------------- Loading ----------------

void MaxHeap::loadArray(const int A[], int n)
{
	clear();

	while (capacity < n)
	{
		grow();
	}

	for (int i = 0; i < n; i++)
	{
		data[i] = A[i];
	}

	size = n;
	heapSize = n;
}

void MaxHeap::clear()
{
	size = 0;
	heapSize = 0;
}

// ---------------- Core operations ----------------

// Moves data[i] down until it is >= both children.
// Only indices < limit are part of the heap.
void MaxHeap::siftDown(int i, int limit)
{
	while (true)
	{
		int largest = i;
		int left = leftChild(i);
		int right = rightChild(i);

		if (left < limit && isGreater(left, largest))
		{
			largest = left;
		}
		if (right < limit && isGreater(right, largest))
		{
			largest = right;
		}

		if (largest == i)
		{
			return;  // heap property holds here
		}

		swapAt(i, largest, REASON_SIFT_DOWN);
		i = largest;
	}
}

// Moves data[i] up while it is bigger than its parent
void MaxHeap::siftUp(int i)
{
	while (i > 0 && isGreater(i, parent(i)))
	{
		swapAt(i, parent(i), REASON_SIFT_UP);
		i = parent(i);
	}
}

// Bottom-up construction: leaves are already heaps, so start
// from the last parent (size/2 - 1) and sift each one down.
void MaxHeap::buildMaxHeap()
{
	heapSize = size;
	record(GameEvent::HEAP_BUILD, size);

	for (int i = size / 2 - 1; i >= 0; i--)
	{
		record(GameEvent::HEAPIFY_START, i, heapSize);
		siftDown(i, heapSize);
		record(GameEvent::HEAPIFY_DONE, i, heapSize);
	}
}

void MaxHeap::buildMaxHeap(const int A[], int n)
{
	loadArray(A, n);
	buildMaxHeap();
}

void MaxHeap::heapify()
{
	record(GameEvent::HEAPIFY_START, 0, heapSize);
	siftDown(0, heapSize);
	record(GameEvent::HEAPIFY_DONE, 0, heapSize);
}

// Swaps the root with the last active element, shrinks the heap,
// then restores the heap. The extracted value stays in the array
// as the first cell of the sorted region.
bool MaxHeap::extractMax(int& value)
{
	if (heapSize == 0)
	{
		return false;
	}

	value = data[0];
	record(GameEvent::EXTRACT_MAX, value, 0, heapSize);

	int last = heapSize - 1;
	swapAt(0, last, REASON_EXTRACT);

	heapSize--;
	record(GameEvent::HEAP_SIZE_CHANGE, heapSize + 1, heapSize);
	record(GameEvent::MARK_SORTED, last, value);

	heapify();
	return true;
}

bool MaxHeap::insert(int value)
{
	// Inserting while a sorted region exists would overwrite it
	if (heapSize != size)
	{
		return false;
	}

	if (size == capacity)
	{
		grow();
	}

	data[size] = value;
	size++;
	heapSize++;

	record(GameEvent::HEAP_INSERT, size - 1, value);
	record(GameEvent::HEAP_SIZE_CHANGE, heapSize - 1, heapSize);

	siftUp(size - 1);
	return true;
}

bool MaxHeap::peekMax(int& value) const
{
	if (heapSize == 0)
	{
		return false;
	}

	value = data[0];
	return true;
}

// Build once (O(n)), then n extractions (O(log n) each) = O(n log n)
void MaxHeap::heapSort()
{
	buildMaxHeap();

	int value = 0;
	while (heapSize > 0)
	{
		extractMax(value);
	}

	record(GameEvent::HEAP_SORT_COMPLETE, size);
	record(GameEvent::DONE);
}

void MaxHeap::heapSort(int A[], int n)
{
	loadArray(A, n);
	heapSort();

	for (int i = 0; i < n; i++)
	{
		A[i] = data[i];
	}
}

// ---------------- Checks ----------------

bool MaxHeap::isMaxHeap() const
{
	for (int i = 1; i < heapSize; i++)
	{
		if (data[i] > data[parent(i)])
		{
			return false;
		}
	}
	return true;
}

bool MaxHeap::isSorted() const
{
	for (int i = 1; i < size; i++)
	{
		if (data[i - 1] > data[i])
		{
			return false;
		}
	}
	return true;
}

bool MaxHeap::isValidState() const
{
	if (heapSize < 0 || heapSize > size || size > capacity)
	{
		return false;
	}

	if (!isMaxHeap())
	{
		return false;
	}

	// Sorted region must be ascending
	for (int i = heapSize + 1; i < size; i++)
	{
		if (data[i - 1] > data[i])
		{
			return false;
		}
	}

	// Biggest heap element (the root) must not exceed the smallest sorted element
	if (heapSize > 0 && heapSize < size && data[0] > data[heapSize])
	{
		return false;
	}

	return true;
}

bool MaxHeap::hasViolationAt(int i) const
{
	if (i <= 0 || i >= heapSize)
	{
		return false;
	}
	return data[i] > data[parent(i)];
}

// ---------------- Player moves ----------------

// A valid swap is one real sift-down step:
//   - both indices are in the active heap
//   - one is the parent of the other
//   - the child is bigger than the parent
//   - the child is the BIGGER of the two children
//     (swapping with the smaller child just creates a new violation)
bool MaxHeap::playerSwap(int i, int j)
{
	bool inHeap = i >= 0 && j >= 0 && i < heapSize && j < heapSize && i != j;

	if (inHeap)
	{
		int p = i;
		int c = j;

		if (parent(i) == j && i != 0)
		{
			p = j;
			c = i;
		}

		if (parent(c) == p && c != 0 && data[c] > data[p])
		{
			int sibling = (c == leftChild(p)) ? rightChild(p) : leftChild(p);

			if (sibling >= heapSize || data[c] >= data[sibling])
			{
				swapAt(p, c, REASON_PLAYER);
				return true;
			}
		}
	}

	record(GameEvent::INVALID_ACTION, i, j);
	return false;
}

// Valid only when the heap is correct: swap root with last active
// element and shrink. The player then repairs the heap with swaps.
bool MaxHeap::playerExtract()
{
	if (heapSize == 0 || !isMaxHeap())
	{
		record(GameEvent::INVALID_ACTION, 0, heapSize - 1);
		return false;
	}

	int value = data[0];
	int last = heapSize - 1;

	record(GameEvent::EXTRACT_MAX, value, 0, heapSize);
	swapAt(0, last, REASON_EXTRACT);

	heapSize--;
	record(GameEvent::HEAP_SIZE_CHANGE, heapSize + 1, heapSize);
	record(GameEvent::MARK_SORTED, last, value);

	if (heapSize == 0)
	{
		record(GameEvent::HEAP_SORT_COMPLETE, size);
	}
	return true;
}

// ---------------- Getters ----------------

int MaxHeap::get(int i) const
{
	return data[i];
}

int MaxHeap::getSize() const
{
	return size;
}

int MaxHeap::getHeapSize() const
{
	return heapSize;
}

bool MaxHeap::isEmpty() const
{
	return heapSize == 0;
}

// ---------------- Statistics ----------------

long long MaxHeap::getComparisons() const
{
	return comparisons;
}

long long MaxHeap::getSwaps() const
{
	return swaps;
}

void MaxHeap::resetStats()
{
	comparisons = 0;
	swaps = 0;
}

// ---------------- Events ----------------

void MaxHeap::setRecording(bool on)
{
	recording = on;
}

bool MaxHeap::isRecording() const
{
	return recording;
}

const EventLog& MaxHeap::getLog() const
{
	return log;
}

void MaxHeap::clearLog()
{
	log.clear();
}
