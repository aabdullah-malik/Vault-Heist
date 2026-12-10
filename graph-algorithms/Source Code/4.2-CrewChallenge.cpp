#include "4.2-CrewChallenge.h"

void CrewChallenge::reset(const Graph& graph)
{
	round = 0;
	mistakes = 0;
	finished = false;
	startRound(graph);

	// Keep the real algorithm's split of the first crew (colour 0/1 becomes Team 1/2).
	for (int i = 0; i < MAX_VERTICES; i++)
	{
		referenceTeam[i] = bipartite.getColor(i) + 1;
	}
}

// Runs the real algorithm once on the current graph. It is only the answer key:
// the player does the assigning, and we check the answer against the rule.
void CrewChallenge::startRound(const Graph& graph)
{
	AlgorithmState state;
	bipartite.run(graph, state);
	roundDone = false;
	reason = "";
	for (int i = 0; i < MAX_VERTICES; i++)
	{
		team[i] = 0;
	}
}

void CrewChallenge::startNextRound(const Graph& graph)
{
	round++;
	startRound(graph);
}

void CrewChallenge::cycleTeam(int vertex)
{
	if (finished || roundDone || vertex < 0 || vertex >= MAX_VERTICES)
	{
		return;
	}
	team[vertex] = (team[vertex] + 1) % 3;
}

// The rule: everybody is on Team 1 or Team 2, and for every edge (u, v) the two ends are on different teams.
bool CrewChallenge::isValidTwoGroups(const Graph& graph, const int* team)
{
	for (int v = 0; v < graph.getVertexCount(); v++)
	{
		if (team[v] != 1 && team[v] != 2)
		{
			return false;
		}
	}
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		const Edge* edge = graph.getEdge(i);
		if (team[edge->from] == team[edge->to])
		{
			return false;
		}
	}
	return true;
}

// An odd cycle is the proof that a graph is not bipartite. We accept the player's selection when
//   1. it has an odd number of edges (at least 3),
//   2. every vertex it touches has exactly 2 selected edges (so it is a loop, with no branches), and
//   3. the touched vertices are all connected (so it is ONE loop, not two separate ones).
bool CrewChallenge::isOddCycle(const Graph& graph, const bool* selectedEdges)
{
	int degree[MAX_VERTICES];
	for (int i = 0; i < MAX_VERTICES; i++)
	{
		degree[i] = 0;
	}
	int edgeCount = 0;
	int first = -1;
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		if (selectedEdges[i])
		{
			const Edge* edge = graph.getEdge(i);
			degree[edge->from]++;
			degree[edge->to]++;
			edgeCount++;
			if (first == -1)
			{
				first = edge->from;
			}
		}
	}
	if (edgeCount < 3 || edgeCount % 2 == 0)
	{
		return false;
	}
	int touched = 0;
	for (int v = 0; v < graph.getVertexCount(); v++)
	{
		if (degree[v] != 0 && degree[v] != 2)
		{
			return false;
		}
		if (degree[v] == 2)
		{
			touched++;
		}
	}
	// Walk along selected edges from one touched vertex; a single loop reaches every touched vertex.
	bool seen[MAX_VERTICES];
	int stack[MAX_VERTICES];
	for (int i = 0; i < MAX_VERTICES; i++)
	{
		seen[i] = false;
	}
	int top = 0;
	int reached = 1;
	stack[top++] = first;
	seen[first] = true;
	while (top > 0)
	{
		int vertex = stack[--top];
		for (int i = 0; i < graph.getEdgeCount(); i++)
		{
			if (!selectedEdges[i])
			{
				continue;
			}
			const Edge* edge = graph.getEdge(i);
			int next = -1;
			if (edge->from == vertex)
			{
				next = edge->to;
			}
			else if (edge->to == vertex)
			{
				next = edge->from;
			}
			if (next != -1 && !seen[next])
			{
				seen[next] = true;
				reached++;
				stack[top++] = next;
			}
		}
	}
	return reached == touched;
}

// "Submit teams": correct when the assignment satisfies the rule.
bool CrewChallenge::submitTeams(const Graph& graph)
{
	if (finished || roundDone)
	{
		return false;
	}
	for (int v = 0; v < graph.getVertexCount(); v++)
	{
		if (team[v] == 0)
		{
			reason = "Assign every crew member to a team first.";
			return false; // not a mistake: the answer was not complete yet
		}
	}
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		if (isConflict(graph, i))
		{
			const Edge* edge = graph.getEdge(i);
			mistakes++;
			reason = graph.getVertex(edge->from)->label + " and " + graph.getVertex(edge->to)->label + " are linked but share a team.";
			return false;
		}
	}
	roundDone = true;
	reason = "";
	return true;
}

// "Not bipartite": correct only when the graph really cannot be split AND the player proved it with an odd cycle.
bool CrewChallenge::declareNotBipartite(const Graph& graph, const bool* selectedEdges)
{
	if (finished || roundDone)
	{
		return false;
	}
	if (bipartite.isBipartite())
	{
		mistakes++;
		reason = "This crew CAN be split into two teams.";
		return false;
	}
	if (!isOddCycle(graph, selectedEdges))
	{
		mistakes++;
		reason = "Prove it: click the streets of one odd cycle, then press Not bipartite.";
		return false;
	}
	finished = true;
	reason = "";
	return true;
}

int CrewChallenge::getTeam(int vertex) const
{
	return vertex >= 0 && vertex < MAX_VERTICES ? team[vertex] : 0;
}

int CrewChallenge::getTeamSize(const Graph& graph, int whichTeam) const
{
	int count = 0;
	for (int v = 0; v < graph.getVertexCount(); v++)
	{
		if (team[v] == whichTeam)
		{
			count++;
		}
	}
	return count;
}

// The index-th member of a team (whichTeam 0 = not assigned yet).
int CrewChallenge::getTeamVertex(const Graph& graph, int whichTeam, int index) const
{
	int count = 0;
	for (int v = 0; v < graph.getVertexCount(); v++)
	{
		if (team[v] == whichTeam)
		{
			if (count == index)
			{
				return v;
			}
			count++;
		}
	}
	return -1;
}

// An edge is in conflict when both its ends are assigned to the same team.
bool CrewChallenge::isConflict(const Graph& graph, int edge) const
{
	if (!graph.isValidEdge(edge))
	{
		return false;
	}
	const Edge* e = graph.getEdge(edge);
	return team[e->from] != 0 && team[e->from] == team[e->to];
}

int CrewChallenge::getConflictCount(const Graph& graph) const
{
	int count = 0;
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		if (isConflict(graph, i))
		{
			count++;
		}
	}
	return count;
}

int CrewChallenge::getRound() const
{
	return round;
}

int CrewChallenge::getProgress() const
{
	return round + (finished ? 1 : 0);
}

int CrewChallenge::getMistakes() const
{
	return mistakes;
}

bool CrewChallenge::isRoundDone() const
{
	return roundDone;
}

bool CrewChallenge::isFinished() const
{
	return finished;
}

bool CrewChallenge::isBipartite() const
{
	return bipartite.isBipartite();
}

const string& CrewChallenge::getReason() const
{
	return reason;
}

int CrewChallenge::getReferenceTeam(int vertex) const
{
	return vertex >= 0 && vertex < MAX_VERTICES ? referenceTeam[vertex] : 0;
}
