#include "2.2-BellmanFordChallenge.h"

// Initializes the challenge
void BellmanFordChallenge::reset(const Graph& graph)
{
	stage = mistakes = 0;
	cursor = 0;
	pass = 1;
	cycle = false;

	// Reset distances and parent edges
	for (int i = 0; i < 50; i++)
	{
		dist[i] = 1000000000;
		parentEdge[i] = -1;
	}

	// Set the source distance
	dist[0] = 0;

	// Calculate the reference result
	AlgorithmState state;
	bellman.run(graph, 0, state);
}

// Updates the destination if a shorter path exists
void BellmanFordChallenge::relax(const Edge* edge)
{
	if (dist[edge->from] != 1000000000 && dist[edge->from] + edge->weight < dist[edge->to])
	{
		dist[edge->to] = dist[edge->from] + edge->weight;
		parentEdge[edge->to] = edge->id;
	}
}

// Returns the next expected edge
int BellmanFordChallenge::expected(const Graph& graph) const
{
	return stage == 0 ? cursor : -1;
}

// Validates and processes the selected edge
bool BellmanFordChallenge::choose(const Graph& graph, int id)
{
	// Reject invalid selections
	if (stage != 0 || !graph.isValidEdge(id))
	{
		return false;
	}

	// Ensure edges are selected in order
	if (id != cursor)
	{
		mistakes++;
		return false;
	}

	const Edge* edge = graph.getEdge(id);

	// Final pass checks for a negative cycle
	if (pass == graph.getVertexCount())
	{
		if (dist[edge->from] != 1000000000 && dist[edge->from] + edge->weight < dist[edge->to])
		{
			cycle = true;
		}
	}
	else
	{
		// Relax the selected edge
		relax(edge);
	}

	// Move to the next edge
	cursor++;

	// Check whether the current pass is complete
	if (cursor == graph.getEdgeCount())
	{
		cursor = 0;

		// Begin the negative cycle question
		if (pass == graph.getVertexCount())
		{
			stage = 1;
		}
		else
		{
			pass++;
		}
	}

	return true;
}

// Validates the player's negative cycle answer
bool BellmanFordChallenge::submitCycle(bool answer)
{
	// Only accept answers during stage 1
	if (stage != 1)
	{
		return false;
	}

	// Compare with both calculated results
	if (answer != bellman.hasNegativeCycle())
	{
		mistakes++;
		return false;
	}

	// Complete the challenge
	stage = 2;

	return true;
}

// Returns the current challenge stage
int BellmanFordChallenge::getStage() const
{
	return stage;
}

// Returns the number of mistakes
int BellmanFordChallenge::getMistakes() const
{
	return mistakes;
}

// Returns the tentative distance of a vertex
int BellmanFordChallenge::getDistance(int v) const
{
	return dist[v];
}

// Returns the parent edge of a vertex
int BellmanFordChallenge::getParentEdge(int v) const
{
	return parentEdge[v];
}

// Checks whether the challenge is complete
bool BellmanFordChallenge::finished() const
{
	return stage == 2;
}

// Returns the current relaxation pass
int BellmanFordChallenge::getPass() const
{
	return pass;
}

// Returns the reference negative cycle result
bool BellmanFordChallenge::hasCycle() const
{
	return bellman.hasNegativeCycle();
}