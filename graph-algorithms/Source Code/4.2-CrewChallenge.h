#pragma once
#include "Bipartite.h"
#include <string>
using namespace std;

// Level 4.2 "Crew Assignment": the rules of the level, .
// An edge joins two crew members who cannot be on the same team.
//
// Round 1: the crew CAN be split. The player assigns every member to Team 1 or Team 2.
// Round 2: one more rivalry makes it impossible. The player must prove it by selecting
//          the edges of an odd cycle (a loop with an odd number of members).
class CrewChallenge
{
private:
	static const int MAX_VERTICES = 50;
	static const int MAX_EDGES = 250;
	Bipartite bipartite;            // the answer key of the current round (can the graph be 2-coloured?)
	int round;                      // 0 = crew can be split, 1 = crew has an odd cycle
	int team[MAX_VERTICES];         // 0 = not assigned, 1 = Team 1, 2 = Team 2
	int mistakes;
	bool roundDone;                 // round 1 only: the teams were accepted
	bool finished;                  // the whole level is solved
	string reason;                  // why the last answer was wrong
	int referenceTeam[MAX_VERTICES]; // one valid split of round 1, shown after the level

	void startRound(const Graph& graph);

public:
	void reset(const Graph& graph);
	void startNextRound(const Graph& graph);

	void cycleTeam(int vertex);     // click on a member: none -> Team 1 -> Team 2 -> none

	// Answer checks (plain logic, used by the GUI but independent of it)
	// Everyone is on a team, and no edge joins two members of the same team.
	static bool isValidTwoGroups(const Graph& graph, const int* team);
	// The selected edges form ONE closed loop (every touched vertex has exactly 2 selected edges,
	// all connected) and the number of edges in the loop is odd.
	static bool isOddCycle(const Graph& graph, const bool* selectedEdges);
	bool submitTeams(const Graph& graph);
	bool declareNotBipartite(const Graph& graph, const bool* selectedEdges);

	// State for the side panel
	int getTeam(int vertex) const;
	int getTeamSize(const Graph& graph, int whichTeam) const;
	int getTeamVertex(const Graph& graph, int whichTeam, int index) const;
	bool isConflict(const Graph& graph, int edge) const;
	int getConflictCount(const Graph& graph) const;

	int getRound() const;
	int getProgress() const;        // rounds solved: 0, 1 or 2
	int getMistakes() const;
	bool isRoundDone() const;
	bool isFinished() const;
	bool isBipartite() const;
	const string& getReason() const;
	int getReferenceTeam(int vertex) const;
};
