#pragma once
#include "Graph.h"
#include "AlgorithmState.h"

class DFS
{
private:
	static const int MAX_VERTICES = 50;
	int traversalOrder[MAX_VERTICES];
	int traversalCount;
	int parent[MAX_VERTICES];
	int parentEdge[MAX_VERTICES];
	int stack[MAX_VERTICES];
	int stackSize;

	void dfsVisit(const Graph& graph, int vertex, AlgorithmState& state);

public:
	DFS();
	void run(const Graph& graph, int start, AlgorithmState& state);

	int getTraversalCount() const;
	int getTraversalVertex(int index) const;
	int getParent(int vertex) const;
	int getParentEdge(int vertex) const;
	int getStackSize() const;
	int getStackVertex(int index) const;
};
