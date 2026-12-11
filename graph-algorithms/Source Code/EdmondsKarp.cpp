#include "EdmondsKarp.h"

void EdmondsKarp::run(const Graph& graph, int source, int sink, AlgorithmState& state)
{
	// Reset everything
	state.reset();

	residualEdgeCount = 0;
	maxFlow = 0;
	minCutCapacity = 0;

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		head[i] = -1;
		parentEdge[i] = -1;
		reachable[i] = false;
	}

	// Validate source and sink
	if (!graph.isValidVertex(source) || !graph.isValidVertex(sink) || source == sink)
	{
		state.message = "Invalid source or sink";
		state.completed = true;
		return;
	}

	// Validate the graph
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		const Edge* edge = graph.getEdge(i);

		if (!edge->directed || edge->capacity < 0)
		{
			state.message = "Invalid flow network";
			state.completed = true;
			return;
		}
	}

	// Construct the residual network
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		const Edge* edge = graph.getEdge(i);

		addResidualEdge(edge->from, edge->to, edge->capacity);
	}

	// Find augmenting paths
	while (bfs(source, sink))
	{
		// Initialize bottleneck with the last edge's capacity
		int pathFlow = residualEdges[parentEdge[sink]].capacity;

		// Find the bottleneck capacity
		int curr = sink;

		// Start traversing backwards from the sink
		while (curr != source)
		{
			int edgeId = parentEdge[curr];

			if (residualEdges[edgeId].capacity < pathFlow)
			{
				pathFlow = residualEdges[edgeId].capacity;
			}

			int reverseId = residualEdges[edgeId].reverse;
			curr = residualEdges[reverseId].to;
		}

		// Update forward and reverse residual capacities
		curr = sink;

		while (curr != source)
		{
			int edgeId = parentEdge[curr];
			int reverseId = residualEdges[edgeId].reverse;

			residualEdges[edgeId].capacity -= pathFlow;
			residualEdges[reverseId].capacity += pathFlow;

			state.currentVertex = curr;
			state.currentEdge = edgeId / 2;

			curr = residualEdges[reverseId].to;
		}

		// Increase total flow
		maxFlow += pathFlow;
	}

	// Calculate the minimum cut
	calculateMinCut(graph);

	// Update vertex states
	for (int i = 0; i < graph.getVertexCount(); i++)
	{
		if (reachable[i])
		{
			state.vertexStates[i] = AlgorithmState::VERTEX_ACCEPTED;
		}
		else
		{
			state.vertexStates[i] = AlgorithmState::VERTEX_VISITED;
		}
	}

	// Highlight edges carrying flow
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		if (getEdgeFlow(i) > 0)
		{
			state.edgeStates[i] = AlgorithmState::EDGE_ACCEPTED;
		}
	}

	// Verify max-flow min-cut equality
	if (maxFlow == minCutCapacity)
	{
		state.success = true;
		state.message = "Maximum flow calculated successfully";
	}
	else
	{
		state.success = false;
		state.message = "Maximum flow validation failed";
	}

	// Finish execution
	state.currentVertex = -1;
	state.currentEdge = -1;
	state.completed = true;
}

void EdmondsKarp::addResidualEdge(int from, int to, int capacity)
{
	int forwardId = residualEdgeCount++;
	int reverseId = residualEdgeCount++;

	// Create the forward residual edge
	residualEdges[forwardId].to = to;
	residualEdges[forwardId].capacity = capacity;
	residualEdges[forwardId].reverse = reverseId;
	residualEdges[forwardId].next = head[from];  // Connects the new edge to the previous first edge

	head[from] = forwardId;

	// Create the reverse residual edge
	residualEdges[reverseId].to = from;
	residualEdges[reverseId].capacity = 0;
	residualEdges[reverseId].reverse = forwardId;
	residualEdges[reverseId].next = head[to];

	head[to] = reverseId;
}

bool EdmondsKarp::bfs(int source, int sink)
{
	int front = 0;
	int rear = 0;

	// Reset BFS information
	for (int i = 0; i < MAX_VERTICES; i++)
	{
		parentEdge[i] = -1;
		reachable[i] = false;
	}

	// Enqueue source
	queue[rear++] = source;
	reachable[source] = true;

	while (front < rear)
	{
		int curr = queue[front++];

		// Traverse residual adjacency list
		int edgeId = head[curr];  // gives the first outgoing residual edge of the current vertex

		while (edgeId != -1)
		{
			int neighbor = residualEdges[edgeId].to;

			// Only traverse edges with available capacity
			if (!reachable[neighbor] && residualEdges[edgeId].capacity > 0)
			{
				reachable[neighbor] = true;
				parentEdge[neighbor] = edgeId;

				queue[rear++] = neighbor;

				// Augmenting path found
				if (neighbor == sink)
				{
					return true;
				}
			}

			edgeId = residualEdges[edgeId].next;
		}
	}

	// No augmenting path exists
	return false;
}

void EdmondsKarp::calculateMinCut(const Graph& graph)
{
	minCutCapacity = 0;

	// Examine original graph edges
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		const Edge* edge = graph.getEdge(i);

		// Edge crosses from source side to sink side
		if (reachable[edge->from] && !reachable[edge->to])
		{
			minCutCapacity += edge->capacity;
		}
	}
}

int EdmondsKarp::getMaxFlow() const
{
	return maxFlow;
}

int EdmondsKarp::getMinCutCapacity() const
{
	return minCutCapacity;
}

int EdmondsKarp::getEdgeFlow(int edgeId) const
{
	if (edgeId < 0 || edgeId >= residualEdgeCount / 2)
	{
		return -1;
	}

	return residualEdges[edgeId * 2 + 1].capacity;
}

int EdmondsKarp::getResidualCapacity(int edgeId) const
{
	if (edgeId < 0 || edgeId >= residualEdgeCount / 2)
	{
		return -1;
	}

	return residualEdges[edgeId * 2].capacity;
}

bool EdmondsKarp::isReachable(int vertex) const
{
	if (vertex < 0 || vertex >= MAX_VERTICES)
	{
		return false;
	}

	return reachable[vertex];
}