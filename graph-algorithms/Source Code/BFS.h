#pragma once
#include "Graph.h"
#include "AlgorithmState.h"

class BFS
{
private:
	static const int MAX_VERTICES = 50;
	int queue[MAX_VERTICES];
	int front, rear;
	int traversalOrder[MAX_VERTICES];
	int traversalCount;
	int parent[MAX_VERTICES];
	int parentEdge[MAX_VERTICES];

public:
	void run(const Graph& graph, int start, AlgorithmState& state);

	int getTraversalCount() const;
	int getTraversalVertex(int index) const;
	int getParent(int vertex) const;
	int getParentEdge(int vertex) const;
	int getQueueSize() const;
	int getQueueVertex(int index) const;
};
