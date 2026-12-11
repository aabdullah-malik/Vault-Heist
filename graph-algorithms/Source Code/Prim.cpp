#include "Prim.h"
#include "NumberToString.h"

Prim::Prim()
{
	selectedEdgeCount = 0;
	totalCost = 0;

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		key[i] = INF;
		parentEdge[i] = -1;
	}

	for (int i = 0; i < MAX_VERTICES - 1; i++)
	{
		selectedEdges[i] = -1;
	}
}

// Grows a minimum spanning tree from start, always taking the cheapest edge
// that leaves the tree. A vertex is still outside the tree while it is in the heap.
// Written for undirected graphs. If the graph is not connected only the
// component of start is spanned and the message says so.
void Prim::run(const Graph& graph, int start, AlgorithmState& state)
{
	state.reset();

	selectedEdgeCount = 0;
	totalCost = 0;
	heap.clear();

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		key[i] = INF;
		parentEdge[i] = -1;
	}

	for (int i = 0; i < MAX_VERTICES - 1; i++)
	{
		selectedEdges[i] = -1;
	}

	state.completed = true;

	if (!graph.isValidVertex(start))
	{
		state.success = false;
		state.message = "Prim needs a valid start vertex";
		return;
	}

	int vertexCount = graph.getVertexCount();

	key[start] = 0;

	for (int v = 0; v < vertexCount; v++)
	{
		heap.insert(v, key[v]);
	}

	int treeSize = 0;

	while (!heap.isEmpty())
	{
		HeapNode best = heap.extractMin();

		if (best.key == INF)
		{
			break;  // everything left is unreachable
		}

		int vertex = best.vertexId;
		treeSize++;

		state.currentVertex = vertex;
		state.vertexStates[vertex] = AlgorithmState::VERTEX_ACCEPTED;

		if (parentEdge[vertex] != -1)
		{
			selectedEdges[selectedEdgeCount] = parentEdge[vertex];
			selectedEdgeCount++;
			totalCost += key[vertex];
			state.edgeStates[parentEdge[vertex]] = AlgorithmState::EDGE_ACCEPTED;
		}

		const AdjNode* node = graph.getNeighbours(vertex);

		while (node != NULL)
		{
			int next = node->vertexId;
			int weight = graph.getEdge(node->edgeId)->weight;

			if (heap.contains(next) && weight < key[next])
			{
				key[next] = weight;
				parentEdge[next] = node->edgeId;
				heap.decreaseKey(next, weight);
				state.vertexStates[next] = AlgorithmState::VERTEX_FRONTIER;
			}

			node = node->next;
		}
	}

	// Edges inside the tree that were not chosen would form a cycle
	for (int e = 0; e < graph.getEdgeCount(); e++)
	{
		const Edge* edge = graph.getEdge(e);

		if (state.edgeStates[e] == AlgorithmState::EDGE_UNVISITED &&
			state.vertexStates[edge->from] == AlgorithmState::VERTEX_ACCEPTED &&
			state.vertexStates[edge->to] == AlgorithmState::VERTEX_ACCEPTED)
		{
			state.edgeStates[e] = AlgorithmState::EDGE_REJECTED;
		}
	}

	state.currentVertex = -1;
	state.success = true;

	if (treeSize < vertexCount)
	{
		state.message = "Graph is not connected: tree spans only " + intToString(treeSize) + " of " + intToString(vertexCount) + " vertices";
	}
	else
	{
		state.message = "Minimum spanning tree built, total cost " + intToString(totalCost);
	}
}

// INF (1000000000) means the vertex was never reached
int Prim::getKey(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return INF;
	}

	return key[vertex];
}

int Prim::getParentEdge(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return -1;
	}

	return parentEdge[vertex];
}

int Prim::getSelectedEdgeCount() const
{
	return selectedEdgeCount;
}

// Selected edges are listed in the order Prim added them
int Prim::getSelectedEdge(int index) const
{
	if (index < 0 || index >= selectedEdgeCount)
	{
		return -1;
	}

	return selectedEdges[index];
}

int Prim::getTotalCost() const
{
	return totalCost;
}
