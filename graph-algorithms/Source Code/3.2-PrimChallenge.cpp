#include "3.2-PrimChallenge.h"

// Initializes the challenge
void PrimChallenge::reset(const Graph& graph)
{
	done = false;
	valid = false;
	count = cost = mistakes = 0;

	// Initialize separate components
	sets.initialize(graph.getVertexCount());

	// Reset accepted edges
	for (int i = 0; i < 250; i++)
	{
		accepted[i] = false;
	}

	// Reset included vertices
	for (int i = 0; i < 50; i++)
	{
		tree[i] = false;
	}

	// Start the tree from vertex A
	if (graph.getVertexCount() > 0)
	{
		tree[0] = true;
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

// Checks whether an edge crosses the current tree boundary
bool PrimChallenge::eligible(const Graph& graph, int id) const
{
	const Edge* e = graph.getEdge(id);

	// An edge is eligible only if exactly one of its endpoints belongs to the current tree
	return e != NULL && (tree[e->from] != tree[e->to]);
}

// Finds the cheapest crossing edge
int PrimChallenge::expected(const Graph& graph) const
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

// Validates and accepts the selected edge
bool PrimChallenge::choose(const Graph& graph, int id)
{
	// Prevent selections after completion
	if (done)
	{
		return false;
	}

	int best = expected(graph);

	// Ensure the selected edge is a minimum-weight crossing edge
	if (best == -1 || !eligible(graph, id) || graph.getEdge(id)->weight != graph.getEdge(best)->weight)
	{
		mistakes++;
		return false;
	}

	const Edge* e = graph.getEdge(id);

	// Merge the connected components
	sets.unite(e->from, e->to);

	// Add the edge and its endpoints to the tree
	accepted[id] = true;
	tree[e->from] = tree[e->to] = true;

	// Update tree statistics
	count++;
	cost += e->weight;

	// Finish when the tree is complete or no crossing edge remains
	if (count == graph.getVertexCount() - 1 || expected(graph) == -1)
	{
		finish(graph);
	}

	return true;
}

// Automatically selects the cheapest crossing edge
bool PrimChallenge::step(const Graph& graph)
{
	return choose(graph, expected(graph));
}

// Independently validates the resulting spanning tree
void PrimChallenge::finish(const Graph& graph)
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
bool PrimChallenge::isAccepted(int id) const
{
	return accepted[id];
}

// Checks whether a vertex belongs to the tree
bool PrimChallenge::inTree(int id) const
{
	return tree[id];
}

// Returns the number of accepted edges
int PrimChallenge::getCount() const
{
	return count;
}

// Returns the current tree cost
int PrimChallenge::getCost() const
{
	return cost;
}

// Returns the number of mistakes
int PrimChallenge::getMistakes() const
{
	return mistakes;
}

// Returns the reference MST cost
int PrimChallenge::getReference() const
{
	return reference;
}

// Returns the number of remaining components
int PrimChallenge::getComponents() const
{
	return sets.getComponentCount();
}

// Checks whether the challenge has ended
bool PrimChallenge::finished() const
{
	return done;
}

// Returns whether the resulting MST is valid
bool PrimChallenge::success() const
{
	return valid;
}