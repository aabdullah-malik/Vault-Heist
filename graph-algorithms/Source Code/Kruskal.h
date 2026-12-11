#pragma once
#include "Graph.h"
#include "AlgorithmState.h"
#include "UnionFind.h"

class Kruskal
{
private:
	static const int MAX_EDGES = 250;
	int sortedEdges[MAX_EDGES];
	int sortedEdgeCount;
	int selectedEdges[MAX_EDGES];
	int selectedEdgeCount;
	int totalCost;
	UnionFind sets;

public:
	void run(const Graph& graph, AlgorithmState& state);

	int getSortedEdgeCount() const;
	int getSortedEdge(int index) const;
	int getSelectedEdgeCount() const;
	int getSelectedEdge(int index) const;
	int getTotalCost() const;
	int getComponentCount() const;

	// helpers for O(E logE) time complexity
	void mergeSort(const Graph& graph, int left, int right);
	void merge(const Graph& graph, int left, int mid, int right);
};
