#pragma once
#include "LowLink.h"
#include <string>
using namespace std;

// Level 5.1 "Find the Weak Point": 
// A weak point is something whose removal splits the network into more connected pieces:
//   a street whose removal does this is a BRIDGE, a district whose removal does this is an ARTICULATION POINT.
//
// Round 1: the player selects every bridge street.
// Round 2: the player selects every articulation district (same network).
class WeakPointChallenge
{
private:
	static const int MAX_VERTICES = 50;
	static const int MAX_EDGES = 250;
	LowLink lowLink;                // the answer key, and the discovery / low numbers shown in the panel
	int round;                      // 0 = bridges (streets), 1 = articulation points (districts)
	int mistakes;
	bool roundDone;                 // round 1 only: the bridges were accepted
	bool finished;                  // the whole level is solved
	string reason;                  // why the last answer was wrong

	void startRound(const Graph& graph);

public:
	void reset(const Graph& graph);
	void startNextRound(const Graph& graph);

	// Answer checks (plain logic, used by the GUI but independent of it).
	// They follow the definition: remove the item, count the connected pieces again, compare.
	// skipVertex / skipEdge name something to leave out (-1 = leave nothing out).
	static int countComponents(const Graph& graph, int skipVertex, int skipEdge);
	static bool isBridgeByRemoval(const Graph& graph, int edge);
	static bool isArticulationByRemoval(const Graph& graph, int vertex);
	static bool isCorrectBridgeSelection(const Graph& graph, const bool* selectedEdges);
	static bool isCorrectArticulationSelection(const Graph& graph, const bool* selectedVertices);
	bool submit(const Graph& graph, const bool* selectedEdges, const bool* selectedVertices);

	// LowLink's numbers for the side panel
	int getDiscovery(int vertex) const;
	int getLow(int vertex) const;
	bool isKeyBridge(int edge) const;
	bool isKeyArticulationPoint(int vertex) const;

	int getRound() const;
	int getProgress() const;        // rounds solved: 0, 1 or 2
	int getMistakes() const;
	bool isRoundDone() const;
	bool isFinished() const;
	const string& getReason() const;
};
