#pragma once
#include "Graph.h"
#include "AlgorithmState.h"

struct ResidualEdge
{
	int to;        // Destination vertex
	int capacity;  // Remaining capacity
	int reverse;   // ID of its opposite residual edge
	int next;	   // ID of the next edge in the adjacency list
};

class EdmondsKarp
{
private:
	static const int MAX_VERTICES = 50;
	static const int MAX_EDGES = 250;
	static const int MAX_RESIDUAL_EDGES = 500;

	ResidualEdge residualEdges[MAX_RESIDUAL_EDGES];  // Stores forward and reverse residual edges

	int head[MAX_VERTICES];			// First residual edge leaving each vertex
	int parentEdge[MAX_VERTICES];   // Edge used to reach each vertex during BFS
	int queue[MAX_VERTICES];        // Queue used for BFS

	bool reachable[MAX_VERTICES];   // Whether a vertex was reached during BFS

	int residualEdgeCount;  // Number of residual edges created
	int maxFlow;			// Total flow transferred from source to sink
	int minCutCapacity;		// Total capacity of minimum-cut edges

	void addResidualEdge(int from, int to, int capacity);
	bool bfs(int source, int sink);
	void calculateMinCut(const Graph& graph);

public:
	void run(const Graph& graph, int source, int sink, AlgorithmState& state);

	int getMaxFlow() const;
	int getMinCutCapacity() const;
	int getEdgeFlow(int edgeId) const;
	int getResidualCapacity(int edgeId) const;
	bool isReachable(int vertex) const;
};