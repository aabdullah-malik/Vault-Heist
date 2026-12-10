#pragma once
#include "Graph.h"
#include "ChestRenderer.h"
#include <cmath>

class GraphRenderer
{
private:
	// Render vertices as chests
	ChestRenderer chest;

	// Half dimensions of each chest
	float halfWidth, halfHeight;

	// Dimensions of directed arrowheads
	float arrowLength, arrowHalfWidth;

	// Font size of edge labels
	unsigned int labelSize;

	// Draw the arrowhead of a directed edge
	void drawArrowhead(RenderWindow& window, const Graph& graph, int edge, bool highlighted, bool hovered = false);

	// Draw streets with selection and hover effects
	void drawEdges(RenderWindow& window, const Graph& graph, const bool* edges, bool arrowheads = true, int hoveredEdge = -1, bool hideSelected = false);

public:
	GraphRenderer();

	// Switch between normal and compact rendering
	void setCompact(bool compact);

	// Draw graph with explicit vertex states and optional labels
	void drawStates(RenderWindow& window, const Graph& graph, const int* vertexStates, const bool* edges, Vector2f mouse, const string* captions, const string* edgeLabels = NULL, bool captionsAvoidEdges = false, int hoveredEdge = -1, bool hideSelected = false);

	// Draw graph with basic vertex selection
	void draw(RenderWindow& window, const Graph& graph, const bool* vertices, const bool* edges, Vector2f mouse, int target = -1, int hoveredEdge = -1);

	// Identify the vertex or edge under the mouse
	int pickVertex(const Graph& graph, Vector2f mouse) const;
	int pickEdge(const Graph& graph, Vector2f mouse) const;
};