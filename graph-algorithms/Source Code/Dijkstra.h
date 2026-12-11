#pragma once
#include "Graph.h"
#include "AlgorithmState.h"
#include "MinHeap.h"

class Dijkstra
{
private:
	static const int MAX_VERTICES = 50;
	static const int INF = 1000000000;
	int distance[MAX_VERTICES];
	int parentEdge[MAX_VERTICES];
	MinHeap heap;

public:
	void run(const Graph& graph, int source, AlgorithmState& state);

	int getDistance(int vertex) const;
	int getParentEdge(int vertex) const;
};
