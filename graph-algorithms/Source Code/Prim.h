#pragma once
#include "Graph.h"
#include "AlgorithmState.h"
#include "MinHeap.h"

class Prim
{
private:
	static const int MAX_VERTICES = 50;
	static const int INF = 1000000000;
	int key[MAX_VERTICES];
	int parentEdge[MAX_VERTICES];
	int selectedEdges[MAX_VERTICES - 1];
	int selectedEdgeCount;
	int totalCost;
	MinHeap heap;

public:
	Prim();
	void run(const Graph& graph, int start, AlgorithmState& state);

	int getKey(int vertex) const;
	int getParentEdge(int vertex) const;
	int getSelectedEdgeCount() const;
	int getSelectedEdge(int index) const;
	int getTotalCost() const;
};
