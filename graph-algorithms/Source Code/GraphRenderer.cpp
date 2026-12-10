#include "GraphRenderer.h"

using namespace std;

// Initialize normal rendering dimensions
GraphRenderer::GraphRenderer()
{
	setCompact(false);
}

// Adjust chest, arrowhead and label sizes
void GraphRenderer::setCompact(bool compact)
{
	halfWidth = compact ? 46.f : 55.f;
	halfHeight = compact ? 36.f : 44.f;

	arrowLength = compact ? 24.f : 28.f;
	arrowHalfWidth = compact ? 11.f : 14.f;

	labelSize = compact ? 16 : 18;

	// Apply the complete chest dimensions
	chest.setSize(halfWidth * 2.f, halfHeight * 2.f);
}

// Draw an arrowhead pointing toward the destination
void GraphRenderer::drawArrowhead(RenderWindow& window, const Graph& graph, int edge, bool highlighted, bool hovered)
{
	const Edge* e = graph.getEdge(edge);

	// Undirected edges do not require arrowheads
	if (!e->directed)
	{
		return;
	}

	// Retrieve the edge endpoints
	const GraphVertex* a = graph.getVertex(e->from);
	const GraphVertex* b = graph.getVertex(e->to);

	// Calculate the edge direction and length
	float dx = b->x - a->x, dy = b->y - a->y;
	float length = sqrt(dx * dx + dy * dy);

	// Prevent division by zero
	if (length <= 0)
	{
		return;
	}

	// Normalize the direction vector
	float ux = dx / length, uy = dy / length;

	// Calculate distances to the chest boundaries
	float tx = fabs(ux) > 0.0001f ? halfWidth / fabs(ux) : 1000000.f;
	float ty = fabs(uy) > 0.0001f ? halfHeight / fabs(uy) : 1000000.f;

	// Position the arrow tip outside the destination chest
	float border = (tx < ty ? tx : ty) + 4.f;

	Vector2f tip(b->x - ux * border, b->y - uy * border);
	Vector2f base(tip.x - ux * arrowLength, tip.y - uy * arrowLength);

	// Construct a triangular arrowhead using perpendicular offsets
	ConvexShape arrow(3);

	arrow.setPoint(0, tip);
	arrow.setPoint(1, Vector2f(base.x - uy * arrowHalfWidth, base.y + ux * arrowHalfWidth));
	arrow.setPoint(2, Vector2f(base.x + uy * arrowHalfWidth, base.y - ux * arrowHalfWidth));

	// Apply hover and selection colors
	arrow.setFillColor(hovered ? Color(255, 220, 155) : (highlighted ? Color(255, 240, 120) : Color(242, 190, 85)));
	arrow.setOutlineThickness(2);
	arrow.setOutlineColor(highlighted ? Color(170, 105, 20) : Color(95, 49, 22));

	window.draw(arrow);
}

// Draw all streets and optional arrowheads
void GraphRenderer::drawEdges(RenderWindow& window, const Graph& graph, const bool* edges, bool arrowheads, int hoveredEdge, bool hideSelected)
{
	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		// Retrieve the edge and its endpoints
		const Edge* e = graph.getEdge(i);
		const GraphVertex* a = graph.getVertex(e->from);
		const GraphVertex* b = graph.getVertex(e->to);

		// Calculate street direction and length
		float dx = b->x - a->x, dy = b->y - a->y;
		float length = sqrt(dx * dx + dy * dy);

		bool hovered = i == hoveredEdge;

		// Visually hide selected streets without removing graph data
		if (hideSelected && edges[i])
		{
			// Preview a removed street when hovered
			if (hovered)
			{
				RectangleShape preview({ length, 3.f });

				preview.setOrigin({ 0.f, 1.5f });
				preview.setPosition({ a->x, a->y });
				preview.setRotation(radians(atan2(dy, dx)));
				preview.setFillColor(Color(255, 220, 155, 110));

				window.draw(preview);
			}

			continue;
		}

		// Increase street thickness when selected or hovered
		RectangleShape line({ length, hovered ? (edges[i] ? 10.f : 6.f) : (edges[i] ? 8.f : 4.f) });

		// Align the street between its endpoints
		line.setOrigin({ 0, line.getSize().y / 2 });
		line.setPosition({ a->x, a->y });
		line.setRotation(radians(atan2(dy, dx)));

		// Apply street colors and outline
		line.setFillColor(hovered ? Color(255, 220, 155) : (edges[i] ? Color(255, 240, 120) : Color(242, 190, 85)));
		line.setOutlineThickness(2);
		line.setOutlineColor(edges[i] ? Color(170, 105, 20) : Color(95, 49, 22));

		window.draw(line);

		// Draw arrowheads immediately if requested
		if (arrowheads)
		{
			drawArrowhead(window, graph, i, edges[i], i == hoveredEdge);
		}
	}
}

