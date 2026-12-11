#include "TopologicalSort.h"

void TopologicalSort::run(const Graph& graph, AlgorithmState& state)
{
	state.reset();

	front = 0;
	rear = 0;
	orderCount = 0;

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		order[i] = -1;
		inDegree[i] = 0;
	}

	cycleDetected = false;

	// Validate the graph
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		if (!graph.getEdge(i)->directed)
		{
			state.message = "Topological sorting requires a directed graph";
			state.completed = true;
			return;
		}
	}

	// Calculate in-degrees
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		int V = graph.getEdge(i)->to;
		inDegree[V]++;
	}

	// Initialize the queue
	// Insert all vertices having indegree 0 into a queue
	for (int i = 0; i < graph.getVertexCount(); i++)
	{
		if (inDegree[i] == 0)
		{
			queue[rear++] = i;
			state.vertexStates[i] = AlgorithmState::VERTEX_FRONTIER;
		}
	}

	// Process the queue
	while (front < rear)
	{
		int curr = queue[front++];
		state.currentVertex = curr;

		state.vertexStates[curr] = AlgorithmState::VERTEX_CURRENT;
		order[orderCount++] = curr;

		const AdjNode* temp = graph.getNeighbours(curr);

		while (temp != NULL)
		{
			int neighbor = temp->vertexId;

			state.currentEdge = temp->edgeId;

			inDegree[neighbor]--;

			if (inDegree[neighbor] == 0)
			{
				queue[rear++] = neighbor;
				state.vertexStates[neighbor] = AlgorithmState::VERTEX_FRONTIER;
			}

			temp = temp->next;
		}

		state.vertexStates[curr] = AlgorithmState::VERTEX_VISITED;
	}

	// Detect a cycle
	if (orderCount < graph.getVertexCount())
	{
		cycleDetected = true;
		state.success = false;
		state.message = "Directed cycle detected. Topological sorting is impossible";
	}
	else
	{
		state.success = true;
		state.message = "Topological sorting completed successfully";
	}

	state.currentVertex = -1;
	state.currentEdge = -1;

	state.completed = true;
}

int TopologicalSort::getInDegree(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return -1;
	}

	return inDegree[vertex];
}

int TopologicalSort::getQueueSize() const
{
	return rear - front;
}

int TopologicalSort::getQueueVertex(int index) const
{
	if (index < 0 || index >= getQueueSize())
	{
		return -1;
	}

	return queue[front + index];
}

int TopologicalSort::getOrderCount() const
{
	return orderCount;
}

int TopologicalSort::getOrderVertex(int index) const
{
	if (index < 0 || index >= orderCount)
	{
		return -1;
	}

	return order[index];
}

bool TopologicalSort::hasCycle() const
{
	return cycleDetected;
}