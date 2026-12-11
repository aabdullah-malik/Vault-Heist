#pragma once
#include "Graph.h"
#include "AlgorithmState.h"

class Bipartite
{
private:
	static const int MAX_VERTICES = 50;
	int color[MAX_VERTICES];
	int queue[MAX_VERTICES];
	int front, rear;
	bool bipartite;
	int conflictEdge;

public:
	Bipartite();
	void run(const Graph& graph, AlgorithmState& state);

	int getColor(int vertex) const;
	int getQueueSize() const;
	int getQueueVertex(int index) const;
	bool isBipartite() const;
	int getConflictEdge() const;
};
