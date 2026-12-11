#include "CycleDetection.h"
#include "NumberToString.h"

CycleDetection::CycleDetection()
{
	cycleDetected = false;
	conflictEdge = -1;
}

// DFS for an undirected graph. parentEdge is the edge we arrived by, so we
// compare edge ids (not vertex ids): that way two parallel edges between the
// same pair of vertices are correctly reported as a cycle.
// A vertex counts as visited once its state is no longer VERTEX_UNVISITED.
// Returns true as soon as a cycle is found.
bool CycleDetection::cycleVisit(const Graph& graph, int vertex, int parentEdge, AlgorithmState& state)
{
	state.currentVertex = vertex;
	state.vertexStates[vertex] = AlgorithmState::VERTEX_CURRENT;

	const AdjNode* node = graph.getNeighbours(vertex);

	while (node != NULL)
	{
		int next = node->vertexId;
		int edge = node->edgeId;

		if (edge != parentEdge)
		{
			if (state.vertexStates[next] == AlgorithmState::VERTEX_UNVISITED)
			{
				state.edgeStates[edge] = AlgorithmState::EDGE_ACCEPTED;

				if (cycleVisit(graph, next, edge, state))
				{
					return true;
				}

				state.currentVertex = vertex;
			}
			else
			{
				// Reached an already visited vertex by a different edge: cycle
				cycleDetected = true;
				conflictEdge = edge;
				state.currentEdge = edge;
				state.edgeStates[edge] = AlgorithmState::EDGE_REJECTED;
				state.vertexStates[next] = AlgorithmState::VERTEX_REJECTED;
				return true;
			}
		}

		node = node->next;
	}

	state.vertexStates[vertex] = AlgorithmState::VERTEX_VISITED;
	return false;
}

void CycleDetection::run(const Graph& graph, AlgorithmState& state)
{
	state.reset();

	cycleDetected = false;
	conflictEdge = -1;

	int vertexCount = graph.getVertexCount();

	for (int v = 0; v < vertexCount; v++)
	{
		if (state.vertexStates[v] == AlgorithmState::VERTEX_UNVISITED)
		{
			if (cycleVisit(graph, v, -1, state))
			{
				break;
			}
		}
	}

	state.completed = true;
	state.success = true;

	if (cycleDetected)
	{
		const Edge* edge = graph.getEdge(conflictEdge);
		state.message = "Cycle found: edge " + graph.getVertex(edge->from)->label + "-" + graph.getVertex(edge->to)->label + " closes a cycle";
	}
	else
	{
		state.currentVertex = -1;
		state.message = "No cycle: the graph is a forest";
	}
}

bool CycleDetection::hasCycle() const
{
	return cycleDetected;
}

// Id of the edge that closed the cycle, or -1 if there is none
int CycleDetection::getConflictEdge() const
{
	return conflictEdge;
}
