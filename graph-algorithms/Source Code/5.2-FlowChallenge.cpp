#include "5.2-FlowChallenge.h"
#include "NumberToString.h"

void FlowChallenge::reset(const Graph& graph, int sourceVertex, int sinkVertex)
{
	source = sourceVertex;
	sink = sinkVertex;
	for (int i = 0; i < MAX_EDGES; i++)
	{
		flow[i] = 0;
	}
	pathLength = 0;
	totalFlow = 0;
	lastPush = 0;
	mistakes = 0;
	verified = false;
	finished = false;
	reason = "";
	historyCount = 0;

	// Run the real algorithm once: it is only the answer key (maximum flow, minimum cut).
	AlgorithmState state;
	key.run(graph, source, sink, state);
}

// Is there a street that lets flow go from "from" to "to"?
//   forward:  street from -> to with spare capacity (flow < capacity)
//   backward: street to -> from that carries flow (flow > 0): that flow can be taken back
// This is the residual network, written as a question about two chests.
// Returns the street id, or -1 if the step is not allowed.
int FlowChallenge::findStreet(const Graph& graph, int from, int to, bool& backward) const
{
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		const Edge* edge = graph.getEdge(i);
		if (edge->from == from && edge->to == to && flow[i] < edge->capacity)
		{
			backward = false;
			return i;
		}
	}
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		const Edge* edge = graph.getEdge(i);
		if (edge->from == to && edge->to == from && flow[i] > 0)
		{
			backward = true;
			return i;
		}
	}
	return -1;
}

// The rules a flow must obey: capacity limits and flow conservation.
bool FlowChallenge::isValidFlow(const Graph& graph, const int* flow, int source, int sink)
{
	int balance[MAX_VERTICES]; // flow in minus flow out, per vertex
	for (int i = 0; i < MAX_VERTICES; i++)
	{
		balance[i] = 0;
	}
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		const Edge* edge = graph.getEdge(i);
		if (flow[i] < 0 || flow[i] > edge->capacity)
		{
			return false; // outside the capacity limits
		}
		balance[edge->from] -= flow[i];
		balance[edge->to] += flow[i];
	}
	for (int v = 0; v < graph.getVertexCount(); v++)
	{
		if (v != source && v != sink && balance[v] != 0)
		{
			return false; // flow is created or lost inside the network
		}
	}
	return balance[sink] == -balance[source];
}

// Breadth-first search in the residual network: the first time we reach the sink, we have
// found the fewest edges an augmenting path can have. Returns -1 when there is no path at all.
int FlowChallenge::shortestAugmentingLength(const Graph& graph, const int* flow, int source, int sink)
{
	int distance[MAX_VERTICES];
	int queue[MAX_VERTICES];
	for (int i = 0; i < MAX_VERTICES; i++)
	{
		distance[i] = -1;
	}
	int front = 0, rear = 0;
	queue[rear++] = source;
	distance[source] = 0;
	while (front < rear)
	{
		int vertex = queue[front++];
		if (vertex == sink)
		{
			return distance[vertex];
		}
		for (int i = 0; i < graph.getEdgeCount(); i++)
		{
			const Edge* edge = graph.getEdge(i);
			// forward residual edge: from -> to while there is spare capacity
			if (edge->from == vertex && flow[i] < edge->capacity && distance[edge->to] == -1)
			{
				distance[edge->to] = distance[vertex] + 1;
				queue[rear++] = edge->to;
			}
			// reverse residual edge: to -> from while there is flow to take back
			if (edge->to == vertex && flow[i] > 0 && distance[edge->from] == -1)
			{
				distance[edge->from] = distance[vertex] + 1;
				queue[rear++] = edge->from;
			}
		}
	}
	return -1;
}

// The player clicks a chest. The first chest must be S; every next chest must be reachable by a
// legal step. When the path reaches T it must be a shortest augmenting path.
int FlowChallenge::choose(const Graph& graph, int vertex)
{
	if (finished || verified || !graph.isValidVertex(vertex))
	{
		return IGNORED;
	}
	if (pathLength == 0)
	{
		if (vertex != source)
		{
			reason = "A path always starts at the source S.";
			return IGNORED; // not a mistake: no step was taken yet
		}
		path[pathLength++] = vertex;
		reason = "";
		return STEP;
	}
	for (int i = 0; i < pathLength; i++)
	{
		if (path[i] == vertex)
		{
			reason = "That chest is already in the path.";
			return IGNORED;
		}
	}
	int last = path[pathLength - 1];
	bool backward = false;
	if (findStreet(graph, last, vertex, backward) < 0)
	{
		mistakes++;
		reason = "No spare capacity from " + graph.getVertex(last)->label + " to " + graph.getVertex(vertex)->label + ", and no flow from " + graph.getVertex(vertex)->label + " to " + graph.getVertex(last)->label + " to take back.";
		return MISTAKE;
	}
	path[pathLength++] = vertex;
	if (vertex != sink)
	{
		reason = "";
		return STEP;
	}
	// The path reached T. Edmonds-Karp only ever uses a path with the fewest edges.
	int shortest = shortestAugmentingLength(graph, flow, source, sink);
	if (pathLength - 1 != shortest)
	{
		mistakes++;
		reason = "A shorter augmenting path exists: it needs only " + intToString(shortest) + " edges. Edmonds-Karp always takes the fewest edges.";
		pathLength = 0;
		return MISTAKE;
	}
	pushPath(graph);
	return PUSHED;
}

