#include "1.2-ScoutChallenge.h"

void ScoutChallenge::reset(const Graph& graph)
{
	AlgorithmState state;
	bfs.run(graph, 0, state);
	dfs.run(graph, 0, state);
	components.run(graph, state);
	cycle.run(graph, state);
	stage = position = mistakes = 0;
}
int ScoutChallenge::getStage() const
{
	return stage;
}
int ScoutChallenge::getMistakes() const
{
	return mistakes;
}
int ScoutChallenge::getPosition() const
{
	return position;
}
int ScoutChallenge::getCount() const
{
	return stage == 0 ? bfs.getTraversalCount() : dfs.getTraversalCount();
}
int ScoutChallenge::expected() const  // Returns the ID of the vertex the player should select next
{
	return stage == 0 ? bfs.getTraversalVertex(position) : dfs.getTraversalVertex(position);
}
int ScoutChallenge::parentEdge(int vertex) const
{
	return stage == 0 ? bfs.getParentEdge(vertex) : dfs.getParentEdge(vertex);
}
bool ScoutChallenge::choose(int vertex)
{
	if (stage >= 2 || position >= getCount())
	{
		return false;
	}
	if (vertex != expected())
	{
		mistakes++;
		return false;
	}
	position++;
	return true;
}
bool ScoutChallenge::submit(int answer)
{
	if (stage < 2 && position != getCount())
	{
		return false;
	}
	if ((stage == 2 && answer != components.getComponentCount()) || (stage == 3 && answer != (cycle.hasCycle() ? 1 : 0)))
	{
		mistakes++;
		return false;
	}
	if (stage < 4)
	{
		stage++;
		position = 0;
		return true;
	}
	return false;
}
string ScoutChallenge::order(const Graph& graph, bool reference, bool depth) const  // This function generates a string containing the traversal order for display in the GUI
// reference: Whether to show the complete correct traversal
// depth: true for DFS, false for BFS
{
	string value;
	int count = reference ? (depth ? dfs.getTraversalCount() : bfs.getTraversalCount()) : position;
	for (int i = 0; i < count; i++)
	{
		if (i > 0)
		{
			value += " - ";
		}
		value += graph.getVertex(depth ? dfs.getTraversalVertex(i) : bfs.getTraversalVertex(i))->label;
	}
	return value.empty() ? "Empty" : value;
}
string ScoutChallenge::frontier(const Graph& graph) const  // It displays the current BFS queue or DFS stack-like path
{
	if (position == 0)
	{
		return stage == 0 ? "A" : "Empty (start at A)";
	}
	string value;
	if (stage == 0)  // This reconstructs the BFS queue using the traversal order and parent information
	{
		for (int i = position; i < bfs.getTraversalCount(); i++)
		{
			int v = bfs.getTraversalVertex(i);
			for (int j = 0; j < position; j++)
			{
				if (bfs.getParent(v) == bfs.getTraversalVertex(j))
				{
					value += graph.getVertex(v)->label + "  ";
					break;
				}
			}
		}
	}
	else if (position < getCount()) // This reconstructs the DFS path from the most recently selected vertex back to the starting vertex
	{ 
		int v = dfs.getTraversalVertex(position - 1);
		while (v != -1)
		{
			value = graph.getVertex(v)->label + "  " + value;
			v = dfs.getParent(v);
		}
	}
	return value.empty() ? "Empty" : value;
}
int ScoutChallenge::componentCount() const
{
	return components.getComponentCount();
}
bool ScoutChallenge::hasCycle() const
{
	return cycle.hasCycle();
}
