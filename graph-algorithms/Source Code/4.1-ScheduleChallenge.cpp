#include "4.1-ScheduleChallenge.h"

void ScheduleChallenge::reset(const Graph& graph)
{
	round = 0;
	mistakes = 0;
	finished = false;
	startRound(graph);

	// Keep one valid order of the first plan, to show it as the reference answer.
	referenceCount = topo.getOrderCount();
	for (int i = 0; i < MAX_VERTICES; i++)
	{
		referenceOrder[i] = i < referenceCount ? topo.getOrderVertex(i) : -1;
	}
}

// Runs the real algorithm once on the current graph. It is only the answer key:
// the player does the scheduling, and we check every click against the rule.
void ScheduleChallenge::startRound(const Graph& graph)
{
	AlgorithmState state;
	topo.run(graph, state);
	orderCount = 0;
	roundDone = false;
	reason = "";
	for (int i = 0; i < MAX_VERTICES; i++)
	{
		order[i] = -1;
		scheduled[i] = false;
	}
}

void ScheduleChallenge::startNextRound(const Graph& graph)
{
	round++;
	startRound(graph);
}

// The rule, written exactly as in the specification: for every directed edge (u, v),
// u must appear before v. Here only the tasks scheduled so far are looked at,
// so a task that is scheduled while one of its prerequisites is still missing is rejected.
bool ScheduleChallenge::isValidPrefix(const Graph& graph, const int* order, int count)
{
	int position[MAX_VERTICES];
	for (int i = 0; i < MAX_VERTICES; i++)
	{
		position[i] = -1;
	}
	for (int i = 0; i < count; i++)
	{
		int vertex = order[i];
		if (!graph.isValidVertex(vertex) || position[vertex] != -1)
		{
			return false; // not a task, or scheduled twice
		}
		position[vertex] = i;
	}
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		const Edge* edge = graph.getEdge(i);
		if (!edge->directed)
		{
			continue;
		}
		if (position[edge->to] != -1 && (position[edge->from] == -1 || position[edge->from] >= position[edge->to]))
		{
			return false; // the task ran before something it depends on
		}
	}
	return true;
}

bool ScheduleChallenge::isValidOrder(const Graph& graph, const int* order, int count)
{
	return count == graph.getVertexCount() && isValidPrefix(graph, order, count);
}

// The player clicks a task. It is accepted only if the schedule stays valid.
bool ScheduleChallenge::choose(const Graph& graph, int vertex)
{
	if (finished || roundDone || !graph.isValidVertex(vertex) || scheduled[vertex])
	{
		return false;
	}
	order[orderCount] = vertex;
	if (isValidPrefix(graph, order, orderCount + 1))
	{
		scheduled[vertex] = true;
		orderCount++;
		reason = "";
		if (orderCount == graph.getVertexCount())
		{
			roundDone = true;
		}
		return true;
	}
	order[orderCount] = -1;
	mistakes++;
	reason = graph.getVertex(vertex)->label + " cannot start yet. It still waits for:";
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		const Edge* edge = graph.getEdge(i);
		if (edge->directed && edge->to == vertex && !scheduled[edge->from])
		{
			reason += " " + graph.getVertex(edge->from)->label;
		}
	}
	return false;
}

// "Impossible" is right exactly when the plan has a directed cycle (the answer key says so).
bool ScheduleChallenge::declareImpossible()
{
	if (finished)
	{
		return false;
	}
	if (topo.hasCycle())
	{
		finished = true;
		reason = "";
		return true;
	}
	mistakes++;
	reason = "A valid schedule exists, so it is not impossible.";
	return false;
}

// Kahn's algorithm keeps an in-degree for every task: how many of its prerequisites are not done yet.
int ScheduleChallenge::getRemainingInDegree(const Graph& graph, int vertex) const
{
	int count = 0;
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		const Edge* edge = graph.getEdge(i);
		if (edge->directed && edge->to == vertex && !scheduled[edge->from])
		{
			count++;
		}
	}
	return count;
}

// Kahn's queue: the tasks that are not scheduled yet and have in-degree 0.
int ScheduleChallenge::getReadyCount(const Graph& graph) const
{
	int count = 0;
	for (int v = 0; v < graph.getVertexCount(); v++)
	{
		if (!scheduled[v] && getRemainingInDegree(graph, v) == 0)
		{
			count++;
		}
	}
	return count;
}

int ScheduleChallenge::getReadyVertex(const Graph& graph, int index) const
{
	int count = 0;
	for (int v = 0; v < graph.getVertexCount(); v++)
	{
		if (!scheduled[v] && getRemainingInDegree(graph, v) == 0)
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

bool ScheduleChallenge::isScheduled(int vertex) const
{
	return vertex >= 0 && vertex < MAX_VERTICES && scheduled[vertex];
}

int ScheduleChallenge::getScheduledCount() const
{
	return orderCount;
}

int ScheduleChallenge::getScheduledVertex(int index) const
{
	return index >= 0 && index < orderCount ? order[index] : -1;
}

int ScheduleChallenge::getRound() const
{
	return round;
}

int ScheduleChallenge::getProgress() const
{
	return round + (finished ? 1 : 0);
}

int ScheduleChallenge::getMistakes() const
{
	return mistakes;
}

bool ScheduleChallenge::isRoundDone() const
{
	return roundDone;
}

bool ScheduleChallenge::isFinished() const
{
	return finished;
}

bool ScheduleChallenge::hasCycle() const
{
	return topo.hasCycle();
}

const string& ScheduleChallenge::getReason() const
{
	return reason;
}

int ScheduleChallenge::getReferenceCount() const
{
	return referenceCount;
}

int ScheduleChallenge::getReferenceVertex(int index) const
{
	return index >= 0 && index < referenceCount ? referenceOrder[index] : -1;
}
