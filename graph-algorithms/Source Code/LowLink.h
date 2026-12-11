#pragma once
#include "Graph.h"
#include "AlgorithmState.h"

class LowLink
{
private:
	static const int MAX_VERTICES = 50;
	static const int MAX_EDGES = 250;
	int discovery[MAX_VERTICES];
	int low[MAX_VERTICES];
	bool articulation[MAX_VERTICES];
	bool bridge[MAX_EDGES];

	void lowLinkVisit(const Graph& graph, int vertex, int parentEdge, int& timer, AlgorithmState& state);

public:
	LowLink();
	void findBridges(const Graph& graph, AlgorithmState& state);
	void findArticulationPoints(const Graph& graph, AlgorithmState& state);

	int getDiscovery(int vertex) const;
	int getLow(int vertex) const;
	bool isBridge(int edge) const;
	bool isArticulationPoint(int vertex) const;
};
