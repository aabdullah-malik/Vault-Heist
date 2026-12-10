#include "3.1-KruskalChallenge.h"

// Initializes the challenge
void KruskalChallenge::reset(const Graph& graph)
{
	done = false;
	valid = false;
	count = cost = mistakes = 0;
	pending = -1;

	// Initially, every vertex is a separate component
	sets.initialize(graph.getVertexCount());

	// Reset edge information
	for (int i = 0; i < 250; i++)
	{
		processed[i] = accepted[i] = false;
	}

	// Reset vertex information
	for (int i = 0; i < 50; i++)
	{
		tree[i] = false;
	}

	// Calculate independent MST reference costs
	Kruskal k;
	Prim p;
	AlgorithmState a, b;

	k.run(graph, a);
	p.run(graph, 0, b);

	// Verify that both algorithms produce the same cost
	reference = a.success && b.success && k.getTotalCost() == p.getTotalCost() ? k.getTotalCost() : -1;

	// Handle invalid or trivial graphs
	if (reference == -1 || graph.getVertexCount() <= 1)
	{
		finish(graph);
	}
}

// Checks whether an edge exists and is unprocessed
bool KruskalChallenge::eligible(const Graph& graph, int id) const
{
	const Edge* e = graph.getEdge(id);

	return e != NULL && !processed[id];
}

// Finds the cheapest unprocessed edge
int KruskalChallenge::expected(const Graph& graph) const
{
	int best = -1;

	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		if (eligible(graph, i) && (best == -1 || graph.getEdge(i)->weight < graph.getEdge(best)->weight))
		{
			best = i;
		}
	}

	return best;
}

// Validates the player's edge selection
bool KruskalChallenge::choose(const Graph& graph, int id)
{
	// Prevent selection while a decision is pending
	if (done || pending != -1)
	{
		return false;
	}

	int best = expected(graph);

	// Ensure the selected edge has minimum available weight
	if (best == -1 || !eligible(graph, id) || graph.getEdge(id)->weight != graph.getEdge(best)->weight)
	{
		mistakes++;
		return false;
	}

	// Wait for acceptance or rejection
	pending = id;

	return true;
}

// Checks whether accepting the edge creates a cycle
bool KruskalChallenge::shouldAccept(const Graph& graph)
{
	const Edge* e = graph.getEdge(pending);

	return e != NULL && !sets.isConnected(e->from, e->to);
}

// Validates the player's acceptance or rejection
bool KruskalChallenge::decide(const Graph& graph, bool accept)
{
	// Ensure an edge is awaiting a decision
	if (done || pending == -1)
	{
		return false;
	}

	// Check whether the decision is correct
	if (accept != shouldAccept(graph))
	{
		mistakes++;
		return false;
	}

	const Edge* e = graph.getEdge(pending);

	// Mark the edge as processed
	processed[pending] = true;

	if (accept)
	{
		// Merge the two components
		sets.unite(e->from, e->to);

		// Add the edge and its vertices to the tree
		accepted[pending] = true;
		tree[e->from] = tree[e->to] = true;

		// Update tree statistics
		count++;
		cost += e->weight;
	}

	// Clear the pending decision
	pending = -1;

	// Finish when the tree is complete or no edges remain
	if (count == graph.getVertexCount() - 1 || expected(graph) == -1)
	{
		finish(graph);
	}

	return true;
}

// Automatically performs one correct action
bool KruskalChallenge::step(const Graph& graph)
{
	// Resolve the pending edge first
	if (pending != -1)
	{
		return decide(graph, shouldAccept(graph));
	}

	// Otherwise, select the cheapest edge
	return choose(graph, expected(graph));
}

// Independently validates the resulting spanning tree
void KruskalChallenge::finish(const Graph& graph)
{
	done = true;

	// Create a separate Union-Find for verification
	UnionFind check;
	check.initialize(graph.getVertexCount());

	int n = 0, sum = 0;
	bool acyclic = true;

	// Reconstruct and verify the accepted tree
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		if (accepted[i])
		{
			const Edge* e = graph.getEdge(i);

			// A failed union indicates a cycle
			if (!check.unite(e->from, e->to))
			{
				acyclic = false;
			}

			// Recalculate edge count and total cost
			n++;
			sum += e->weight;
		}
	}

	// Verify all MST requirements
	valid = acyclic && n == graph.getVertexCount() - 1 && check.getComponentCount() == 1 && sum == reference && reference != -1;
}

// Checks whether an edge belongs to the tree
bool KruskalChallenge::isAccepted(int id) const
{
	return accepted[id];
}

// Checks whether a vertex belongs to the tree
bool KruskalChallenge::inTree(int id) const
{
	return tree[id];
}

// Returns the number of accepted edges
int KruskalChallenge::getCount() const
{
	return count;
}

// Returns the current tree cost
int KruskalChallenge::getCost() const
{
	return cost;
}

// Returns the number of mistakes
int KruskalChallenge::getMistakes() const
{
	return mistakes;
}

// Returns the reference MST cost
int KruskalChallenge::getReference() const
{
	return reference;
}

// Returns the number of remaining components
int KruskalChallenge::getComponents() const
{
	return sets.getComponentCount();
}

// Checks whether the challenge has ended
bool KruskalChallenge::finished() const
{
	return done;
}

// Returns whether the resulting MST is valid
bool KruskalChallenge::success() const
{
	return valid;
}

// Checks whether an edge has been processed
bool KruskalChallenge::isProcessed(int id) const
{
	return processed[id];
}

// Returns the edge awaiting a decision
int KruskalChallenge::getPending() const
{
	return pending;
}

// Returns the representative of a component
int KruskalChallenge::getRoot(int id)
{
	return sets.find(id);
}