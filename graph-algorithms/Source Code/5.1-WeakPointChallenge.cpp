#include "5.1-WeakPointChallenge.h"
#include "NumberToString.h"

void WeakPointChallenge::reset(const Graph& graph)
{
	round = 0;
	mistakes = 0;
	finished = false;
	startRound(graph);
}

// Runs the real algorithm once. It is the answer key, and its DFS numbers are shown to the player.
void WeakPointChallenge::startRound(const Graph& graph)
{
	AlgorithmState state;
	lowLink.findArticulationPoints(graph, state); // one DFS gives bridges, cut vertices, discovery and low
	roundDone = false;
	reason = "";
}

void WeakPointChallenge::startNextRound(const Graph& graph)
{
	round++;
	startRound(graph);
}

// Number of connected pieces, ignoring one vertex and/or one edge (pass -1 to ignore nothing).
// Plain depth-first search with an explicit stack.
int WeakPointChallenge::countComponents(const Graph& graph, int skipVertex, int skipEdge)
{
	bool seen[MAX_VERTICES];
	int stack[MAX_VERTICES];
	for (int i = 0; i < MAX_VERTICES; i++)
	{
		seen[i] = false;
	}
	int pieces = 0;
	for (int start = 0; start < graph.getVertexCount(); start++)
	{
		if (start == skipVertex || seen[start])
		{
			continue;
		}
		pieces++;
		int top = 0;
		stack[top++] = start;
		seen[start] = true;
		while (top > 0)
		{
			int vertex = stack[--top];
			const AdjNode* node = graph.getNeighbours(vertex);
			while (node != NULL)
			{
				if (node->vertexId != skipVertex && node->edgeId != skipEdge && !seen[node->vertexId])
				{
					seen[node->vertexId] = true;
					stack[top++] = node->vertexId;
				}
				node = node->next;
			}
		}
	}
	return pieces;
}

// A bridge: removing the street leaves MORE pieces than before.
bool WeakPointChallenge::isBridgeByRemoval(const Graph& graph, int edge)
{
	return countComponents(graph, -1, edge) > countComponents(graph, -1, -1);
}

// An articulation point: removing the district (and its streets) leaves MORE pieces than before.
bool WeakPointChallenge::isArticulationByRemoval(const Graph& graph, int vertex)
{
	return countComponents(graph, vertex, -1) > countComponents(graph, -1, -1);
}

// The selection must be exactly the set of bridges: none missing, none extra.
bool WeakPointChallenge::isCorrectBridgeSelection(const Graph& graph, const bool* selectedEdges)
{
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		if (selectedEdges[i] != isBridgeByRemoval(graph, i))
		{
			return false;
		}
	}
	return true;
}

bool WeakPointChallenge::isCorrectArticulationSelection(const Graph& graph, const bool* selectedVertices)
{
	for (int v = 0; v < graph.getVertexCount(); v++)
	{
		if (selectedVertices[v] != isArticulationByRemoval(graph, v))
		{
			return false;
		}
	}
	return true;
}

// "Submit": round 1 checks the selected streets, round 2 checks the selected districts.
bool WeakPointChallenge::submit(const Graph& graph, const bool* selectedEdges, const bool* selectedVertices)
{
	if (finished || roundDone)
	{
		return false;
	}
	int count = round == 0 ? graph.getEdgeCount() : graph.getVertexCount();
	const bool* selected = round == 0 ? selectedEdges : selectedVertices;
	int chosen = 0, missed = 0, wrong = 0;
	for (int i = 0; i < count; i++)
	{
		bool weak = round == 0 ? isBridgeByRemoval(graph, i) : isArticulationByRemoval(graph, i);
		if (selected[i])
		{
			chosen++;
			if (!weak)
			{
				wrong++;
			}
		}
		else if (weak)
		{
			missed++;
		}
	}
	if (chosen == 0)
	{
		reason = round == 0 ? "Click the streets you think are bridges first." : "Click the districts you think are cut points first.";
		return false; // not a mistake: nothing was answered yet
	}
	if (missed == 0 && wrong == 0)
	{
		reason = "";
		if (round == 0)
		{
			roundDone = true;
		}
		else
		{
			finished = true;
		}
		return true;
	}
	mistakes++;
	reason = "Not quite: " + intToString(missed) + " missed, " + intToString(wrong) + " chosen that " + (round == 0 ? "are not bridges." : "are not cut points.");
	return false;
}

int WeakPointChallenge::getDiscovery(int vertex) const
{
	return lowLink.getDiscovery(vertex);
}

int WeakPointChallenge::getLow(int vertex) const
{
	return lowLink.getLow(vertex);
}

bool WeakPointChallenge::isKeyBridge(int edge) const
{
	return lowLink.isBridge(edge);
}

bool WeakPointChallenge::isKeyArticulationPoint(int vertex) const
{
	return lowLink.isArticulationPoint(vertex);
}

int WeakPointChallenge::getRound() const
{
	return round;
}

int WeakPointChallenge::getProgress() const
{
	return round + (finished ? 1 : 0);
}

int WeakPointChallenge::getMistakes() const
{
	return mistakes;
}

bool WeakPointChallenge::isRoundDone() const
{
	return roundDone;
}

bool WeakPointChallenge::isFinished() const
{
	return finished;
}

const string& WeakPointChallenge::getReason() const
{
	return reason;
}
