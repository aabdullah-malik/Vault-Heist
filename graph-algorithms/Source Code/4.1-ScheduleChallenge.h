#pragma once
#include "TopologicalSort.h"
#include <string>
using namespace std;

// Level 4.1 "Schedule the Heist": the rules of the level,
// Every directed edge u -> v means "task u must be finished before task v can start".
//
// Round 1: the plan is a DAG. The player schedules every task in a valid order.
// Round 2: one extra dependency makes a circle. The player must report "impossible".
class ScheduleChallenge
{
private:
	static const int MAX_VERTICES = 50;
	TopologicalSort topo;           // the answer key of the current round (is there a directed cycle?)
	int round;                      // 0 = plan without a cycle, 1 = plan with a cycle
	int order[MAX_VERTICES];        // tasks the player has scheduled so far, in the order chosen
	bool scheduled[MAX_VERTICES];
	int orderCount;
	int mistakes;
	bool roundDone;                 // round 1 only: every task is scheduled
	bool finished;                  // the whole level is solved
	string reason;                  // why the last answer was wrong
	int referenceOrder[MAX_VERTICES]; // one valid order of round 1, shown after the level
	int referenceCount;

	void startRound(const Graph& graph);

public:
	void reset(const Graph& graph);
	void startNextRound(const Graph& graph);

	// Answer checks (plain logic, used by the GUI but independent of it)
	// A prefix is valid when every scheduled task had all its prerequisites scheduled earlier.
	static bool isValidPrefix(const Graph& graph, const int* order, int count);
	// A complete valid order: every task exactly once, and for every directed edge (u, v), u comes before v.
	static bool isValidOrder(const Graph& graph, const int* order, int count);
	bool choose(const Graph& graph, int vertex);
	bool declareImpossible();

	// State for the side panel (Kahn's algorithm: in degree table and queue)
	int getRemainingInDegree(const Graph& graph, int vertex) const;
	int getReadyCount(const Graph& graph) const;
	int getReadyVertex(const Graph& graph, int index) const;
	bool isScheduled(int vertex) const;
	int getScheduledCount() const;
	int getScheduledVertex(int index) const;

	int getRound() const;
	int getProgress() const;        // rounds solved: 0, 1 or 2
	int getMistakes() const;
	bool isRoundDone() const;
	bool isFinished() const;
	bool hasCycle() const;
	const string& getReason() const;
	int getReferenceCount() const;
	int getReferenceVertex(int index) const;
};
