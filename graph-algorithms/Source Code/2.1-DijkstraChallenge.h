#pragma once
#include "Dijkstra.h"

/*  Stage	Meaning
	0		Player executes Dijkstra
	1		Player travels from A to F
	2		Challenge completed */

class DijkstraChallenge
{
private:
	// Reference algorithm
	Dijkstra dijkstra;

	// Tentative distances and parent edges
	int dist[50], parentEdge[50];

	// Challenge progress
	int stage, mistakes;

	// Route cost and current vertex
	int cost, current;

	// Tracks finalized vertices
	bool settled[50];

	// Updates the destination distance
	void relax(const Edge* edge);

public:
	// Challenge operations
	void reset(const Graph& graph);
	int expected(const Graph& graph) const;
	bool choose(const Graph& graph, int id);

	// Challenge state
	int getStage() const;
	int getMistakes() const;
	bool finished() const;

	// Vertex information
	int getDistance(int v) const;
	int getParentEdge(int v) const;
	bool isSettled(int v) const;

	// Route information
	int getCost() const;
	int getCurrent() const;
	int getReference() const;
};