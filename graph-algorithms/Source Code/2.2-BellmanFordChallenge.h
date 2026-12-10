#pragma once
#include "BellmanFord.h"

/*  Stage	Meaning
    0		Perform relaxation and detection passes
	1		Answer whether a negative cycle exists
	2		Challenge completed */

class BellmanFordChallenge
{
private:
	// Reference algorithm
	BellmanFord bellman;

	// Tentative distances and parent edges
	int dist[50], parentEdge[50];

	// Challenge progress
	int stage, mistakes;

	// Current edge and relaxation pass
	int cursor;	  // ID of the next edge to process
	int	pass;	  // Current pass number

	// Tracks negative cycle detection
	bool cycle;

	// Updates the destination distance
	void relax(const Edge* edge);

public:
	// Challenge operations
	void reset(const Graph& graph);
	int expected(const Graph& graph) const;
	bool choose(const Graph& graph, int id);
	bool submitCycle(bool answer);

	// Challenge state
	int getStage() const;
	int getMistakes() const;
	bool finished() const;

	// Vertex information
	int getDistance(int v) const;
	int getParentEdge(int v) const;

	// Bellman-Ford information
	int getPass() const;
	bool hasCycle() const;
};