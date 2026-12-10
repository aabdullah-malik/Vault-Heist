#include "Graph.h"

void Graph::addAdjNode(int from, int to, int edgeId)
{
	AdjNode* newNode = new AdjNode;

	newNode->vertexId = to;
	newNode->edgeId = edgeId;
	newNode->next = NULL;

	if (adjacencyList[from] == NULL)
	{
		adjacencyList[from] = newNode;
		return;
	}

	AdjNode* temp = adjacencyList[from];

	while (temp->next != NULL)
	{
		temp = temp->next;
	}

	temp->next = newNode;
}

Graph::Graph()
{
	vertexCount = 0;
	edgeCount = 0;

	for (int i = 0; i < MAX_VERTICES; i++)
	{
		adjacencyList[i] = NULL;
	}
}

Graph::~Graph()
{
	clear();
}

// Graph construction
int Graph::addVertex(const string& label, float x, float y)
{
	if (vertexCount >= MAX_VERTICES)
	{
		return -1;
	}

	vertices[vertexCount].id = vertexCount;
	vertices[vertexCount].label = label;
	vertices[vertexCount].x = x;
	vertices[vertexCount].y = y;

	vertexCount++;

	return vertexCount - 1;
}

int Graph::addEdge(int from, int to, int weight, int capacity, bool directed)
{
	if (edgeCount >= MAX_EDGES || !isValidVertex(from) || !isValidVertex(to) || capacity < 0)
	{
		return -1;
	}

	edges[edgeCount].id = edgeCount;
	edges[edgeCount].capacity = capacity;
	edges[edgeCount].directed = directed;
	edges[edgeCount].from = from;
	edges[edgeCount].to = to;
	edges[edgeCount].weight = weight;

	addAdjNode(from, to, edgeCount);

	if (!directed)
	{
		addAdjNode(to, from, edgeCount);
	}

	edgeCount++;

	return edgeCount - 1;
}

void Graph::clear()
{
	for (int i = 0; i < MAX_VERTICES; i++)
	{
		AdjNode* temp = adjacencyList[i];

		while (temp != NULL)
		{
			AdjNode* next = temp->next;
			delete temp;
			temp = next;
		}

		adjacencyList[i] = NULL;
	}

	vertexCount = 0;
	edgeCount = 0;
}

// Graph information
int Graph::getVertexCount() const
{
	return vertexCount;
}

int Graph::getEdgeCount() const
{
	return edgeCount;
}

// Access vertices and edges
const GraphVertex* Graph::getVertex(int id) const
{
	if (!isValidVertex(id))
	{
		return NULL;
	}

	return &vertices[id];
}

const Edge* Graph::getEdge(int id) const
{
	if (!isValidEdge(id))
	{
		return NULL;
	}

	return &edges[id];
}

const AdjNode* Graph::getNeighbours(int vertexId) const
{
	if (!isValidVertex(vertexId))
	{
		return NULL;
	}

	return adjacencyList[vertexId];
}

// Searching and validation
bool Graph::isValidVertex(int id) const
{
	if (id >= 0 && id < vertexCount)
	{
		return true;
	}

	return false;
}

bool Graph::isValidEdge(int id) const
{
	if (id >= 0 && id < edgeCount)
	{
		return true;
	}

	return false;
}

bool Graph::hasEdge(int from, int to) const
{
	for (int i = 0; i < edgeCount; i++)
	{
		if (edges[i].from == from && edges[i].to == to)
		{
			return true;
		}

		if (!edges[i].directed && edges[i].from == to && edges[i].to == from)
		{
			return true;
		}
	}

	return false;
}

bool Graph::hasNegativeWeight() const
{
	for (int i = 0; i < edgeCount; i++)
	{
		if (edges[i].weight < 0)
		{
			return true;
		}
	}

	return false;
}

// Vertex degrees
int Graph::getDegree(int vertexId) const
{
	if (!isValidVertex(vertexId))
	{
		return -1;
	}

	int count = 0;

	for (int i = 0; i < edgeCount; i++)
	{
		if (edges[i].from == vertexId)
		{
			count++;
		}
		// If an edge connects a vertex to itself, its degree should increase by 2
		if (edges[i].to == vertexId)
		{
			count++;
		}
	}

	return count;
}

int Graph::getInDegree(int vertexId) const
{
	if (!isValidVertex(vertexId))
	{
		return -1;
	}

	int count = 0;

	for (int i = 0; i < edgeCount; i++)
	{
		if (edges[i].directed && edges[i].to == vertexId)
		{
			count++;
		}
	}

	return count;
}

int Graph::getOutDegree(int vertexId) const
{
	if (!isValidVertex(vertexId))
	{
		return -1;
	}

	int count = 0;

	for (int i = 0; i < edgeCount; i++)
	{
		if (edges[i].directed && edges[i].from == vertexId)
		{
			count++;
		}
	}

	return count;
}

// Graph representations
void Graph::getAdjacencyMatrix(int** matrix) const
{
	for (int i = 0; i < vertexCount; i++)
	{
		for (int j = 0; j < vertexCount; j++)
		{
			matrix[i][j] = 0;
		}
	}

	for (int i = 0; i < edgeCount; i++)
	{
		int from = edges[i].from;
		int to = edges[i].to;

		matrix[from][to] = 1;

		if (!edges[i].directed)
		{
			matrix[to][from] = 1;
		}
	}
}