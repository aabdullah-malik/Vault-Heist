//// Combined tests for all graph algorithms, including both students' cases.
//// Every algorithm is checked on hand-made graphs with known answers and on
//// small random graphs against a simple independent checker.
//#include <iostream>
//#include <string>
//#include "Graph.h"
//#include "AlgorithmState.h"
//#include "BFS.h"
//#include "DFS.h"
//#include "ConnectedComponents.h"
//#include "CycleDetection.h"
//#include "BellmanFord.h"
//#include "Prim.h"
//#include "Bipartite.h"
//#include "LowLink.h"
//#include "Dijkstra.h"
//#include "Kruskal.h"
//#include "TopologicalSort.h"
//#include "EdmondsKarp.h"
//using namespace std;
//
//class TestResults
//{
//public:
//	static const int INF = 1000000000;
//	int passed;
//	int failed;
//
//	TestResults()
//	{
//		passed = 0;
//		failed = 0;
//	}
//
//	void check(bool condition, const string& name)
//	{
//		if (condition)
//		{
//			passed++;
//			cout << "  PASS: " << name << endl;
//		}
//		else
//		{
//			failed++;
//			cout << "  FAIL: " << name << endl;
//		}
//	}
//};
//
//// ---------- small helpers ----------
//
//// Adds n vertices labelled A, B, C, ...
//void addVertices(Graph& g, int n)
//{
//	for (int i = 0; i < n; i++)
//	{
//		g.addVertex(string(1, char('A' + i)), 50.0f * i, 50.0f);
//	}
//}
//
//int nextRandom(unsigned int& seed)
//{
//	seed = seed * 1103515245u + 12345u;
//	return (int)((seed / 65536u) % 32768u);
//}
//
//// Counts components among vertices that are not removed, ignoring removedEdge.
//// Simple label propagation, so it does not depend on any algorithm under test.
//int countComponents(const Graph& g, int removedVertex, int removedEdge)
//{
//	int n = g.getVertexCount();
//	int label[50];
//
//	for (int i = 0; i < n; i++)
//	{
//		label[i] = i;
//	}
//
//	bool changed = true;
//
//	while (changed)
//	{
//		changed = false;
//
//		for (int e = 0; e < g.getEdgeCount(); e++)
//		{
//			const Edge* edge = g.getEdge(e);
//
//			if (e == removedEdge || edge->from == removedVertex || edge->to == removedVertex)
//			{
//				continue;
//			}
//
//			int a = label[edge->from];
//			int b = label[edge->to];
//
//			if (a != b)
//			{
//				int smaller = a < b ? a : b;
//				label[edge->from] = smaller;
//				label[edge->to] = smaller;
//				changed = true;
//			}
//		}
//	}
//
//	int count = 0;
//
//	for (int i = 0; i < n; i++)
//	{
//		if (i != removedVertex && label[i] == i)
//		{
//			count++;
//		}
//	}
//
//	return count;
//}
//
//// Fills label[] with a component number for each vertex (propagation again)
//void labelComponents(const Graph& g, int label[])
//{
//	int n = g.getVertexCount();
//
//	for (int i = 0; i < n; i++)
//	{
//		label[i] = i;
//	}
//
//	bool changed = true;
//
//	while (changed)
//	{
//		changed = false;
//
//		for (int e = 0; e < g.getEdgeCount(); e++)
//		{
//			const Edge* edge = g.getEdge(e);
//			int a = label[edge->from];
//			int b = label[edge->to];
//
//			if (a != b)
//			{
//				int smaller = a < b ? a : b;
//				label[edge->from] = smaller;
//				label[edge->to] = smaller;
//				changed = true;
//			}
//		}
//	}
//}
//
//// Total weight of a minimum spanning forest restricted to the component with
//// label wantedLabel, using plain Kruskal with an insertion sort. Used only as a checker.
//int kruskalWeight(const Graph& g, const int fixedLabel[], int wantedLabel)
//{
//	int edgeIds[250];
//	int count = 0;
//
//	for (int e = 0; e < g.getEdgeCount(); e++)
//	{
//		if (fixedLabel[g.getEdge(e)->from] == wantedLabel)
//		{
//			edgeIds[count] = e;
//			count++;
//		}
//	}
//
//	for (int i = 1; i < count; i++)
//	{
//		int key = edgeIds[i];
//		int j = i - 1;
//
//		while (j >= 0 && g.getEdge(edgeIds[j])->weight > g.getEdge(key)->weight)
//		{
//			edgeIds[j + 1] = edgeIds[j];
//			j--;
//		}
//
//		edgeIds[j + 1] = key;
//	}
//
//	int tree[50];
//
//	for (int i = 0; i < 50; i++)
//	{
//		tree[i] = i;
//	}
//
//	int total = 0;
//
//	for (int i = 0; i < count; i++)
//	{
//		const Edge* edge = g.getEdge(edgeIds[i]);
//		int a = tree[edge->from];
//		int b = tree[edge->to];
//
//		if (a != b)
//		{
//			total += edge->weight;
//
//			for (int v = 0; v < 50; v++)
//			{
//				if (tree[v] == b)
//				{
//					tree[v] = a;
//				}
//			}
//		}
//	}
//
//	return total;
//}
//
//// True if the listed edges contain no cycle (checked by merging labels)
//bool edgesAreAcyclic(const Graph& g, const int edgeIds[], int count)
//{
//	int tree[50];
//
//	for (int i = 0; i < 50; i++)
//	{
//		tree[i] = i;
//	}
//
//	for (int i = 0; i < count; i++)
//	{
//		const Edge* edge = g.getEdge(edgeIds[i]);
//		int a = tree[edge->from];
//		int b = tree[edge->to];
//
//		if (a == b)
//		{
//			return false;
//		}
//
//		for (int v = 0; v < 50; v++)
//		{
//			if (tree[v] == b)
//			{
//				tree[v] = a;
//			}
//		}
//	}
//
//	return true;
//}
//
//// Tries all 2^n colourings; true if some colouring has no same-coloured edge
//bool bruteForceBipartite(const Graph& g)
//{
//	int n = g.getVertexCount();
//
//	int combinations = 1;
//	for (int i = 0; i < n; i++)
//	{
//		combinations *= 2;
//	}
//
//	for (int mask = 0; mask < combinations; mask++)
//	{
//		bool ok = true;
//		int colors[50];
//		int value = mask;
//		for (int i = 0; i < n; i++)
//		{
//			colors[i] = value % 2;
//			value /= 2;
//		}
//
//		for (int e = 0; e < g.getEdgeCount() && ok; e++)
//		{
//			const Edge* edge = g.getEdge(e);
//
//			if (colors[edge->from] == colors[edge->to])
//			{
//				ok = false;
//			}
//		}
//
//		if (ok)
//		{
//			return true;
//		}
//	}
//
//	return false;
//}
//
//// Floyd-Warshall distances, used as an independent checker for Bellman-Ford (directed graphs)
//void floydWarshall(const Graph& g, int dist[][50])
//{
//	static const int INF = 1000000000;
//	int n = g.getVertexCount();
//
//	for (int i = 0; i < n; i++)
//	{
//		for (int j = 0; j < n; j++)
//		{
//			dist[i][j] = (i == j) ? 0 : INF;
//		}
//	}
//
//	for (int e = 0; e < g.getEdgeCount(); e++)
//	{
//		const Edge* edge = g.getEdge(e);
//
//		if (edge->weight < dist[edge->from][edge->to])
//		{
//			dist[edge->from][edge->to] = edge->weight;
//		}
//	}
//
//	for (int k = 0; k < n; k++)
//	{
//		for (int i = 0; i < n; i++)
//		{
//			for (int j = 0; j < n; j++)
//			{
//				if (dist[i][k] != INF && dist[k][j] != INF && dist[i][k] + dist[k][j] < dist[i][j])
//				{
//					dist[i][j] = dist[i][k] + dist[k][j];
//				}
//			}
//		}
//	}
//}
//
//// ---------- BFS ----------
//
//void testBFS(TestResults& t)
//{
//	cout << "BFS" << endl;
//	AlgorithmState state;
//	BFS bfs;
//
//	// Connected graph:  A-B, A-C, B-D, C-D, D-E
//	Graph g;
//	addVertices(g, 5);
//	g.addEdge(0, 1);
//	g.addEdge(0, 2);
//	g.addEdge(1, 3);
//	g.addEdge(2, 3);
//	g.addEdge(3, 4);
//	bfs.run(g, 0, state);
//
//	t.check(bfs.getTraversalCount() == 5, "connected: visits all 5 vertices");
//	t.check(bfs.getTraversalVertex(0) == 0, "connected: start is first");
//	t.check(bfs.getTraversalVertex(4) == 4, "connected: farthest vertex is last");
//	t.check(bfs.getParent(0) == -1, "connected: start has no parent");
//	t.check(bfs.getParent(3) == 1, "connected: D reached first through B (queue order)");
//	t.check(bfs.getQueueSize() == 0, "connected: queue empty at the end");
//	t.check(state.completed && state.success, "connected: state completed and successful");
//
//	// Every vertex appears once, and each parent link is a real edge
//	bool onceEach = true;
//	bool linksReal = true;
//
//	for (int v = 0; v < 5; v++)
//	{
//		int seen = 0;
//
//		for (int i = 0; i < bfs.getTraversalCount(); i++)
//		{
//			if (bfs.getTraversalVertex(i) == v)
//			{
//				seen++;
//			}
//		}
//
//		if (seen != 1)
//		{
//			onceEach = false;
//		}
//
//		if (bfs.getParent(v) != -1)
//		{
//			const Edge* edge = g.getEdge(bfs.getParentEdge(v));
//			bool matches = (edge->from == bfs.getParent(v) && edge->to == v) || (edge->to == bfs.getParent(v) && edge->from == v);
//
//			if (!matches)
//			{
//				linksReal = false;
//			}
//		}
//	}
//
//	t.check(onceEach, "connected: every vertex visited exactly once");
//	t.check(linksReal, "connected: parent links are real edges");
//
//	// BFS layers: D is 2 edges from A, E is 3 edges from A
//	int hops = 0;
//	int v = 4;
//
//	while (bfs.getParent(v) != -1)
//	{
//		v = bfs.getParent(v);
//		hops++;
//	}
//
//	t.check(hops == 3, "connected: path A to E has the minimum edge count (3)");
//
//	// Disconnected: A-B, C-D
//	Graph d;
//	addVertices(d, 4);
//	d.addEdge(0, 1);
//	d.addEdge(2, 3);
//	bfs.run(d, 0, state);
//	t.check(bfs.getTraversalCount() == 2, "disconnected: only start's component is visited");
//	t.check(state.vertexStates[2] == AlgorithmState::VERTEX_UNVISITED, "disconnected: unreachable vertex stays unvisited");
//	t.check(bfs.getParent(2) == -1, "disconnected: unreachable vertex has no parent");
//
//	// Single vertex
//	Graph s;
//	addVertices(s, 1);
//	bfs.run(s, 0, state);
//	t.check(bfs.getTraversalCount() == 1 && bfs.getTraversalVertex(0) == 0, "single vertex: visits only itself");
//
//	// Directed edges are followed one way
//	Graph dir;
//	addVertices(dir, 3);
//	dir.addEdge(0, 1, 1, 0, true);
//	dir.addEdge(2, 0, 1, 0, true);
//	bfs.run(dir, 0, state);
//	t.check(bfs.getTraversalCount() == 2, "directed: vertex with only an incoming edge is not reached");
//
//	// Invalid start vertex
//	bfs.run(g, 9, state);
//	t.check(!state.success && bfs.getTraversalCount() == 0, "invalid start: reports failure, visits nothing");
//	t.check(bfs.getTraversalVertex(0) == -1, "invalid start: traversal getter returns -1");
//}
//
//// ---------- DFS ----------
//
//void testDFS(TestResults& t)
//{
//	cout << "DFS" << endl;
//	AlgorithmState state;
//	DFS dfs;
//
//	// A-B, A-C, B-D, C-D, D-E : neighbours are visited in the order the edges were added
//	Graph g;
//	addVertices(g, 5);
//	g.addEdge(0, 1);
//	g.addEdge(0, 2);
//	g.addEdge(1, 3);
//	g.addEdge(2, 3);
//	g.addEdge(3, 4);
//	dfs.run(g, 0, state);
//
//	t.check(dfs.getTraversalCount() == 5, "connected: visits all 5 vertices");
//	t.check(dfs.getTraversalVertex(0) == 0 && dfs.getTraversalVertex(1) == 1 && dfs.getTraversalVertex(2) == 3, "connected: goes deep first (A, B, D)");
//	t.check(dfs.getTraversalVertex(3) == 2 && dfs.getTraversalVertex(4) == 4, "connected: after D's branch it reaches C then E");
//	t.check(dfs.getParent(3) == 1 && dfs.getParent(2) == 3, "connected: parents follow the DFS tree (D from B, C from D)");
//	t.check(dfs.getParent(0) == -1, "connected: start has no parent");
//	t.check(dfs.getStackSize() == 0, "connected: stack empty at the end");
//	t.check(state.completed && state.success, "connected: state completed");
//
//	bool onceEach = true;
//	bool linksReal = true;
//
//	for (int v = 0; v < 5; v++)
//	{
//		int seen = 0;
//
//		for (int i = 0; i < dfs.getTraversalCount(); i++)
//		{
//			if (dfs.getTraversalVertex(i) == v)
//			{
//				seen++;
//			}
//		}
//
//		if (seen != 1)
//		{
//			onceEach = false;
//		}
//
//		if (dfs.getParent(v) != -1)
//		{
//			const Edge* edge = g.getEdge(dfs.getParentEdge(v));
//			bool matches = (edge->from == dfs.getParent(v) && edge->to == v) || (edge->to == dfs.getParent(v) && edge->from == v);
//
//			if (!matches)
//			{
//				linksReal = false;
//			}
//		}
//	}
//
//	t.check(onceEach, "connected: every vertex visited exactly once");
//	t.check(linksReal, "connected: parent links are real edges");
//
//	// Path graph: stack grows to the full path then empties
//	Graph path;
//	addVertices(path, 4);
//	path.addEdge(0, 1);
//	path.addEdge(1, 2);
//	path.addEdge(2, 3);
//	dfs.run(path, 0, state);
//	t.check(dfs.getTraversalVertex(3) == 3 && dfs.getParent(3) == 2, "path: visits A, B, C, D in order");
//
//	// Disconnected
//	Graph d;
//	addVertices(d, 4);
//	d.addEdge(0, 1);
//	d.addEdge(2, 3);
//	dfs.run(d, 0, state);
//	t.check(dfs.getTraversalCount() == 2, "disconnected: only start's component is visited");
//	t.check(state.vertexStates[2] == AlgorithmState::VERTEX_UNVISITED && dfs.getParent(2) == -1, "disconnected: unreachable vertex stays unvisited");
//
//	// Single vertex
//	Graph s1;
//	addVertices(s1, 1);
//	dfs.run(s1, 0, state);
//	t.check(dfs.getTraversalCount() == 1 && dfs.getTraversalVertex(0) == 0, "single vertex: visits only itself");
//
//	// Directed edges are followed one way
//	Graph dir;
//	addVertices(dir, 3);
//	dir.addEdge(0, 1, 1, 0, true);
//	dir.addEdge(2, 0, 1, 0, true);
//	dfs.run(dir, 0, state);
//	t.check(dfs.getTraversalCount() == 2, "directed: vertex with only an incoming edge is not reached");
//
//	// Cycle: the extra edge is marked rejected, tree edges accepted
//	Graph tri;
//	addVertices(tri, 3);
//	tri.addEdge(0, 1);
//	tri.addEdge(1, 2);
//	int closing = tri.addEdge(2, 0);
//	dfs.run(tri, 0, state);
//	t.check(state.edgeStates[closing] == AlgorithmState::EDGE_REJECTED, "triangle: back edge marked rejected");
//	t.check(state.edgeStates[0] == AlgorithmState::EDGE_ACCEPTED && state.edgeStates[1] == AlgorithmState::EDGE_ACCEPTED, "triangle: tree edges marked accepted");
//
//	// Invalid start
//	dfs.run(g, 9, state);
//	t.check(!state.success && dfs.getTraversalCount() == 0, "invalid start: reports failure, visits nothing");
//	t.check(dfs.getTraversalVertex(0) == -1, "invalid start: traversal getter returns -1");
//
//	// Random graphs: visited set equals the reachable set, parent links give a tree
//	unsigned int seed = 555;
//	bool setMatches = true;
//	bool treeOk = true;
//
//	for (int round = 0; round < 60; round++)
//	{
//		Graph r;
//		int n = 2 + nextRandom(seed) % 8;
//		addVertices(r, n);
//		int m = nextRandom(seed) % (n + 3);
//
//		for (int i = 0; i < m; i++)
//		{
//			int a = nextRandom(seed) % n;
//			int b = nextRandom(seed) % n;
//
//			if (a != b)
//			{
//				r.addEdge(a, b);
//			}
//		}
//
//		int start = nextRandom(seed) % n;
//		dfs.run(r, start, state);
//
//		int label[50];
//		labelComponents(r, label);
//
//		int reachable = 0;
//
//		for (int v = 0; v < n; v++)
//		{
//			if (label[v] == label[start])
//			{
//				reachable++;
//			}
//		}
//
//		if (dfs.getTraversalCount() != reachable)
//		{
//			setMatches = false;
//		}
//
//		int treeEdges = 0;
//
//		for (int v = 0; v < n; v++)
//		{
//			if (dfs.getParent(v) != -1)
//			{
//				treeEdges++;
//			}
//		}
//
//		if (treeEdges != reachable - 1)
//		{
//			treeOk = false;
//		}
//	}
//
//	t.check(setMatches, "random: visits exactly the vertices reachable from start (60 graphs)");
//	t.check(treeOk, "random: parent links form a tree (reachable - 1 links)");
//}
//
//// ---------- Connected components ----------
//
//void testComponents(TestResults& t)
//{
//	cout << "ConnectedComponents" << endl;
//	AlgorithmState state;
//	ConnectedComponents cc;
//
//	// Three components: {A,B,C}, {D,E}, {F}
//	Graph g;
//	addVertices(g, 6);
//	g.addEdge(0, 1);
//	g.addEdge(1, 2);
//	g.addEdge(3, 4);
//	cc.run(g, state);
//
//	t.check(cc.getComponentCount() == 3, "multiple: 3 components");
//	t.check(cc.getComponent(0) == cc.getComponent(2), "multiple: A and C share a component");
//	t.check(cc.getComponent(0) != cc.getComponent(3), "multiple: A and D differ");
//	t.check(cc.getComponent(5) != cc.getComponent(3), "multiple: isolated F has its own component");
//	t.check(state.completed && state.success, "multiple: state completed");
//
//	// Connected graph: one component
//	Graph c;
//	addVertices(c, 4);
//	c.addEdge(0, 1);
//	c.addEdge(1, 2);
//	c.addEdge(2, 3);
//	cc.run(c, state);
//	t.check(cc.getComponentCount() == 1, "connected: 1 component");
//
//	// No edges: every vertex alone
//	Graph e;
//	addVertices(e, 3);
//	cc.run(e, state);
//	t.check(cc.getComponentCount() == 3, "no edges: each vertex is a component");
//
//	// Empty graph
//	Graph empty;
//	cc.run(empty, state);
//	t.check(cc.getComponentCount() == 0, "empty graph: 0 components");
//	t.check(cc.getComponent(0) == -1, "empty graph: component lookup returns -1");
//
//	// Random graphs against label propagation
//	unsigned int seed = 12345;
//	bool allMatch = true;
//
//	for (int round = 0; round < 40; round++)
//	{
//		Graph r;
//		int n = 2 + nextRandom(seed) % 7;
//		addVertices(r, n);
//		int m = nextRandom(seed) % (n + 2);
//
//		for (int i = 0; i < m; i++)
//		{
//			int a = nextRandom(seed) % n;
//			int b = nextRandom(seed) % n;
//
//			if (a != b)
//			{
//				r.addEdge(a, b);
//			}
//		}
//
//		cc.run(r, state);
//
//		if (cc.getComponentCount() != countComponents(r, -1, -1))
//		{
//			allMatch = false;
//		}
//
//		int label[50];
//		labelComponents(r, label);
//
//		for (int a = 0; a < n; a++)
//		{
//			for (int b = 0; b < n; b++)
//			{
//				bool same = label[a] == label[b];
//
//				if (same != (cc.getComponent(a) == cc.getComponent(b)))
//				{
//					allMatch = false;
//				}
//			}
//		}
//	}
//
//	t.check(allMatch, "random: 40 graphs agree with an independent count and grouping");
//}
//
//// ---------- Cycle detection ----------
//
//void testCycle(TestResults& t)
//{
//	cout << "CycleDetection" << endl;
//	AlgorithmState state;
//	CycleDetection cd;
//
//	// Tree: no cycle
//	Graph tree;
//	addVertices(tree, 5);
//	tree.addEdge(0, 1);
//	tree.addEdge(0, 2);
//	tree.addEdge(2, 3);
//	tree.addEdge(2, 4);
//	cd.run(tree, state);
//	t.check(!cd.hasCycle(), "tree: no cycle");
//	t.check(cd.getConflictEdge() == -1, "tree: no conflict edge");
//	t.check(state.completed && state.success, "tree: state completed");
//
//	// Triangle: cycle
//	Graph tri;
//	addVertices(tri, 3);
//	tri.addEdge(0, 1);
//	tri.addEdge(1, 2);
//	int closing = tri.addEdge(2, 0);
//	cd.run(tri, state);
//	t.check(cd.hasCycle(), "triangle: cycle found");
//	t.check(cd.getConflictEdge() >= 0 && cd.getConflictEdge() <= closing, "triangle: conflict edge is a real edge");
//	t.check(state.edgeStates[cd.getConflictEdge()] == AlgorithmState::EDGE_REJECTED, "triangle: conflict edge marked rejected");
//
//	// Cycle in the second component only
//	Graph two;
//	addVertices(two, 6);
//	two.addEdge(0, 1);
//	two.addEdge(3, 4);
//	two.addEdge(4, 5);
//	two.addEdge(5, 3);
//	cd.run(two, state);
//	t.check(cd.hasCycle(), "second component: cycle found after a cycle-free component");
//
//	// Parallel edges form a cycle
//	Graph par;
//	addVertices(par, 2);
//	par.addEdge(0, 1);
//	par.addEdge(0, 1);
//	cd.run(par, state);
//	t.check(cd.hasCycle(), "parallel edges: counted as a cycle");
//
//	// Self loop forms a cycle
//	Graph loop;
//	addVertices(loop, 2);
//	loop.addEdge(0, 0);
//	cd.run(loop, state);
//	t.check(cd.hasCycle(), "self loop: counted as a cycle");
//
//	// Forest of several trees
//	Graph forest;
//	addVertices(forest, 5);
//	forest.addEdge(0, 1);
//	forest.addEdge(2, 3);
//	cd.run(forest, state);
//	t.check(!cd.hasCycle(), "forest: no cycle");
//
//	// Empty graph
//	Graph empty;
//	cd.run(empty, state);
//	t.check(!cd.hasCycle(), "empty graph: no cycle");
//
//	// Random graphs: acyclic exactly when E == V - components
//	unsigned int seed = 777;
//	bool allMatch = true;
//
//	for (int round = 0; round < 60; round++)
//	{
//		Graph r;
//		int n = 2 + nextRandom(seed) % 7;
//		addVertices(r, n);
//		int m = nextRandom(seed) % (n + 2);
//
//		for (int i = 0; i < m; i++)
//		{
//			int a = nextRandom(seed) % n;
//			int b = nextRandom(seed) % n;
//
//			if (a != b)
//			{
//				r.addEdge(a, b);
//			}
//		}
//
//		cd.run(r, state);
//		bool expected = r.getEdgeCount() > n - countComponents(r, -1, -1);
//
//		if (cd.hasCycle() != expected)
//		{
//			allMatch = false;
//		}
//	}
//
//	t.check(allMatch, "random: 60 graphs agree with the E > V - C rule");
//}
//
//// ---------- Bellman-Ford ----------
//
//// Checks that following parents from target gives a real path whose weight equals the distance
//bool pathMatchesDistance(const Graph& g, const BellmanFord& bf, int source, int target)
//{
//	int total = 0;
//	int v = target;
//	int steps = 0;
//
//	while (v != source)
//	{
//		int e = bf.getParentEdge(v);
//
//		if (e == -1 || bf.getParent(v) == -1 || steps > 60)
//		{
//			return false;
//		}
//
//		const Edge* edge = g.getEdge(e);
//
//		if (edge->from != bf.getParent(v) || edge->to != v)
//		{
//			return false;
//		}
//
//		total += edge->weight;
//		v = bf.getParent(v);
//		steps++;
//	}
//
//	return total == bf.getDistance(target);
//}
//
//void testBellmanFord(TestResults& t)
//{
//	cout << "BellmanFord" << endl;
//	AlgorithmState state;
//	BellmanFord bf;
//
//	// Negative edge, no negative cycle:  A->B 4, A->C 5, C->B -3, B->D 2
//	Graph g;
//	addVertices(g, 4);
//	g.addEdge(0, 1, 4, 0, true);
//	g.addEdge(0, 2, 5, 0, true);
//	g.addEdge(2, 1, -3, 0, true);
//	g.addEdge(1, 3, 2, 0, true);
//	bf.run(g, 0, state);
//
//	t.check(!bf.hasNegativeCycle(), "negative edge: no negative cycle reported");
//	t.check(bf.getDistance(0) == 0, "negative edge: source distance 0");
//	t.check(bf.getDistance(1) == 2, "negative edge: A to B is 2 (through C)");
//	t.check(bf.getDistance(2) == 5, "negative edge: A to C is 5");
//	t.check(bf.getDistance(3) == 4, "negative edge: A to D is 4");
//	t.check(pathMatchesDistance(g, bf, 0, 3), "negative edge: path weight equals distance");
//	t.check(bf.getPass() >= 1 && bf.getPass() <= 3, "negative edge: pass count within V-1");
//	t.check(state.completed && state.success, "negative edge: state completed");
//
//	// Reachable negative cycle: A->B 1, B->C -2, C->B -2
//	Graph cyc;
//	addVertices(cyc, 3);
//	cyc.addEdge(0, 1, 1, 0, true);
//	cyc.addEdge(1, 2, -2, 0, true);
//	cyc.addEdge(2, 1, -2, 0, true);
//	bf.run(cyc, 0, state);
//	t.check(bf.hasNegativeCycle(), "reachable negative cycle: detected");
//	t.check(state.currentEdge != -1 && state.edgeStates[state.currentEdge] == AlgorithmState::EDGE_REJECTED, "reachable negative cycle: offending edge marked rejected");
//
//	// Unreachable negative cycle: A->B 1; C->D -2, D->C -2 (cannot be reached from A)
//	Graph un;
//	addVertices(un, 4);
//	un.addEdge(0, 1, 1, 0, true);
//	un.addEdge(2, 3, -2, 0, true);
//	un.addEdge(3, 2, -2, 0, true);
//	bf.run(un, 0, state);
//	t.check(!bf.hasNegativeCycle(), "unreachable negative cycle: not reported");
//	t.check(bf.getDistance(1) == 1, "unreachable negative cycle: reachable part is correct");
//	t.check(bf.getDistance(2) == t.INF, "unreachable negative cycle: unreachable vertex stays INF");
//
//	// Same cycle, but now reachable from the other side
//	bf.run(un, 2, state);
//	t.check(bf.hasNegativeCycle(), "same cycle with source inside it: detected");
//
//	// Non-negative weights match a hand-worked answer
//	Graph pos;
//	addVertices(pos, 4);
//	pos.addEdge(0, 1, 7, 0, true);
//	pos.addEdge(0, 2, 2, 0, true);
//	pos.addEdge(2, 1, 3, 0, true);
//	pos.addEdge(1, 3, 1, 0, true);
//	bf.run(pos, 0, state);
//	t.check(bf.getDistance(1) == 5 && bf.getDistance(3) == 6, "positive weights: shortest distances 5 and 6");
//
//	// Zero-weight edge
//	Graph zero;
//	addVertices(zero, 3);
//	zero.addEdge(0, 1, 0, 0, true);
//	zero.addEdge(1, 2, 4, 0, true);
//	bf.run(zero, 0, state);
//	t.check(bf.getDistance(1) == 0 && bf.getDistance(2) == 4, "zero-weight edge handled");
//
//	// A negative undirected edge is a negative cycle
//	Graph und;
//	addVertices(und, 2);
//	und.addEdge(0, 1, -1);
//	bf.run(und, 0, state);
//	t.check(bf.hasNegativeCycle(), "negative undirected edge: reported as a negative cycle");
//
//	// Invalid source
//	bf.run(g, 7, state);
//	t.check(!state.success && bf.getDistance(0) == t.INF, "invalid source: reports failure");
//
//	// Random directed graphs against Floyd-Warshall
//	unsigned int seed = 4242;
//	bool distancesMatch = true;
//	bool cycleMatches = true;
//	bool pathsMatch = true;
//	int cycleCases = 0;
//
//	for (int round = 0; round < 80; round++)
//	{
//		Graph r;
//		int n = 2 + nextRandom(seed) % 6;
//		addVertices(r, n);
//		int m = nextRandom(seed) % (2 * n);
//
//		for (int i = 0; i < m; i++)
//		{
//			int a = nextRandom(seed) % n;
//			int b = nextRandom(seed) % n;
//			int w = (int)(nextRandom(seed) % 10) - 3;
//
//			if (a != b)
//			{
//				r.addEdge(a, b, w, 0, true);
//			}
//		}
//
//		int source = nextRandom(seed) % n;
//		bf.run(r, source, state);
//
//		int dist[50][50];
//		floydWarshall(r, dist);
//
//		// A reachable negative cycle exists if some vertex reachable from source has dist[v][v] < 0
//		bool reachableNegative = false;
//
//		for (int v = 0; v < n; v++)
//		{
//			if (dist[source][v] != t.INF && dist[v][v] < 0)
//			{
//				reachableNegative = true;
//			}
//		}
//
//		if (reachableNegative != bf.hasNegativeCycle())
//		{
//			cycleMatches = false;
//		}
//
//		if (reachableNegative)
//		{
//			cycleCases++;
//			continue;
//		}
//
//		for (int v = 0; v < n; v++)
//		{
//			if (bf.getDistance(v) != dist[source][v])
//			{
//				distancesMatch = false;
//			}
//
//			if (dist[source][v] != t.INF && v != source && !pathMatchesDistance(r, bf, source, v))
//			{
//				pathsMatch = false;
//			}
//		}
//	}
//
//	t.check(cycleMatches, "random: negative-cycle answer matches Floyd-Warshall (80 graphs)");
//	t.check(distancesMatch, "random: distances match Floyd-Warshall");
//	t.check(pathsMatch, "random: reconstructed paths have the reported weight");
//	t.check(cycleCases > 0, "random: the random set contained negative-cycle cases");
//}
//
//// ---------- Prim ----------
//
//void testPrim(TestResults& t)
//{
//	cout << "Prim" << endl;
//	AlgorithmState state;
//	Prim prim;
//
//	// A-B 4, A-C 1, B-C 2, B-D 5, C-D 8 -> MST: A-C 1, B-C 2, B-D 5 = 8
//	Graph g;
//	addVertices(g, 4);
//	g.addEdge(0, 1, 4);
//	g.addEdge(0, 2, 1);
//	g.addEdge(1, 2, 2);
//	g.addEdge(1, 3, 5);
//	g.addEdge(2, 3, 8);
//	prim.run(g, 0, state);
//
//	t.check(prim.getTotalCost() == 8, "connected: total cost 8");
//	t.check(prim.getSelectedEdgeCount() == 3, "connected: V-1 edges selected");
//	t.check(prim.getSelectedEdge(0) == 1, "connected: first edge added is the cheapest (A-C)");
//	t.check(state.completed && state.success, "connected: state completed");
//
//	int chosen[50];
//
//	for (int i = 0; i < prim.getSelectedEdgeCount(); i++)
//	{
//		chosen[i] = prim.getSelectedEdge(i);
//	}
//
//	t.check(edgesAreAcyclic(g, chosen, prim.getSelectedEdgeCount()), "connected: selected edges are acyclic");
//
//	// Same tree from every start vertex
//	bool sameCost = true;
//
//	for (int s = 0; s < 4; s++)
//	{
//		prim.run(g, s, state);
//
//		if (prim.getTotalCost() != 8)
//		{
//			sameCost = false;
//		}
//	}
//
//	t.check(sameCost, "connected: same total cost from every start vertex");
//
//	// Equal weights: any spanning tree has weight V-1
//	Graph eq;
//	addVertices(eq, 4);
//	eq.addEdge(0, 1, 3);
//	eq.addEdge(1, 2, 3);
//	eq.addEdge(2, 3, 3);
//	eq.addEdge(3, 0, 3);
//	eq.addEdge(0, 2, 3);
//	prim.run(eq, 0, state);
//	t.check(prim.getTotalCost() == 9 && prim.getSelectedEdgeCount() == 3, "equal weights: 3 edges, cost 9");
//
//	// Negative weights are fine for Prim
//	Graph neg;
//	addVertices(neg, 3);
//	neg.addEdge(0, 1, -2);
//	neg.addEdge(1, 2, 4);
//	neg.addEdge(0, 2, 1);
//	prim.run(neg, 0, state);
//	t.check(prim.getTotalCost() == -1, "negative weights: cost -1");
//
//	// Disconnected: A-B 1, C-D 1
//	Graph dis;
//	addVertices(dis, 4);
//	dis.addEdge(0, 1, 1);
//	dis.addEdge(2, 3, 1);
//	prim.run(dis, 0, state);
//	t.check(prim.getSelectedEdgeCount() == 1, "disconnected: only start's component is spanned");
//	t.check(prim.getKey(2) == t.INF, "disconnected: unreachable vertex key stays INF");
//	t.check(state.message.find("not connected") != string::npos, "disconnected: message says the graph is not connected");
//
//	// Single vertex
//	Graph one;
//	addVertices(one, 1);
//	prim.run(one, 0, state);
//	t.check(prim.getSelectedEdgeCount() == 0 && prim.getTotalCost() == 0, "single vertex: empty tree, cost 0");
//
//	// Invalid start
//	prim.run(g, 8, state);
//	t.check(!state.success, "invalid start: reports failure");
//
//	// Random graphs against an independent Kruskal
//	unsigned int seed = 99;
//	bool costMatches = true;
//	bool treeShape = true;
//
//	for (int round = 0; round < 60; round++)
//	{
//		Graph r;
//		int n = 2 + nextRandom(seed) % 7;
//		addVertices(r, n);
//		int m = nextRandom(seed) % (2 * n);
//
//		for (int i = 0; i < m; i++)
//		{
//			int a = nextRandom(seed) % n;
//			int b = nextRandom(seed) % n;
//
//			if (a != b)
//			{
//				r.addEdge(a, b, 1 + nextRandom(seed) % 9);
//			}
//		}
//
//		int start = nextRandom(seed) % n;
//		prim.run(r, start, state);
//
//		int label[50];
//		labelComponents(r, label);
//
//		int componentSize = 0;
//
//		for (int v = 0; v < n; v++)
//		{
//			if (label[v] == label[start])
//			{
//				componentSize++;
//			}
//		}
//
//		if (prim.getTotalCost() != kruskalWeight(r, label, label[start]))
//		{
//			costMatches = false;
//		}
//
//		int picked[50];
//
//		for (int i = 0; i < prim.getSelectedEdgeCount(); i++)
//		{
//			picked[i] = prim.getSelectedEdge(i);
//
//			if (label[r.getEdge(picked[i])->from] != label[start])
//			{
//				treeShape = false;
//			}
//		}
//
//		if (prim.getSelectedEdgeCount() != componentSize - 1 || !edgesAreAcyclic(r, picked, prim.getSelectedEdgeCount()))
//		{
//			treeShape = false;
//		}
//	}
//
//	t.check(costMatches, "random: total cost equals Kruskal's (60 graphs)");
//	t.check(treeShape, "random: V-1 edges, acyclic, inside start's component");
//}
//
//// ---------- Bipartite ----------
//
//void testBipartite(TestResults& t)
//{
//	cout << "Bipartite" << endl;
//	AlgorithmState state;
//	Bipartite bp;
//
//	// Path (a tree)
//	Graph path;
//	addVertices(path, 4);
//	path.addEdge(0, 1);
//	path.addEdge(1, 2);
//	path.addEdge(2, 3);
//	bp.run(path, state);
//	t.check(bp.isBipartite(), "tree: bipartite");
//	t.check(bp.getColor(0) != bp.getColor(1) && bp.getColor(1) != bp.getColor(2), "tree: neighbours differ in colour");
//	t.check(bp.getQueueSize() == 0, "tree: queue empty at the end");
//	t.check(state.completed && state.success, "tree: state completed");
//
//	// Even cycle (4)
//	Graph even;
//	addVertices(even, 4);
//	even.addEdge(0, 1);
//	even.addEdge(1, 2);
//	even.addEdge(2, 3);
//	even.addEdge(3, 0);
//	bp.run(even, state);
//	t.check(bp.isBipartite(), "even cycle: bipartite");
//	t.check(bp.getConflictEdge() == -1, "even cycle: no conflict edge");
//
//	// Odd cycle (3)
//	Graph odd;
//	addVertices(odd, 3);
//	odd.addEdge(0, 1);
//	odd.addEdge(1, 2);
//	odd.addEdge(2, 0);
//	bp.run(odd, state);
//	t.check(!bp.isBipartite(), "odd cycle: not bipartite");
//	t.check(bp.getConflictEdge() != -1, "odd cycle: conflict edge reported");
//
//	const Edge* bad = odd.getEdge(bp.getConflictEdge());
//	t.check(bp.getColor(bad->from) == bp.getColor(bad->to), "odd cycle: conflict edge ends share a colour");
//	t.check(state.edgeStates[bp.getConflictEdge()] == AlgorithmState::EDGE_REJECTED, "odd cycle: conflict edge marked rejected");
//
//	// Odd cycle in the second component
//	Graph second;
//	addVertices(second, 5);
//	second.addEdge(0, 1);
//	second.addEdge(2, 3);
//	second.addEdge(3, 4);
//	second.addEdge(4, 2);
//	bp.run(second, state);
//	t.check(!bp.isBipartite(), "second component: odd cycle found after a bipartite component");
//
//	// Self loop
//	Graph loop;
//	addVertices(loop, 2);
//	loop.addEdge(0, 0);
//	bp.run(loop, state);
//	t.check(!bp.isBipartite(), "self loop: not bipartite");
//
//	// Isolated vertices and an empty graph
//	Graph iso;
//	addVertices(iso, 3);
//	bp.run(iso, state);
//	t.check(bp.isBipartite(), "no edges: bipartite");
//
//	Graph empty;
//	bp.run(empty, state);
//	t.check(bp.isBipartite(), "empty graph: bipartite");
//
//	// Random graphs against brute force
//	unsigned int seed = 2024;
//	bool answerMatches = true;
//	bool colouringValid = true;
//
//	for (int round = 0; round < 80; round++)
//	{
//		Graph r;
//		int n = 2 + nextRandom(seed) % 7;
//		addVertices(r, n);
//		int m = nextRandom(seed) % (n + 3);
//
//		for (int i = 0; i < m; i++)
//		{
//			int a = nextRandom(seed) % n;
//			int b = nextRandom(seed) % n;
//
//			if (a != b)
//			{
//				r.addEdge(a, b);
//			}
//		}
//
//		bp.run(r, state);
//
//		if (bp.isBipartite() != bruteForceBipartite(r))
//		{
//			answerMatches = false;
//		}
//
//		if (bp.isBipartite())
//		{
//			for (int e = 0; e < r.getEdgeCount(); e++)
//			{
//				if (bp.getColor(r.getEdge(e)->from) == bp.getColor(r.getEdge(e)->to))
//				{
//					colouringValid = false;
//				}
//			}
//		}
//	}
//
//	t.check(answerMatches, "random: answer matches brute force over all colourings (80 graphs)");
//	t.check(colouringValid, "random: no edge joins two vertices of the same colour");
//}
//
//// ---------- Bridges and articulation points ----------
//
//// Compares LowLink with "remove it and recount components" on one graph
//bool lowLinkMatchesBruteForce(const Graph& g, LowLink& ll, AlgorithmState& state)
//{
//	ll.findBridges(g, state);
//
//	int base = countComponents(g, -1, -1);
//
//	for (int e = 0; e < g.getEdgeCount(); e++)
//	{
//		bool expected = countComponents(g, -1, e) > base;
//
//		if (ll.isBridge(e) != expected)
//		{
//			return false;
//		}
//	}
//
//	ll.findArticulationPoints(g, state);
//
//	for (int v = 0; v < g.getVertexCount(); v++)
//	{
//		bool expected = countComponents(g, v, -1) > base;
//
//		if (ll.isArticulationPoint(v) != expected)
//		{
//			return false;
//		}
//	}
//
//	return true;
//}
//
//void testLowLink(TestResults& t)
//{
//	cout << "LowLink" << endl;
//	AlgorithmState state;
//	LowLink ll;
//
//	// Path A-B-C-D: every edge is a bridge, B and C are cut vertices
//	Graph path;
//	addVertices(path, 4);
//	path.addEdge(0, 1);
//	path.addEdge(1, 2);
//	path.addEdge(2, 3);
//	ll.findBridges(path, state);
//	t.check(ll.isBridge(0) && ll.isBridge(1) && ll.isBridge(2), "path: all 3 edges are bridges");
//	t.check(state.edgeStates[1] == AlgorithmState::EDGE_REJECTED, "path: bridge edge marked in state");
//	t.check(state.completed && state.success, "path: state completed");
//	ll.findArticulationPoints(path, state);
//	t.check(!ll.isArticulationPoint(0) && ll.isArticulationPoint(1) && ll.isArticulationPoint(2) && !ll.isArticulationPoint(3), "path: B and C are articulation points, A and D are not");
//
//	// Simple cycle: no bridges, no cut vertices
//	Graph cyc;
//	addVertices(cyc, 4);
//	cyc.addEdge(0, 1);
//	cyc.addEdge(1, 2);
//	cyc.addEdge(2, 3);
//	cyc.addEdge(3, 0);
//	ll.findBridges(cyc, state);
//	t.check(!ll.isBridge(0) && !ll.isBridge(1) && !ll.isBridge(2) && !ll.isBridge(3), "cycle: no bridges");
//	ll.findArticulationPoints(cyc, state);
//	t.check(!ll.isArticulationPoint(0) && !ll.isArticulationPoint(1) && !ll.isArticulationPoint(2) && !ll.isArticulationPoint(3), "cycle: no articulation points");
//
//	// Two triangles joined by one edge: that edge is the only bridge, its ends are cut vertices
//	Graph two;
//	addVertices(two, 6);
//	two.addEdge(0, 1);
//	two.addEdge(1, 2);
//	two.addEdge(2, 0);
//	int link = two.addEdge(2, 3);
//	two.addEdge(3, 4);
//	two.addEdge(4, 5);
//	two.addEdge(5, 3);
//	ll.findBridges(two, state);
//	t.check(ll.isBridge(link), "two triangles: joining edge is a bridge");
//	int bridgeCount = 0;
//
//	for (int e = 0; e < two.getEdgeCount(); e++)
//	{
//		if (ll.isBridge(e))
//		{
//			bridgeCount++;
//		}
//	}
//
//	t.check(bridgeCount == 1, "two triangles: it is the only bridge");
//	ll.findArticulationPoints(two, state);
//	t.check(ll.isArticulationPoint(2) && ll.isArticulationPoint(3) && !ll.isArticulationPoint(0), "two triangles: C and D are articulation points");
//
//	// Star: centre is the cut vertex (root rule with 2+ children)
//	Graph star;
//	addVertices(star, 4);
//	star.addEdge(0, 1);
//	star.addEdge(0, 2);
//	star.addEdge(0, 3);
//	ll.findArticulationPoints(star, state);
//	t.check(ll.isArticulationPoint(0), "star: centre (DFS root) is an articulation point");
//	t.check(!ll.isArticulationPoint(1), "star: leaf is not");
//
//	// Root with a single child is not a cut vertex
//	Graph oneChild;
//	addVertices(oneChild, 2);
//	oneChild.addEdge(0, 1);
//	ll.findArticulationPoints(oneChild, state);
//	t.check(!ll.isArticulationPoint(0) && !ll.isArticulationPoint(1), "single edge: neither end is an articulation point");
//
//	// Parallel edges: neither is a bridge
//	Graph par;
//	addVertices(par, 3);
//	par.addEdge(0, 1);
//	par.addEdge(0, 1);
//	par.addEdge(1, 2);
//	ll.findBridges(par, state);
//	t.check(!ll.isBridge(0) && !ll.isBridge(1) && ll.isBridge(2), "parallel edges: the pair is not a bridge, the other edge is");
//
//	// Disconnected graph: both components handled
//	Graph dis;
//	addVertices(dis, 5);
//	dis.addEdge(0, 1);
//	dis.addEdge(2, 3);
//	dis.addEdge(3, 4);
//	ll.findBridges(dis, state);
//	t.check(ll.isBridge(0) && ll.isBridge(1) && ll.isBridge(2), "disconnected: bridges found in every component");
//	t.check(ll.getDiscovery(2) != -1, "disconnected: second component was visited");
//
//	// Discovery and low values
//	Graph tri;
//	addVertices(tri, 3);
//	tri.addEdge(0, 1);
//	tri.addEdge(1, 2);
//	tri.addEdge(2, 0);
//	ll.findBridges(tri, state);
//	t.check(ll.getDiscovery(0) == 1 && ll.getDiscovery(1) == 2 && ll.getDiscovery(2) == 3, "triangle: discovery numbers 1, 2, 3");
//	t.check(ll.getLow(0) == 1 && ll.getLow(1) == 1 && ll.getLow(2) == 1, "triangle: all low values are 1");
//
//	// Hand-made graphs against remove-and-recount
//	t.check(lowLinkMatchesBruteForce(path, ll, state), "brute force agrees on path");
//	t.check(lowLinkMatchesBruteForce(cyc, ll, state), "brute force agrees on cycle");
//	t.check(lowLinkMatchesBruteForce(two, ll, state), "brute force agrees on two triangles");
//	t.check(lowLinkMatchesBruteForce(star, ll, state), "brute force agrees on star");
//	t.check(lowLinkMatchesBruteForce(par, ll, state), "brute force agrees on parallel edges");
//	t.check(lowLinkMatchesBruteForce(dis, ll, state), "brute force agrees on disconnected graph");
//
//	// Random graphs against remove-and-recount
//	unsigned int seed = 31337;
//	bool allMatch = true;
//
//	for (int round = 0; round < 120; round++)
//	{
//		Graph r;
//		int n = 2 + nextRandom(seed) % 8;
//		addVertices(r, n);
//		int m = nextRandom(seed) % (n + 4);
//
//		for (int i = 0; i < m; i++)
//		{
//			int a = nextRandom(seed) % n;
//			int b = nextRandom(seed) % n;
//
//			if (a != b)
//			{
//				r.addEdge(a, b);
//			}
//		}
//
//		if (!lowLinkMatchesBruteForce(r, ll, state))
//		{
//			allMatch = false;
//		}
//	}
//
//	t.check(allMatch, "random: 120 graphs agree with remove-and-recount (bridges and cut vertices)");
//}
//
//// Student 1: shortest paths, spanning trees, scheduling and maximum flow.
//void testDijkstra(TestResults& t)
//{
//	cout << "Dijkstra" << endl;
//	Graph g;
//	addVertices(g, 4);
//	g.addEdge(0, 1, 5, 0, true);
//	g.addEdge(0, 2, 2, 0, true);
//	g.addEdge(2, 1, 0, 0, true);
//	Dijkstra d;
//	AlgorithmState state;
//	d.run(g, 0, state);
//	t.check(d.getDistance(0) == 0, "source distance 0");
//	t.check(d.getDistance(1) == 2, "shortest distance B = 2");
//	t.check(d.getDistance(3) == t.INF, "unreachable D = INF");
//	int v = 1, total = 0, steps = 0;
//	bool valid = true;
//	while (v != 0 && steps < g.getVertexCount())
//	{
//		const Edge* e = g.getEdge(d.getParentEdge(v));
//		if (e == NULL || e->to != v)
//		{
//			valid = false;
//			break;
//		}
//		total += e->weight;
//		v = e->from;
//		steps++;
//	}
//	t.check(valid && v == 0 && total == d.getDistance(1), "parent edges reconstruct shortest path");
//	g.addEdge(1, 2, -1, 0, true);
//	d.run(g, 0, state);
//	t.check(!state.success, "negative weight rejected");
//}
//
//void testKruskal(TestResults& t)
//{
//	cout << "Kruskal" << endl;
//	Graph g;
//	addVertices(g, 4);
//	g.addEdge(0, 1, 1);
//	g.addEdge(0, 2, 1);
//	g.addEdge(1, 2, 1);
//	g.addEdge(2, 3, 2);
//	g.addEdge(1, 3, 4);
//	Kruskal k;
//	Prim p;
//	AlgorithmState state;
//	k.run(g, state);
//	t.check(state.success && k.getTotalCost() == 4, "equal weights: MST cost 4");
//	int chosen[250];
//	int count = k.getSelectedEdgeCount();
//	int sum = 0;
//	for (int i = 0; i < count; i++)
//	{
//		chosen[i] = k.getSelectedEdge(i);
//		sum += g.getEdge(chosen[i])->weight;
//	}
//	t.check(count == 3 && edgesAreAcyclic(g, chosen, count), "V-1 acyclic edges form spanning tree");
//	t.check(sum == k.getTotalCost(), "selected edge weights match cost");
//	p.run(g, 0, state);
//	t.check(p.getTotalCost() == k.getTotalCost(), "Prim and Kruskal agree");
//	Graph dis;
//	addVertices(dis, 4);
//	dis.addEdge(0, 1);
//	dis.addEdge(2, 3);
//	k.run(dis, state);
//	t.check(k.getComponentCount() == 2 && k.getSelectedEdgeCount() == 2, "disconnected: two-component forest");
//}
//
//void testTopologicalSort(TestResults& t)
//{
//	cout << "TopologicalSort" << endl;
//	Graph g;
//	addVertices(g, 4);
//	g.addEdge(0, 1, 1, 0, true);
//	g.addEdge(0, 2, 1, 0, true);
//	g.addEdge(1, 3, 1, 0, true);
//	g.addEdge(2, 3, 1, 0, true);
//	TopologicalSort a;
//	AlgorithmState state;
//	a.run(g, state);
//	int pos[50];
//	for (int i = 0; i < 50; i++)
//	{
//		pos[i] = -1;
//	}
//	bool valid = a.getOrderCount() == 4;
//	for (int i = 0; i < a.getOrderCount(); i++)
//	{
//		int v = a.getOrderVertex(i);
//		if (!g.isValidVertex(v) || pos[v] != -1)
//		{
//			valid = false;
//		}
//		else
//		{
//			pos[v] = i;
//		}
//	}
//	for (int i = 0; i < g.getEdgeCount(); i++)
//	{
//		const Edge* e = g.getEdge(i);
//		if (pos[e->from] < 0 || pos[e->to] < 0 || pos[e->from] >= pos[e->to])
//		{
//			valid = false;
//		}
//	}
//	t.check(valid && !a.hasCycle(), "DAG: every edge respects order");
//	g.addEdge(3, 0, 1, 0, true);
//	a.run(g, state);
//	t.check(a.hasCycle(), "directed cycle detected");
//}
//
//void checkFlow(TestResults& t, const Graph& g, int source, int sink, int expected)
//{
//	EdmondsKarp f;
//	AlgorithmState state;
//	f.run(g, source, sink, state);
//	t.check(state.success && f.getMaxFlow() == expected, "expected maximum flow " + string(expected == 3 ? "3" : "5"));
//	int balance[50] = {};
//	int cut = 0;
//	bool valid = true;
//	for (int i = 0; i < g.getEdgeCount(); i++)
//	{
//		const Edge* e = g.getEdge(i);
//		int flow = f.getEdgeFlow(i);
//		if (flow < 0 || flow > e->capacity)
//		{
//			valid = false;
//		}
//		balance[e->from] -= flow;
//		balance[e->to] += flow;
//		if (f.isReachable(e->from) && !f.isReachable(e->to))
//		{
//			cut += e->capacity;
//		}
//	}
//	t.check(valid, "capacity constraints");
//	bool conserved = true;
//	for (int i = 0; i < g.getVertexCount(); i++)
//	{
//		if (i != source && i != sink && balance[i] != 0)
//		{
//			conserved = false;
//		}
//	}
//	t.check(conserved, "flow conservation");
//	t.check(-balance[source] == expected && balance[sink] == expected, "source and sink balance");
//	t.check(cut == expected && f.getMinCutCapacity() == cut, "maximum flow equals minimum cut");
//}
//
//void testEdmondsKarp(TestResults& t)
//{
//	cout << "EdmondsKarp" << endl;
//	Graph g;
//	addVertices(g, 4);
//	g.addEdge(0, 1, 1, 3, true);
//	g.addEdge(0, 2, 1, 2, true);
//	g.addEdge(1, 2, 1, 1, true);
//	g.addEdge(1, 3, 1, 2, true);
//	g.addEdge(2, 3, 1, 3, true);
//	checkFlow(t, g, 0, 3, 5);
//	// Level 5.2 network: reaching maximum flow requires residual rerouting.
//	Graph r;
//	addVertices(r, 8);
//	r.addEdge(0, 1, 1, 2, true);
//	r.addEdge(1, 2, 1, 2, true);
//	r.addEdge(2, 7, 1, 2, true);
//	r.addEdge(1, 3, 1, 1, true);
//	r.addEdge(3, 4, 1, 1, true);
//	r.addEdge(4, 7, 1, 1, true);
//	r.addEdge(0, 5, 1, 1, true);
//	r.addEdge(5, 6, 1, 1, true);
//	r.addEdge(6, 2, 1, 1, true);
//	checkFlow(t, r, 0, 7, 3);
//}
//
//int main()
//{
//	TestResults t;
//
//	testBFS(t);
//	testDFS(t);
//	testComponents(t);
//	testCycle(t);
//	testBellmanFord(t);
//	testPrim(t);
//	testBipartite(t);
//	testLowLink(t);
//	testDijkstra(t);
//	testKruskal(t);
//	testTopologicalSort(t);
//	testEdmondsKarp(t);
//
//	cout << endl << "Passed: " << t.passed << "  Failed: " << t.failed << endl;
//
//	return t.failed == 0 ? 0 : 1;
//}
