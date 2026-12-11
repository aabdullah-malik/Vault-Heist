#include "Dijkstra.h"

void Dijkstra::run(const Graph& graph, int source, AlgorithmState& state)
{
	// Reset everything
	state.reset();
	heap.clear();

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		distance[i] = INF;
		parentEdge[i] = -1;
	}

	// Validate the source vertex
	if (!graph.isValidVertex(source))
	{
		state.message = "Invalid source vertex";
		state.completed = true;
		return;
	}

	// Check for negative edge weights
	if (graph.hasNegativeWeight())
	{
		state.message = "Dijkstra does not support negative edge weights";
		state.completed = true;
		return;
	}

	// Initialize the source vertex
	distance[source] = 0;
	heap.insert(source, 0);

	state.vertexStates[source] = AlgorithmState::VERTEX_FRONTIER;

	// Process the MinHeap
	while (!heap.isEmpty())
	{
		HeapNode node = heap.extractMin();
		int curr = node.vertexId;

		state.currentVertex = curr;
		state.vertexStates[curr] = AlgorithmState::VERTEX_CURRENT;

		// Explore adjacent vertices
		const AdjNode* temp = graph.getNeighbours(curr);

		while (temp != NULL)
		{
			int neighbor = temp->vertexId;
			int edgeId = temp->edgeId;

			const Edge* edge = graph.getEdge(edgeId);

			state.currentEdge = edgeId;

			// Relax the edge
			if (state.vertexStates[neighbor] != AlgorithmState::VERTEX_VISITED)
			{
				long long newDistance = (long long)distance[curr] + edge->weight;

				if (newDistance < distance[neighbor])
				{
					distance[neighbor] = (int)newDistance;
					parentEdge[neighbor] = edgeId;

					// Update the MinHeap
					if (heap.contains(neighbor))
					{
						heap.decreaseKey(neighbor, distance[neighbor]);
					}
					else
					{
						heap.insert(neighbor, distance[neighbor]);
					}

					state.vertexStates[neighbor] = AlgorithmState::VERTEX_FRONTIER;
				}
			}

			temp = temp->next;
		}

		// Mark the current vertex as processed
		state.vertexStates[curr] = AlgorithmState::VERTEX_VISITED;
	}

	// Highlight the shortest path tree
	for (int i = 0; i < graph.getVertexCount(); i++)
	{
		if (parentEdge[i] != -1)
		{
			state.edgeStates[parentEdge[i]] = AlgorithmState::EDGE_ACCEPTED;
		}
	}

	// Finish execution
	state.currentVertex = -1;
	state.currentEdge = -1;

	state.completed = true;
	state.success = true;
	state.message = "Dijkstra completed successfully";
}

int Dijkstra::getDistance(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return INF;
	}

	return distance[vertex];
}

int Dijkstra::getParentEdge(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return -1;
	}

	return parentEdge[vertex];
}