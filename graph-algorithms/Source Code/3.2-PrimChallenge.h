#pragma once
#include "Kruskal.h"
#include "Prim.h"

class PrimChallenge
{
private:
	// Tracks connected components and allows the gameplay screen to display the number of remaining components
	UnionFind sets;

	// Track accepted edges and included vertices
	bool accepted[250];
	bool tree[50];  // whether vertex i is included in the growing tree

	// Challenge completion and validity
	bool done, valid;

	// Track edge count, cost, mistakes and reference cost
	int count, cost, mistakes, reference;

	// Helper functions
	bool eligible(const Graph& graph, int id) const;
	void finish(const Graph& graph);

public:
	// Challenge operations
	void reset(const Graph& graph);
	int expected(const Graph& graph) const;
	bool choose(const Graph& graph, int id);
	bool step(const Graph& graph);

	// Edge and vertex information
	bool isAccepted(int id) const;
	bool inTree(int id) const;

	// Challenge statistics
	int getCount() const;
	int getCost() const;
	int getMistakes() const;
	int getReference() const;
	int getComponents() const;

	// Challenge result
	bool finished() const;
	bool success() const;
};