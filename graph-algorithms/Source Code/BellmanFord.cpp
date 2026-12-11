#include "BellmanFord.h"
#include "NumberToString.h"

BellmanFord::BellmanFord()
{
	pass = 0;
	negativeCycleDetected = false;

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		distance[i] = INF;
		parent[i] = -1;
		parentEdge[i] = -1;
	}
}

// Shortest paths from source; negative edge weights are allowed.
// An undirected edge is relaxed in both directions, so an undirected edge
// with a negative weight counts as a negative cycle (u -> v -> u).
// Only vertices reachable from source are ever updated, so a negative cycle
// the source cannot reach is (correctly) not reported.
void BellmanFord::run(const Graph& graph, int source, AlgorithmState& state)
{
	state.reset();

	pass = 0;
	negativeCycleDetected = false;

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		distance[i] = INF;
		parent[i] = -1;
		parentEdge[i] = -1;
	}

	state.completed = true;

	if (!graph.isValidVertex(source))
	{
		state.success = false;
		state.message = "Bellman-Ford needs a valid source vertex";
		return;
	}

	int vertexCount = graph.getVertexCount();
	int edgeCount = graph.getEdgeCount();

	distance[source] = 0;
	state.vertexStates[source] = AlgorithmState::VERTEX_FRONTIER;

	// At most V - 1 passes; stop early when a whole pass changes nothing
	for (int round = 1; round < vertexCount; round++)
	{
		bool changed = false;

		for (int e = 0; e < edgeCount; e++)
		{
			const Edge* edge = graph.getEdge(e);

			if (distance[edge->from] != INF && distance[edge->from] + edge->weight < distance[edge->to])
			{
				distance[edge->to] = distance[edge->from] + edge->weight;
				parent[edge->to] = edge->from;
				parentEdge[edge->to] = e;
				changed = true;
			}

			if (!edge->directed && distance[edge->to] != INF && distance[edge->to] + edge->weight < distance[edge->from])
			{
				distance[edge->from] = distance[edge->to] + edge->weight;
				parent[edge->from] = edge->to;
				parentEdge[edge->from] = e;
				changed = true;
			}
		}

		pass++;

		if (!changed)
		{
			break;
		}
	}

	// One more pass: if any edge can still be relaxed there is a negative cycle
	int conflictEdge = -1;

	for (int e = 0; e < edgeCount && conflictEdge == -1; e++)
	{
		const Edge* edge = graph.getEdge(e);

		if (distance[edge->from] != INF && distance[edge->from] + edge->weight < distance[edge->to])
		{
			conflictEdge = e;
		}

		if (!edge->directed && distance[edge->to] != INF && distance[edge->to] + edge->weight < distance[edge->from])
		{
			conflictEdge = e;
		}
	}

	for (int v = 0; v < vertexCount; v++)
	{
		if (distance[v] != INF)
		{
			state.vertexStates[v] = AlgorithmState::VERTEX_VISITED;
		}
	}

	if (conflictEdge != -1)
	{
		negativeCycleDetected = true;
		state.currentEdge = conflictEdge;
		state.edgeStates[conflictEdge] = AlgorithmState::EDGE_REJECTED;
		state.vertexStates[graph.getEdge(conflictEdge)->to] = AlgorithmState::VERTEX_REJECTED;
		state.message = "Negative cycle reachable from " + graph.getVertex(source)->label;
	}
	else
	{
		// Shortest path tree: the last edge that improved each vertex
		for (int v = 0; v < vertexCount; v++)
		{
			if (parentEdge[v] != -1)
			{
				state.edgeStates[parentEdge[v]] = AlgorithmState::EDGE_ACCEPTED;
			}
		}

		state.message = "Shortest paths found after " + intToString(pass) + " pass(es)";
	}

	state.success = true;
}

// INF (1000000000) means the vertex is not reachable from the source
int BellmanFord::getDistance(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return INF;
	}

	return distance[vertex];
}

int BellmanFord::getParent(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return -1;
	}

	return parent[vertex];
}

int BellmanFord::getParentEdge(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return -1;
	}

	return parentEdge[vertex];
}

// Number of relaxation passes performed (not counting the final check pass)
int BellmanFord::getPass() const
{
	return pass;
}

bool BellmanFord::hasNegativeCycle() const
{
	return negativeCycleDetected;
}
