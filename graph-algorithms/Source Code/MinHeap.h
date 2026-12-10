#pragma once

struct HeapNode
{
	int vertexId;
	int key;
};

class MinHeap
{
private:
	static const int MAX_SIZE = 50;

	HeapNode heap[MAX_SIZE];
	int position[MAX_SIZE];
	int size;

	void swapNodes(int i, int j);
	void heapifyUp(int index);
	void heapifyDown(int index);

public:
	MinHeap();

	bool insert(int vertexId, int key);
	HeapNode extractMin();  // Remove and return the minimum node
	HeapNode getMin() const;

	bool decreaseKey(int vertexId, int newKey);
	bool contains(int vertexId) const;

	bool isEmpty() const;
	bool isFull() const;
	int getSize() const;

	void clear();
};