// Pushes the bottleneck (the smallest spare amount along the path) and records the path.
void FlowChallenge::pushPath(const Graph& graph)
{
	int bottleneck = 1000000;
	for (int i = 0; i + 1 < pathLength; i++)
	{
		bool backward = false;
		int street = findStreet(graph, path[i], path[i + 1], backward);
		int spare = backward ? flow[street] : graph.getEdge(street)->capacity - flow[street];
		if (spare < bottleneck)
		{
			bottleneck = spare;
		}
	}
	if (historyCount < MAX_PATHS)
	{
		historyLength[historyCount] = pathLength;
		historyPush[historyCount] = bottleneck;
	}
	for (int i = 0; i + 1 < pathLength; i++)
	{
		bool backward = false;
		int street = findStreet(graph, path[i], path[i + 1], backward);
		flow[street] += backward ? -bottleneck : bottleneck; // a backward step takes flow back
		if (historyCount < MAX_PATHS)
		{
			history[historyCount][i] = path[i];
			historyBack[historyCount][i] = backward;
		}
	}
	if (historyCount < MAX_PATHS)
	{
		history[historyCount][pathLength - 1] = path[pathLength - 1];
		historyBack[historyCount][pathLength - 1] = false;
		historyCount++;
	}
	totalFlow += bottleneck;
	lastPush = bottleneck;
	pathLength = 0;
	reason = "";
}

// Throw away the half-built path (no penalty).
void FlowChallenge::clearPath()
{
	if (!finished && !verified)
	{
		pathLength = 0;
		reason = "";
	}
}

// "No more paths": correct only when there really is no augmenting path left.
// Then the flow must be a valid flow whose value equals the maximum flow (and so the minimum cut).
bool FlowChallenge::declareNoMorePaths(const Graph& graph)
{
	if (finished || verified)
	{
		return false;
	}
	pathLength = 0;
	if (shortestAugmentingLength(graph, flow, source, sink) != -1)
	{
		mistakes++;
		reason = "An augmenting path still exists. Look for spare capacity or flow to take back.";
		return false;
	}
	if (!isValidFlow(graph, flow, source, sink) || totalFlow != key.getMaxFlow())
	{
		mistakes++;
		reason = "The flow does not match the maximum flow.";
		return false;
	}
	verified = true;
	reason = "";
	return true;
}

// After the cut was shown, the player confirms and the level ends.
bool FlowChallenge::finish()
{
	if (!verified || finished)
	{
		return false;
	}
	finished = true;
	return true;
}

int FlowChallenge::getFlow(int edge) const
{
	return edge >= 0 && edge < MAX_EDGES ? flow[edge] : 0;
}

int FlowChallenge::getForwardResidual(const Graph& graph, int edge) const
{
	return graph.isValidEdge(edge) ? graph.getEdge(edge)->capacity - flow[edge] : 0;
}

int FlowChallenge::getBackwardResidual(int edge) const
{
	return getFlow(edge);
}

int FlowChallenge::getTotalFlow() const
{
	return totalFlow;
}

int FlowChallenge::getLastPush() const
{
	return lastPush;
}

int FlowChallenge::getPathLength() const
{
	return pathLength;
}

int FlowChallenge::getPathVertex(int index) const
{
	return index >= 0 && index < pathLength ? path[index] : -1;
}

int FlowChallenge::getPathStreet(const Graph& graph, int index, bool& backward) const
{
	if (index < 0 || index + 1 >= pathLength)
	{
		return -1;
	}
	return findStreet(graph, path[index], path[index + 1], backward);
}

int FlowChallenge::getMaxFlow() const
{
	return key.getMaxFlow();
}

int FlowChallenge::getMinCut() const
{
	return key.getMinCutCapacity();
}

bool FlowChallenge::isSourceSide(int vertex) const
{
	return key.isReachable(vertex);
}

// A street is in the minimum cut when it leads from the source side to the sink side.
bool FlowChallenge::isCutEdge(const Graph& graph, int edge) const
{
	if (!graph.isValidEdge(edge))
	{
		return false;
	}
	const Edge* e = graph.getEdge(edge);
	return key.isReachable(e->from) && !key.isReachable(e->to);
}

int FlowChallenge::getHistoryCount() const
{
	return historyCount;
}

int FlowChallenge::getHistoryLength(int p) const
{
	return p >= 0 && p < historyCount ? historyLength[p] : 0;
}

int FlowChallenge::getHistoryVertex(int p, int index) const
{
	return p >= 0 && p < historyCount && index >= 0 && index < historyLength[p] ? history[p][index] : -1;
}

bool FlowChallenge::isHistoryStepBackward(int p, int index) const
{
	return p >= 0 && p < historyCount && index >= 0 && index < historyLength[p] && historyBack[p][index];
}

int FlowChallenge::getHistoryPush(int p) const
{
	return p >= 0 && p < historyCount ? historyPush[p] : 0;
}

int FlowChallenge::getProgress() const
{
	return (verified ? 1 : 0) + (finished ? 1 : 0);
}

int FlowChallenge::getMistakes() const
{
	return mistakes;
}

bool FlowChallenge::isVerified() const
{
	return verified;
}

bool FlowChallenge::isFinished() const
{
	return finished;
}

const string& FlowChallenge::getReason() const
{
	return reason;
}
