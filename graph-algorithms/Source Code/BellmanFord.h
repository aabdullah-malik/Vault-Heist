#pragma once
#include "Graph.h"
#include "AlgorithmState.h"

class BellmanFord
{
private:
	static const int MAX_VERTICES = 50;
	static const int INF = 1000000000;
	int distance[MAX_VERTICES];
	int parent[MAX_VERTICES];
	int parentEdge[MAX_VERTICES];
	int pass;
	bool negativeCycleDetected;

public:
	BellmanFord();
	void run(const Graph& graph, int source, AlgorithmState& state);

	int getDistance(int vertex) const;
	int getParent(int vertex) const;
	int getParentEdge(int vertex) const;
	int getPass() const;
	bool hasNegativeCycle() const;
};
