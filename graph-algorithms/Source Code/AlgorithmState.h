#pragma once
#include <string>
using namespace std;

struct AlgorithmState
{
	static const int MAX_VERTICES = 50;
	static const int MAX_EDGES = 250;

	// Vertex visualization states
	static const int VERTEX_UNVISITED = 0; // The vertex has not been discovered yet
	static const int VERTEX_FRONTIER = 1;  // The vertex has been discovered but is waiting to be processed
	static const int VERTEX_CURRENT = 2;   // The vertex is currently being processed
	static const int VERTEX_VISITED = 3;   // The vertex has been completely processed
	static const int VERTEX_ACCEPTED = 4;  // The vertex is part of a selected or final result
	static const int VERTEX_REJECTED = 5;  // The vertex represents an invalid selection or conflict

	// Edge visualization states
	static const int EDGE_UNVISITED = 0;  // The edge has not been examined yet
	static const int EDGE_CURRENT = 1;    // The edge is currently being examined
	static const int EDGE_ACCEPTED = 2;   // The edge has been selected by the algorithm
	static const int EDGE_REJECTED = 3;   // The edge has been considered and rejected

	// Visualization state of each vertex and edge
	int vertexStates[MAX_VERTICES];
	int edgeStates[MAX_EDGES];

	// Currently processed vertex and edge
	int currentVertex;
	int currentEdge;

	// Algorithm execution status
	bool completed;
	bool success;

	// Description of the current step
	string message;

	// Restore initial state
	void reset();
};