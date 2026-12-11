#include "DFS.h"
#include "NumberToString.h"

DFS::DFS()
{
	traversalCount = 0;
	stackSize = 0;

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		traversalOrder[i] = -1;
		parent[i] = -1;
		parentEdge[i] = -1;
		stack[i] = -1;
	}
}

// Goes as deep as possible before backing up. The stack array holds the
// current path (start ... vertex), so the state panel can show it.
// A vertex is "discovered" once its state is no longer VERTEX_UNVISITED.
void DFS::dfsVisit(const Graph& graph, int vertex, AlgorithmState& state)
{
	state.currentVertex = vertex;
	state.vertexStates[vertex] = AlgorithmState::VERTEX_CURRENT;

	traversalOrder[traversalCount] = vertex;
	traversalCount++;

	stack[stackSize] = vertex;
	stackSize++;

	const AdjNode* node = graph.getNeighbours(vertex);

	while (node != NULL)
	{
		int next = node->vertexId;
		int edge = node->edgeId;

		if (state.vertexStates[next] == AlgorithmState::VERTEX_UNVISITED)
		{
			// First time we reach next: this edge becomes a tree edge
			state.edgeStates[edge] = AlgorithmState::EDGE_ACCEPTED;
			parent[next] = vertex;
			parentEdge[next] = edge;

			dfsVisit(graph, next, state);

			// Back at vertex after finishing next's subtree
			state.currentVertex = vertex;
			state.vertexStates[vertex] = AlgorithmState::VERTEX_CURRENT;
		}
		else if (state.edgeStates[edge] == AlgorithmState::EDGE_UNVISITED)
		{
			// next was already discovered, so this edge is not needed
			state.edgeStates[edge] = AlgorithmState::EDGE_REJECTED;
		}

		node = node->next;
	}

	// All neighbours done: pop vertex from the path
	stackSize--;
	stack[stackSize] = -1;
	state.vertexStates[vertex] = AlgorithmState::VERTEX_VISITED;
}

// Visits every vertex reachable from start in depth-first order
void DFS::run(const Graph& graph, int start, AlgorithmState& state)
{
	state.reset();

	traversalCount = 0;
	stackSize = 0;

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		traversalOrder[i] = -1;
		parent[i] = -1;
		parentEdge[i] = -1;
		stack[i] = -1;
	}

	state.completed = true;

	if (!graph.isValidVertex(start))
	{
		state.success = false;
		state.message = "DFS needs a valid start vertex";
		return;
	}

	dfsVisit(graph, start, state);

	state.currentVertex = -1;
	state.currentEdge = -1;
	state.success = true;
	state.message = "DFS from " + graph.getVertex(start)->label + " visited " + intToString(traversalCount) + " vertices";
}

int DFS::getTraversalCount() const
{
	return traversalCount;
}

// Index 0 is the start vertex; returns -1 for an invalid index
int DFS::getTraversalVertex(int index) const
{
	if (index < 0 || index >= traversalCount)
	{
		return -1;
	}

	return traversalOrder[index];
}

// -1 means no parent (the start vertex or a vertex that was not reached)
int DFS::getParent(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return -1;
	}

	return parent[vertex];
}

int DFS::getParentEdge(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return -1;
	}

	return parentEdge[vertex];
}

// Length of the current path (0 after run finishes)
int DFS::getStackSize() const
{
	return stackSize;
}

// Index 0 is the start vertex, the last index is the vertex being processed
int DFS::getStackVertex(int index) const
{
	if (index < 0 || index >= stackSize)
	{
		return -1;
	}

	return stack[index];
}
