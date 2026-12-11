#pragma once
#include "Graph.h"
#include "AlgorithmState.h"

class ConnectedComponents
{
private:
	static const int MAX_VERTICES = 50;
	int component[MAX_VERTICES];
	int componentCount;

	void componentVisit(const Graph& graph, int vertex, AlgorithmState& state);

public:
	ConnectedComponents();
	void run(const Graph& graph, AlgorithmState& state);

	int getComponent(int vertex) const;
	int getComponentCount() const;
};
