#include "BFS.h"

void BFS::run(const Graph& graph, int start, AlgorithmState& state)
{
	state.reset();

	front = 0;
	rear = 0;
	traversalCount = 0;

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		parent[i] = -1;
		parentEdge[i] = -1;
		traversalOrder[i] = -1;
	}

	// Validate starting vertex
	if (!graph.isValidVertex(start))
	{
		state.message = "Invalid starting vertex";
		state.completed = true;
		return;
	}

	// Enqueue starting vertex
	queue[rear++] = start;
	state.vertexStates[start] = AlgorithmState::VERTEX_FRONTIER;

	while (front < rear)
	{
		// Dequeue current vertex
		int vertex = queue[front++];

		state.currentVertex = vertex;
		state.vertexStates[vertex] = AlgorithmState::VERTEX_CURRENT;

		traversalOrder[traversalCount++] = vertex;

		// Explore adjacent vertices
		const AdjNode* curr = graph.getNeighbours(vertex);

		while (curr != NULL)
		{
			int neighbour = curr->vertexId;

			state.currentEdge = curr->edgeId;

			if (state.vertexStates[neighbour] == AlgorithmState::VERTEX_UNVISITED)
			{
				queue[rear++] = neighbour;

				state.vertexStates[neighbour] = AlgorithmState::VERTEX_FRONTIER;

				parent[neighbour] = vertex;
				parentEdge[neighbour] = curr->edgeId;

				state.edgeStates[curr->edgeId] = AlgorithmState::EDGE_ACCEPTED;
			}

			curr = curr->next;
		}

		// Mark current vertex as processed
		state.vertexStates[vertex] = AlgorithmState::VERTEX_VISITED;
	}

	state.currentVertex = -1;
	state.currentEdge = -1;

	state.completed = true;
	state.success = true;
	state.message = "BFS completed successfully";
}

int BFS::getTraversalCount() const
{
	return traversalCount;
}

int BFS::getTraversalVertex(int index) const
{
	if (index < 0 || index >= traversalCount)
	{
		return -1;
	}

	return traversalOrder[index];
}

int BFS::getParent(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return -1;
	}

	return parent[vertex];
}

int BFS::getParentEdge(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return -1;
	}

	return parentEdge[vertex];
}

int BFS::getQueueSize() const
{
	return rear - front;
}

int BFS::getQueueVertex(int index) const
{
	if (index < 0 || index >= getQueueSize())
	{
		return -1;
	}

	return queue[front + index];
}