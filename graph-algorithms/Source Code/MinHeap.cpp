#include "MinHeap.h"

void MinHeap::swapNodes(int i, int j)
{
	HeapNode temp = heap[i];
	heap[i] = heap[j];
	heap[j] = temp;

	position[heap[i].vertexId] = i;
	position[heap[j].vertexId] = j;
}

void MinHeap::heapifyUp(int index)
{
	while (index > 0)
	{
		int parentIdx = (index - 1) / 2;

		if (heap[parentIdx].key <= heap[index].key)
		{
			break;
		}

		swapNodes(parentIdx, index);

		index = parentIdx;
	}
}

void MinHeap::heapifyDown(int index)
{
	while (true)
	{
		int left = 2 * index + 1;
		int right = 2 * index + 2;
		int smallest = index;

		if (left < size && heap[left].key < heap[smallest].key)
		{
			smallest = left;
		}

		if (right < size && heap[right].key < heap[smallest].key)
		{
			smallest = right;
		}

		if (smallest == index)
		{
			break;
		}

		swapNodes(index, smallest);

		index = smallest;
	}
}

MinHeap::MinHeap()
{
	size = 0;

	for (int i = 0; i < MAX_SIZE; i++)
	{
		position[i] = -1;
	}
}

bool MinHeap::insert(int vertexId, int key)
{
	if (isFull() || vertexId < 0 || vertexId >= MAX_SIZE || contains(vertexId))
	{
		return false;
	}

	heap[size].vertexId = vertexId;
	heap[size].key = key;

	position[vertexId] = size;

	size++;

	heapifyUp(size - 1);

	return true;
}

HeapNode MinHeap::extractMin()
{
	if (isEmpty())
	{
		return { -1, 0 };
	}

	HeapNode remove = heap[0];

	heap[0] = heap[size - 1];

	size--;

	position[remove.vertexId] = -1;

	if (size > 0)
	{
		position[heap[0].vertexId] = 0;

		heapifyDown(0);
	}

	return remove;
}

HeapNode MinHeap::getMin() const
{
	if (isEmpty())
	{
		return { -1, 0 };
	}

	return heap[0];
}

bool MinHeap::decreaseKey(int vertexId, int newKey)
{
	if (!contains(vertexId))
	{
		return false;
	}

	int index = position[vertexId];

	if (newKey > heap[index].key)
	{
		return false;
	}

	heap[index].key = newKey;

	heapifyUp(index);

	return true;
}

bool MinHeap::contains(int vertexId) const
{
	if (vertexId < 0 || vertexId >= MAX_SIZE)
	{
		return false;
	}

	return position[vertexId] != -1;
}

bool MinHeap::isEmpty() const
{
	return size == 0;
}

bool MinHeap::isFull() const
{
	return size == MAX_SIZE;
}

int MinHeap::getSize() const
{
	return size;
}

void MinHeap::clear()
{
	for (int i = 0; i < MAX_SIZE; i++)
	{
		position[i] = -1;
	}

	size = 0;
}