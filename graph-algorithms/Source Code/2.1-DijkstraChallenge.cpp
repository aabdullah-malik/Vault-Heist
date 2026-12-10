#include "2.1-DijkstraChallenge.h"

// Initializes the challenge
void DijkstraChallenge::reset(const Graph& graph)
{
	stage = mistakes = 0;
	cost = current = 0;

	// Reset vertex information
	for (int i = 0; i < 50; i++)
	{
		dist[i] = 1000000000;
		parentEdge[i] = -1;
		settled[i] = false;
	}

	// Set the source distance
	dist[0] = 0;

	// Calculate the reference shortest distances
	AlgorithmState state;
	dijkstra.run(graph, 0, state);
}

// Updates the destination if a shorter path exists
void DijkstraChallenge::relax(const Edge* edge)
{
	if (dist[edge->from] != 1000000000 && dist[edge->from] + edge->weight < dist[edge->to])
	{
		dist[edge->to] = dist[edge->from] + edge->weight;
		parentEdge[edge->to] = edge->id;
	}
}

// Finds the unsettled vertex with minimum finite distance
int DijkstraChallenge::expected(const Graph& graph) const
{
	if (stage != 0)  // The function is only relevant during stage 0
	{
		return -1;
	}

	int best = -1;

	for (int i = 0; i < graph.getVertexCount(); i++)
	{
		if (!settled[i] && dist[i] != 1000000000 && (best == -1 || dist[i] < dist[best]))
		{
			best = i;
		}
	}

	return best;
}

// Validates vertex selection and route traversal
bool DijkstraChallenge::choose(const Graph& graph, int id)
{
	// Reject invalid selections
	if (!graph.isValidVertex(id) || stage == 2)
	{
		return false;
	}

	// Stage 0: Execute Dijkstra
	if (stage == 0)
	{
		int best = expected(graph);

		// Accept any unsettled vertex with minimum distance
		if (settled[id] || best < 0 || dist[id] != dist[best])
		{
			mistakes++;
			return false;
		}

		// Finalize the selected vertex
		settled[id] = true;

		// Relax all outgoing edges
		const AdjNode* node = graph.getNeighbours(id);

		while (node != NULL)
		{
			relax(graph.getEdge(node->edgeId));
			node = node->next;
		}

		// Begin route traversal after algorithm completion
		// If all reachable vertices have been settled, stage 0 is completed. The player moves to stage 1 and starts travelling from A
		if (expected(graph) == -1)
		{
			stage = 1;
			current = 0;
		}

		return true;
	}

	// Stage 1: Find an edge to the selected vertex
	const AdjNode* node = graph.getNeighbours(current);

	while (node != NULL && node->vertexId != id)
	{
		node = node->next;
	}

	// Reject vertices without a direct connection
	if (node == NULL)
	{
		mistakes++;
		return false;
	}

	// Update route cost and position
	cost += graph.getEdge(node->edgeId)->weight;
	current = id;

	// Complete the challenge upon reaching F
	if (id == 5)
	{
		stage = 2;
	}

	return true;
}

// Returns the current challenge stage
int DijkstraChallenge::getStage() const
{
	return stage;
}

// Returns the number of mistakes
int DijkstraChallenge::getMistakes() const
{
	return mistakes;
}

// Returns the tentative distance of a vertex
int DijkstraChallenge::getDistance(int v) const
{
	return dist[v];
}

// Returns the parent edge of a vertex
int DijkstraChallenge::getParentEdge(int v) const
{
	return parentEdge[v];
}

// Checks whether the challenge is complete
bool DijkstraChallenge::finished() const
{
	return stage == 2;
}

// Checks whether a vertex is finalized
bool DijkstraChallenge::isSettled(int v) const
{
	return settled[v];
}

// Returns the accumulated route cost
int DijkstraChallenge::getCost() const
{
	return cost;
}

// Returns the player's current vertex
int DijkstraChallenge::getCurrent() const
{
	return current;
}

// Returns the optimal distance to destination F
int DijkstraChallenge::getReference() const
{
	return dijkstra.getDistance(5);
}