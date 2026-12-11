#include "Kruskal.h"

void Kruskal::run(const Graph& graph, AlgorithmState& state)
{
	// Reset everything
	state.reset();

	sortedEdgeCount = 0;
	selectedEdgeCount = 0;
	totalCost = 0;

	for (int i = 0; i < MAX_EDGES; i++)
	{
		selectedEdges[i] = -1;
		sortedEdges[i] = -1;
	}

	sets.initialize(graph.getVertexCount());

	// Validate the graph
	if (graph.getVertexCount() == 0)
	{
		state.message = "Graph is empty";
		state.completed = true;
		return;
	}

	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		if (graph.getEdge(i)->directed)
		{
			state.message = "Kruskal's algorithm requires an undirected graph";
			state.completed = true;
			return;
		}
	}

	// Store edge IDs
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		sortedEdges[sortedEdgeCount++] = i;
	}

	// Sort edges according to their weights
	mergeSort(graph, 0, sortedEdgeCount - 1);

	// Process the sorted edges
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		// Stop when the MST is complete
		if (selectedEdgeCount == graph.getVertexCount() - 1)
		{
			break;
		}

		int edgeId = sortedEdges[i];
		const Edge* edge = graph.getEdge(edgeId);

		int u = edge->from;
		int v = edge->to;

		state.currentEdge = edgeId;
		state.edgeStates[edgeId] = AlgorithmState::EDGE_CURRENT;

		// Check whether accepting the edge forms a cycle
		if (!sets.isConnected(u, v))
		{
			// Merge the two components
			sets.unite(u, v);

			// Include the edge in the MST
			selectedEdges[selectedEdgeCount++] = edgeId;
			totalCost += edge->weight;

			state.edgeStates[edgeId] = AlgorithmState::EDGE_ACCEPTED;

			state.vertexStates[u] = AlgorithmState::VERTEX_ACCEPTED;
			state.vertexStates[v] = AlgorithmState::VERTEX_ACCEPTED;
		}
		else
		{
			// Reject the edge because it forms a cycle
			state.edgeStates[edgeId] = AlgorithmState::EDGE_REJECTED;
		}
	}

	// Validate the MST
	if (selectedEdgeCount == graph.getVertexCount() - 1)
	{
		state.success = true;
		state.message = "Minimum spanning tree constructed successfully";

		for (int i = 0; i < graph.getVertexCount(); i++)
		{
			state.vertexStates[i] = AlgorithmState::VERTEX_ACCEPTED;
		}
	}
	else
	{
		state.success = false;
		state.message = "Graph is disconnected. Minimum spanning tree is impossible";
	}

	// Finish execution
	state.currentVertex = -1;
	state.currentEdge = -1;
	state.completed = true;
}

int Kruskal::getSortedEdgeCount() const
{
	return sortedEdgeCount;
}

int Kruskal::getSortedEdge(int index) const
{
	if (index < 0 || index >= sortedEdgeCount)
	{
		return -1;
	}

	return sortedEdges[index];
}

int Kruskal::getSelectedEdgeCount() const
{
	return selectedEdgeCount;
}

int Kruskal::getSelectedEdge(int index) const
{
	if (index < 0 || index >= selectedEdgeCount)
	{
		return -1;
	}

	return selectedEdges[index];
}

int Kruskal::getTotalCost() const
{
	return totalCost;
}

int Kruskal::getComponentCount() const
{
	return sets.getComponentCount();
}

void Kruskal::mergeSort(const Graph& graph, int left, int right)
{
	if (left >= right)
	{
		return;
	}

	int mid = (left + right) / 2;

	mergeSort(graph, left, mid);
	mergeSort(graph, mid + 1, right);

	merge(graph, left, mid, right);
}

void Kruskal::merge(const Graph& graph, int left, int mid, int right)
{
	int temp[MAX_EDGES];

	int i = left;
	int j = mid + 1;
	int k = left;

	// Merge both sorted halves
	while (i <= mid && j <= right)
	{
		if (graph.getEdge(sortedEdges[i])->weight <= graph.getEdge(sortedEdges[j])->weight)
		{
			temp[k++] = sortedEdges[i++];
		}
		else
		{
			temp[k++] = sortedEdges[j++];
		}
	}

	// Copy remaining edges from the left half
	while (i <= mid)
	{
		temp[k++] = sortedEdges[i++];
	}

	// Copy remaining edges from the right half
	while (j <= right)
	{
		temp[k++] = sortedEdges[j++];
	}

	// Copy sorted edges back
	for (int index = left; index <= right; index++)
	{
		sortedEdges[index] = temp[index];
	}
}