// Draw the graph with explicit vertex states, captions and edge labels
void GraphRenderer::drawStates(RenderWindow& window, const Graph& graph, const int* vertexStates, const bool* edges, Vector2f mouse, const string* captions, const string* edgeLabels, bool captionsAvoidEdges, int hoveredEdge, bool hideSelected)
{
	// Draw streets first; delay arrowheads if labels exist
	drawEdges(window, graph, edges, edgeLabels == NULL, hoveredEdge, hideSelected);

	// Draw vertices using their assigned chest states
	for (int i = 0; i < graph.getVertexCount(); i++)
	{
		const GraphVertex* v = graph.getVertex(i);
		Vector2f pos(v->x, v->y);

		chest.draw(window, v->label, pos, vertexStates[i], chest.contains(pos, mouse));
	}

	// Draw optional vertex captions
	if (captions != NULL)
	{
		for (int i = 0; i < graph.getVertexCount(); i++)
		{
			if (!captions[i].empty())
			{
				const GraphVertex* v = graph.getVertex(i);
				bool above = false;

				// Find the side with fewer connected streets
				if (captionsAvoidEdges)
				{
					int streetsAbove = 0, streetsBelow = 0;

					for (int k = 0; k < graph.getEdgeCount(); k++)
					{
						const Edge* e = graph.getEdge(k);

						// Find the opposite endpoint of an incident edge
						int other = e->from == i ? e->to : (e->to == i ? e->from : -1);

						// Ignore edges not connected to this vertex
						if (other < 0)
						{
							continue;
						}

						// Calculate the vertical displacement
						float dy = graph.getVertex(other)->y - v->y;

						// Count streets above and below the vertex
						if (dy < -20.f)
						{
							streetsAbove++;
						}
						else if (dy > 20.f)
						{
							streetsBelow++;
						}
					}

					// Prefer the less crowded side
					above = streetsAbove < streetsBelow;
				}

				chest.drawCaption(window, captions[i], Vector2f(v->x, v->y), above);
			}
		}
	}

	// Draw delayed arrowheads before edge labels
	if (edgeLabels != NULL)
	{
		for (int i = 0; i < graph.getEdgeCount(); i++)
		{
			// Skip visually removed streets
			if (!hideSelected || !edges[i])
			{
				drawArrowhead(window, graph, i, edges[i], i == hoveredEdge);
			}
		}
	}

	// Draw edge labels last to keep their values visible
	if (edgeLabels != NULL)
	{
		for (int i = 0; i < graph.getEdgeCount(); i++)
		{
			// Skip empty labels
			if (!edgeLabels[i].empty())
			{
				const Edge* e = graph.getEdge(i);
				const GraphVertex* a = graph.getVertex(e->from);
				const GraphVertex* b = graph.getVertex(e->to);

				// Place the label at the edge midpoint
				chest.drawTagAt(window, edgeLabels[i], Vector2f((a->x + b->x) / 2.f, (a->y + b->y) / 2.f), labelSize);
			}
		}
	}
}

// Draw the graph using basic vertex selection
void GraphRenderer::draw(RenderWindow& window, const Graph& graph, const bool* vertices, const bool* edges, Vector2f mouse, int target, int hoveredEdge)
{
	// Draw streets and arrowheads
	drawEdges(window, graph, edges, true, hoveredEdge);

	for (int i = 0; i < graph.getVertexCount(); i++)
	{
		const GraphVertex* v = graph.getVertex(i);
		Vector2f pos(v->x, v->y);

		// Keep unselected chests closed
		int chestState = 0;

		if (vertices[i])
		{
			// Open selected chests that satisfy the target condition
			if (target == -2 || (target >= 0 && graph.hasEdge(target, i)))
			{
				chestState = 1;
			}
			else
			{
				// Highlight incorrect selections
				chestState = 3;
			}
		}

		chest.draw(window, v->label, pos, chestState, chest.contains(pos, mouse));
	}
}

// Return the ID of the vertex under the mouse
int GraphRenderer::pickVertex(const Graph& graph, Vector2f mouse) const
{
	for (int i = 0; i < graph.getVertexCount(); i++)
	{
		const GraphVertex* v = graph.getVertex(i);

		// Check whether the mouse lies inside the chest
		if (chest.contains({ v->x, v->y }, mouse))
		{
			return i;
		}
	}

	// No vertex was selected
	return -1;
}

// Return the closest edge within the selection tolerance
int GraphRenderer::pickEdge(const Graph& graph, Vector2f mouse) const
{
	int best = -1;

	// Maximum squared selection distance
	float bestDistance = 18 * 18;

	for (int i = 0; i < graph.getEdgeCount(); i++)
	{
		const Edge* e = graph.getEdge(i);
		const GraphVertex* a = graph.getVertex(e->from);
		const GraphVertex* b = graph.getVertex(e->to);

		// Calculate the edge vector and squared length
		float dx = b->x - a->x, dy = b->y - a->y;
		float length = dx * dx + dy * dy;

		// Ignore zero-length edges
		if (length == 0)
		{
			continue;
		}

		// Project the mouse position onto the edge
		float t = ((mouse.x - a->x) * dx + (mouse.y - a->y) * dy) / length;

		// Ignore projections outside the edge segment
		if (t < 0 || t > 1)
		{
			continue;
		}

		// Calculate the squared distance from the mouse to the edge
		float x = mouse.x - a->x - t * dx, y = mouse.y - a->y - t * dy;
		float d = x * x + y * y;

		// Keep the closest edge within the tolerance
		if (d < bestDistance)
		{
			bestDistance = d;
			best = i;
		}
	}

	return best;
}