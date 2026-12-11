#pragma once
#include "Graph.h"
#include "AlgorithmState.h"

class TopologicalSort
{
private:
	static const int MAX_VERTICES = 50;
	int inDegree[MAX_VERTICES];
	int queue[MAX_VERTICES];
	int front, rear;
	int order[MAX_VERTICES];
	int orderCount;
	bool cycleDetected;

public:
	void run(const Graph& graph, AlgorithmState& state);

	int getInDegree(int vertex) const;
	int getQueueSize() const;
	int getQueueVertex(int index) const;
	int getOrderCount() const;
	int getOrderVertex(int index) const;
	bool hasCycle() const;
};
