#pragma once
#include <string>
using namespace std;

struct GraphVertex
{
	int id;
	string label;  // Name displayed in the game
	float x;
	float y;
};

struct Edge
{
	int id;
	int from;  // ID of the starting vertex
	int to;    // ID of the destination vertex
	int weight;
	int capacity;  // Maximum flow allowed through the edge
	bool directed;
};

struct AdjNode
{
	int vertexId;  // ID of the neighbouring vertex
	int edgeId;    // ID of the edge connecting the vertices
	AdjNode* next;
};

class Graph
{
private:
	static const int MAX_VERTICES = 50;
	static const int MAX_EDGES = 250;

	GraphVertex vertices[MAX_VERTICES];
	Edge edges[MAX_EDGES];
	AdjNode* adjacencyList[MAX_VERTICES];

	int vertexCount;
	int edgeCount;

	void addAdjNode(int from, int to, int edgeId);

public:
	Graph();
	~Graph();

	// Graph construction
	int addVertex(const string& label, float x, float y);

	int addEdge(int from, int to, int weight = 1, int capacity = 0, bool directed = false);

	void clear();

	// Graph information
	int getVertexCount() const;
	int getEdgeCount() const;

	// Access vertices and edges
	const GraphVertex* getVertex(int id) const;
	const Edge* getEdge(int id) const;
	const AdjNode* getNeighbours(int vertexId) const;

	// Searching and validation
	bool isValidVertex(int id) const;
	bool isValidEdge(int id) const;
	bool hasEdge(int from, int to) const;
	bool hasNegativeWeight() const;

	// Vertex degrees
	int getDegree(int vertexId) const;
	int getInDegree(int vertexId) const;
	int getOutDegree(int vertexId) const;

	// Graph representations
	void getAdjacencyMatrix(int** matrix) const;
};