#include "LowLink.h"
#include "NumberToString.h"

LowLink::LowLink()
{
	for (int i = 0; i < MAX_VERTICES; i++)
	{
		discovery[i] = -1;
		low[i] = -1;
		articulation[i] = false;
	}

	for (int i = 0; i < MAX_EDGES; i++)
	{
		bridge[i] = false;
	}
}

// DFS that numbers vertices in discovery order and records low[v], the
// smallest discovery number reachable from v's subtree using at most one
// back edge. Edge ids (not vertex ids) identify the edge we came by, so
// two parallel edges are treated as a cycle and neither is a bridge.
// Written for undirected graphs.
void LowLink::lowLinkVisit(const Graph& graph, int vertex, int parentEdge, int& timer, AlgorithmState& state)
{
	timer++;
	discovery[vertex] = timer;
	low[vertex] = timer;

	state.currentVertex = vertex;
	state.vertexStates[vertex] = AlgorithmState::VERTEX_CURRENT;

	int children = 0;

	const AdjNode* node = graph.getNeighbours(vertex);

	while (node != NULL)
	{
		int next = node->vertexId;
		int edge = node->edgeId;

		if (edge != parentEdge)
		{
			if (discovery[next] == -1)
			{
				children++;
				state.edgeStates[edge] = AlgorithmState::EDGE_ACCEPTED;

				lowLinkVisit(graph, next, edge, timer, state);

				state.currentVertex = vertex;

				if (low[next] < low[vertex])
				{
					low[vertex] = low[next];
				}

				// Nothing below next can reach above vertex: edge is a bridge
				if (low[next] > discovery[vertex])
				{
					bridge[edge] = true;
				}

				// Nothing below next can reach above vertex: vertex is a cut vertex
				// (the root is handled separately below)
				if (parentEdge != -1 && low[next] >= discovery[vertex])
				{
					articulation[vertex] = true;
				}
			}
			else if (discovery[next] < low[vertex])
			{
				// Back edge to an already discovered vertex
				low[vertex] = discovery[next];
			}
		}

		node = node->next;
	}

	// The DFS root is a cut vertex only if it has two or more DFS children
	if (parentEdge == -1 && children >= 2)
	{
		articulation[vertex] = true;
	}

	state.vertexStates[vertex] = AlgorithmState::VERTEX_VISITED;
}

// Finds every bridge (edge whose removal splits a component) and marks them red
void LowLink::findBridges(const Graph& graph, AlgorithmState& state)
{
	state.reset();

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		discovery[i] = -1;
		low[i] = -1;
		articulation[i] = false;
	}

	for (int i = 0; i < MAX_EDGES; i++)
	{
		bridge[i] = false;
	}

	int timer = 0;
	int vertexCount = graph.getVertexCount();

	for (int v = 0; v < vertexCount; v++)
	{
		if (discovery[v] == -1)
		{
			lowLinkVisit(graph, v, -1, timer, state);
		}
	}

	int bridgeCount = 0;

	for (int e = 0; e < graph.getEdgeCount(); e++)
	{
		if (bridge[e])
		{
			bridgeCount++;
			state.edgeStates[e] = AlgorithmState::EDGE_REJECTED;
		}
	}

	state.currentVertex = -1;
	state.completed = true;
	state.success = true;
	state.message = "Found " + intToString(bridgeCount) + " bridge(s)";
}

// Finds every articulation point (vertex whose removal splits a component)
void LowLink::findArticulationPoints(const Graph& graph, AlgorithmState& state)
{
	// The same DFS computes bridges and cut vertices; here we only show the cut vertices
	findBridges(graph, state);
	state.reset();

	int count = 0;

	for (int v = 0; v < graph.getVertexCount(); v++)
	{
		state.vertexStates[v] = AlgorithmState::VERTEX_VISITED;

		if (articulation[v])
		{
			count++;
			state.vertexStates[v] = AlgorithmState::VERTEX_REJECTED;
		}
	}

	state.completed = true;
	state.success = true;
	state.message = "Found " + intToString(count) + " articulation point(s)";
}

// Discovery number (1 for the first vertex visited), -1 if never visited
int LowLink::getDiscovery(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return -1;
	}

	return discovery[vertex];
}

int LowLink::getLow(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return -1;
	}

	return low[vertex];
}

bool LowLink::isBridge(int edge) const
{
	if (edge < 0 || edge >= MAX_EDGES)
	{
		return false;
	}

	return bridge[edge];
}

bool LowLink::isArticulationPoint(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return false;
	}

	return articulation[vertex];
}
