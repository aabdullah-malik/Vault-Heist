#pragma once
#include "Kruskal.h"
#include "Prim.h"

class KruskalChallenge
{
private:
	// Track connected components
	UnionFind sets;

	// Track processed edges and accepted tree elements
	bool processed[250], accepted[250];
	bool tree[50];     // Whether vertex i is incident to an accepted edge

	// Challenge completion and validity
	bool done, valid;

	// Track edge count, cost, mistakes and reference cost
	int count, cost, mistakes;
	int reference;     // Correct MST cost

	// Edge awaiting acceptance or rejection
	int pending;

	// Helper functions
	bool eligible(const Graph& graph, int id) const;
	void finish(const Graph& graph);

public:
	// Challenge operations
	void reset(const Graph& graph);
	int expected(const Graph& graph) const;
	bool choose(const Graph& graph, int id);
	bool step(const Graph& graph);
	bool decide(const Graph& graph, bool accept);
	bool shouldAccept(const Graph& graph);

	// Edge and vertex information
	bool isAccepted(int id) const;
	bool inTree(int id) const;
	bool isProcessed(int id) const;
	int getPending() const;

	// Challenge statistics
	int getCount() const;
	int getCost() const;
	int getMistakes() const;
	int getReference() const;

	// Component information
	int getComponents() const;
	int getRoot(int id);

	// Challenge result
	bool finished() const;
	bool success() const;
};