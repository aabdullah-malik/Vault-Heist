#pragma once
#include "Graph.h"
#include "AlgorithmState.h"

class CycleDetection
{
private:
	bool cycleDetected;
	int conflictEdge;

	bool cycleVisit(const Graph& graph, int vertex, int parentEdge, AlgorithmState& state);

public:
	CycleDetection();
	void run(const Graph& graph, AlgorithmState& state);

	bool hasCycle() const;
	int getConflictEdge() const;
};
