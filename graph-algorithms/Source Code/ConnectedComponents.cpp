#include "ConnectedComponents.h"
#include "NumberToString.h"

ConnectedComponents::ConnectedComponents()
{
	componentCount = 0;

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		component[i] = -1;
	}
}

// Depth-first search from vertex: gives vertex and everything reachable from it
// the current component number. A vertex counts as visited once component[v] != -1.
// The edge we walk along to discover a new vertex is marked accepted.
void ConnectedComponents::componentVisit(const Graph& graph, int vertex, AlgorithmState& state)
{
	component[vertex] = componentCount;

	state.currentVertex = vertex;
	state.vertexStates[vertex] = AlgorithmState::VERTEX_CURRENT;

	const AdjNode* node = graph.getNeighbours(vertex);

	while (node != NULL)
	{
		if (component[node->vertexId] == -1)
		{
			state.edgeStates[node->edgeId] = AlgorithmState::EDGE_ACCEPTED;

			componentVisit(graph, node->vertexId, state);

			state.currentVertex = vertex;
		}

		node = node->next;
	}

	state.vertexStates[vertex] = AlgorithmState::VERTEX_VISITED;
}

// Labels every vertex with a component number (0, 1, 2, ...).
// The outer loop starts a new DFS from every vertex that has no number yet,
// so every component is reached, even the ones the first DFS cannot get to.
// Written for undirected graphs: a directed edge is followed only in its own direction.
void ConnectedComponents::run(const Graph& graph, AlgorithmState& state)
{
	state.reset();

	componentCount = 0;

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		component[i] = -1;
	}

	int vertexCount = graph.getVertexCount();

	for (int start = 0; start < vertexCount; start++)
	{
		if (component[start] == -1)
		{
			componentVisit(graph, start, state);
			componentCount++;
		}
	}

	state.currentVertex = -1;
	state.completed = true;
	state.success = true;
	state.message = "Found " + intToString(componentCount) + " connected component(s)";
}

// -1 if the vertex is invalid or run has not labelled it
int ConnectedComponents::getComponent(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return -1;
	}

	return component[vertex];
}

int ConnectedComponents::getComponentCount() const
{
	return componentCount;
}
