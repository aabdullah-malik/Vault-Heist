#pragma once
#include "EdmondsKarp.h"
#include <string>
using namespace std;

// Level 5.2 "Escape Capacity": the rules of the level.
// The network is directed. Every street has a capacity (the most flow it can carry) and a flow
// (how much it carries now). The player builds AUGMENTING PATHS from the source S to the sink T:
//   - a step from X to Y needs spare capacity on street X -> Y        (a forward step), or
//     some flow on street Y -> X that can be taken back               (a backward step on the REVERSE residual edge);
//   - the whole path must be a shortest one (fewest edges), exactly like Edmonds-Karp.
// The game pushes the bottleneck (the smallest spare amount on the path). When no path is left
// the player says so; the total flow is then compared with the maximum flow, and the min cut is shown.
class FlowChallenge
{
public:
	// What a click on a chest did
	static const int IGNORED = 0;   // nothing happened (not a step, not a mistake)
	static const int STEP = 1;      // the chest was added to the path
	static const int PUSHED = 2;    // the path reached T, was accepted, and flow was pushed
	static const int MISTAKE = 3;   // a wrong step or a path that was not a shortest one

private:
	static const int MAX_VERTICES = 50;
	static const int MAX_EDGES = 250;
	static const int MAX_PATHS = 30;
	EdmondsKarp key;                // the answer key: maximum flow, minimum cut, source side of the cut
	int source, sink;
	int flow[MAX_EDGES];            // flow on every original street
	int path[MAX_VERTICES];         // the path being built (chest ids, starting at the source)
	int pathLength;
	int totalFlow;
	int lastPush;
	int mistakes;
	bool verified;                  // "No more paths" was correct and the cut is shown
	bool finished;                  // the whole level is solved
	string reason;                  // why the last answer was wrong

	// Every path that was pushed, kept for the result screen
	int history[MAX_PATHS][MAX_VERTICES];
	bool historyBack[MAX_PATHS][MAX_VERTICES];  // [p][i] = step i of path p went backwards
	int historyLength[MAX_PATHS];
	int historyPush[MAX_PATHS];
	int historyCount;

	int findStreet(const Graph& graph, int from, int to, bool& backward) const;
	void pushPath(const Graph& graph);

public:
	void reset(const Graph& graph, int sourceVertex, int sinkVertex);

	// Answer checks (plain logic, used by the GUI but independent of it)
	// Every flow is between 0 and the capacity, and every vertex except S and T receives as much as it sends.
	static bool isValidFlow(const Graph& graph, const int* flow, int source, int sink);
	// Number of edges of a shortest augmenting path in the residual network, or -1 if there is none.
	static int shortestAugmentingLength(const Graph& graph, const int* flow, int source, int sink);
	int choose(const Graph& graph, int vertex);
	void clearPath();
	bool declareNoMorePaths(const Graph& graph);
	bool finish();

	// State for the side panel
	int getFlow(int edge) const;
	int getForwardResidual(const Graph& graph, int edge) const;   // capacity - flow
	int getBackwardResidual(int edge) const;                      // flow that could be taken back
	int getTotalFlow() const;
	int getLastPush() const;
	int getPathLength() const;
	int getPathVertex(int index) const;
	// The street used by step "index" of the path being built (from chest index to chest index + 1),
	// and whether that step goes backwards. -1 if there is no such step.
	int getPathStreet(const Graph& graph, int index, bool& backward) const;
	int getMaxFlow() const;
	int getMinCut() const;
	bool isSourceSide(int vertex) const;
	bool isCutEdge(const Graph& graph, int edge) const;

	int getHistoryCount() const;
	int getHistoryLength(int path) const;
	int getHistoryVertex(int path, int index) const;
	bool isHistoryStepBackward(int path, int index) const;
	int getHistoryPush(int path) const;

	int getProgress() const;        // 0 = finding paths, 1 = cut shown, 2 = finished
	int getMistakes() const;
	bool isVerified() const;
	bool isFinished() const;
	const string& getReason() const;
};
