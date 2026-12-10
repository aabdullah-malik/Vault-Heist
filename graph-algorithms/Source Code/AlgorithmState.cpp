#include "AlgorithmState.h"

void AlgorithmState::reset()
{
	for (int i = 0; i < MAX_VERTICES; i++)
	{
		vertexStates[i] = VERTEX_UNVISITED;
	}

	for (int i = 0; i < MAX_EDGES; i++)
	{
		edgeStates[i] = EDGE_UNVISITED;
	}

	currentVertex = -1;
	currentEdge = -1;

	completed = false;
	success = false;

	message = "";
}