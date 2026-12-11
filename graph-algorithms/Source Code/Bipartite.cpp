#include "Bipartite.h"
#include "NumberToString.h"

Bipartite::Bipartite()
{
	front = 0;
	rear = 0;
	bipartite = true;
	conflictEdge = -1;

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		color[i] = -1;
		queue[i] = -1;
	}
}

// Two-colours the graph with BFS (colours 0 and 1, -1 = not coloured yet).
// Every component is started separately. If an edge joins two vertices with
// the same colour, the graph has an odd cycle and is not bipartite.
void Bipartite::run(const Graph& graph, AlgorithmState& state)
{
	state.reset();

	front = 0;
	rear = 0;
	bipartite = true;
	conflictEdge = -1;

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		color[i] = -1;
		queue[i] = -1;
	}

	int vertexCount = graph.getVertexCount();

	for (int start = 0; start < vertexCount && bipartite; start++)
	{
		if (color[start] != -1)
		{
			continue;
		}

		color[start] = 0;
		state.vertexStates[start] = AlgorithmState::VERTEX_FRONTIER;
		queue[rear] = start;
		rear++;

		while (front < rear && bipartite)
		{
			int vertex = queue[front];
			front++;

			state.currentVertex = vertex;
			state.vertexStates[vertex] = AlgorithmState::VERTEX_CURRENT;

			const AdjNode* node = graph.getNeighbours(vertex);

			while (node != NULL)
			{
				int next = node->vertexId;
				int edge = node->edgeId;

				if (color[next] == -1)
				{
					color[next] = 1 - color[vertex];
					state.vertexStates[next] = AlgorithmState::VERTEX_FRONTIER;
					state.edgeStates[edge] = AlgorithmState::EDGE_ACCEPTED;
					queue[rear] = next;
					rear++;
				}
				else if (color[next] == color[vertex])
				{
					// Both ends got the same colour: not bipartite
					bipartite = false;
					conflictEdge = edge;
					state.currentEdge = edge;
					state.edgeStates[edge] = AlgorithmState::EDGE_REJECTED;
					state.vertexStates[vertex] = AlgorithmState::VERTEX_REJECTED;
					state.vertexStates[next] = AlgorithmState::VERTEX_REJECTED;
					break;
				}

				node = node->next;
			}

			if (bipartite)
			{
				state.vertexStates[vertex] = AlgorithmState::VERTEX_VISITED;
			}
		}
	}

	state.completed = true;
	state.success = true;

	if (bipartite)
	{
		state.currentVertex = -1;
		state.message = "Graph is bipartite: two groups found";
	}
	else
	{
		const Edge* edge = graph.getEdge(conflictEdge);
		state.message = "Not bipartite: " + graph.getVertex(edge->from)->label + " and " + graph.getVertex(edge->to)->label + " are linked but got the same group";
	}
}

// 0 or 1 once coloured, -1 if the vertex was never coloured
int Bipartite::getColor(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return -1;
	}

	return color[vertex];
}

// Vertices still waiting in the queue (0 after a full run)
int Bipartite::getQueueSize() const
{
	return rear - front;
}

int Bipartite::getQueueVertex(int index) const
{
	if (index < 0 || index >= rear - front)
	{
		return -1;
	}

	return queue[front + index];
}

bool Bipartite::isBipartite() const
{
	return bipartite;
}

// Id of an edge whose two ends have the same colour, or -1
int Bipartite::getConflictEdge() const
{
	return conflictEdge;
}
