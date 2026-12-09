#include "HeapView.h"
#include "NumberToString.h"
#include "SandboxTreeView.h"
#include <iostream>

using namespace sf;
using namespace std;

// Loads the chest textures and chest font; starts empty with no highlight
HeapView::HeapView()
{
	bool closedLoaded = closedTexture.loadFromFile("assets/images/chests/chest_closed.png");
	bool glowingLoaded = glowingTexture.loadFromFile("assets/images/chests/chest_glowing.png");

	bool fontLoaded = chestFont.openFromFile("assets/fonts/georgiab.ttf");
	if (!fontLoaded)
	{
		fontLoaded = chestFont.openFromFile("assets/fonts/corbel.ttf");
	}

	// SandboxTreeView::drawChest() falls back to a plain box for a missing texture
	if (!closedLoaded || !glowingLoaded || !fontLoaded)
	{
		cout << "Heap view: could not load chest images or font" << endl;
	}

	area = FloatRect({ 0.0f, 0.0f }, { 100.0f, 100.0f });
	size = 0;
	heapSize = 0;
	highlightA = -1;
	highlightB = -1;
	highlightColor = HIGHLIGHT_NONE;
	highlightLabel = "";
	mouse = { -1000.0f, -1000.0f };

	relayout();
}

void HeapView::setArea(FloatRect newArea)
{
	area = newArea;
	relayout();
}

// Copies the values to draw (at most MAX_CELLS)
void HeapView::setState(const int newValues[], int newSize, int newHeapSize)
{
	if (newSize > MAX_CELLS)
	{
		newSize = MAX_CELLS;
	}

	for (int i = 0; i < newSize; i++)
	{
		values[i] = newValues[i];
	}

	size = newSize;
	heapSize = newHeapSize;

	if (heapSize > size)
	{
		heapSize = size;
	}

	relayout();
}

// Highlights one or two cells (b = -1 for just one) with a colour and a text label
void HeapView::setHighlight(int a, int b, int color, const string& label)
{
	highlightA = a;
	highlightB = b;
	highlightColor = color;
	highlightLabel = label;
}

void HeapView::clearHighlight()
{
	setHighlight(-1, -1, HIGHLIGHT_NONE, "");
}

void HeapView::setMouse(Vector2f point)
{
	mouse = point;
}

bool HeapView::isHighlighted(int index) const
{
	return highlightColor != HIGHLIGHT_NONE && (index == highlightA || index == highlightB);
}

// Number of tree levels needed for this many cells (level k holds 2^k cells)
int HeapView::levelCount(int cells) const
{
	int levels = 0;
	int capacity = 0;
	int levelSize = 1;

	while (capacity < cells)
	{
		capacity += levelSize;
		levelSize *= 2;
		levels++;
	}

	return levels;
}

// Depth of an index: root (0) is depth 0, indices 1-2 depth 1, 3-6 depth 2, ...
int HeapView::depthOf(int index) const
{
	return levelCount(index + 1) - 1;
}

// Splits the area (array at the bottom, tree above) and sizes the chests and cells
void HeapView::relayout()
{
	// Array: as many cells per row as fit at MIN_CELL_WIDTH, wrapping onto more rows
	int maxPerRow = (int)(area.size.x / MIN_CELL_WIDTH);

	if (maxPerRow < 1)
	{
		maxPerRow = 1;
	}

	cellsPerRow = size;

	if (cellsPerRow > maxPerRow)
	{
		cellsPerRow = maxPerRow;
	}
	if (cellsPerRow < 1)
	{
		cellsPerRow = 1;
	}

	rowCount = (size + cellsPerRow - 1) / cellsPerRow;

	if (rowCount < 1)
	{
		rowCount = 1;
	}

	cellWidth = area.size.x / cellsPerRow;

	if (cellWidth > 60.0f)
	{
		cellWidth = 60.0f;
	}

	float arrayHeight = 28.0f + rowCount * ROW_PITCH;
	arrayTop = area.position.y + area.size.y - arrayHeight;
	treeArea = FloatRect(area.position, { area.size.x, arrayTop - area.position.y - 8.0f });

	// Tree: chests shrink to fit the widest (bottom) level and the number of levels
	int levels = levelCount(heapSize);
	int bottomSlots = 1;

	for (int i = 1; i < levels; i++)
	{
		bottomSlots *= 2;
	}

	float slotWidth = treeArea.size.x / bottomSlots;
	float guessRow = 0.0f;

	if (levels > 1)
	{
		guessRow = (treeArea.size.y - SandboxTreeView::CHEST_HEIGHT - 50.0f) / (levels - 1);
	}

	scale = 1.0f;

	if (slotWidth * 0.9f < SandboxTreeView::CHEST_WIDTH * scale)
	{
		scale = slotWidth * 0.9f / SandboxTreeView::CHEST_WIDTH;
	}
	if (levels > 1 && guessRow * 0.72f < SandboxTreeView::CHEST_HEIGHT * scale)
	{
		scale = guessRow * 0.72f / SandboxTreeView::CHEST_HEIGHT;
	}
	if (scale * SandboxTreeView::CHEST_WIDTH < SandboxTreeView::MIN_CHEST_WIDTH)
	{
		scale = (float)SandboxTreeView::MIN_CHEST_WIDTH / SandboxTreeView::CHEST_WIDTH;
	}

	// Room for the [index] above the root and the label below the last level
	float halfHeight = SandboxTreeView::CHEST_HEIGHT * scale / 2.0f;
	topMargin = halfHeight + 22.0f;
	rowHeight = 0.0f;

	if (levels > 1)
	{
		rowHeight = (treeArea.size.y - topMargin - halfHeight - 26.0f) / (levels - 1);

		if (rowHeight > 150.0f)
		{
			rowHeight = 150.0f;
		}
	}
}

// Index i sits at position (i - first index of its level) within its level
Vector2f HeapView::nodePosition(int index) const
{
	int depth = depthOf(index);
	int levelStart = 0;
	int levelSize = 1;

	for (int d = 0; d < depth; d++)
	{
		levelStart += levelSize;
		levelSize *= 2;
	}

	int position = index - levelStart;
	float x = treeArea.position.x + (position + 0.5f) * treeArea.size.x / levelSize;
	float y = treeArea.position.y + topMargin + depth * rowHeight;

	return { x, y };
}

// Rectangle of array cell i: row = i / cellsPerRow, each row centred in the area
FloatRect HeapView::cellRect(int index) const
{
	int row = index / cellsPerRow;
	int column = index % cellsPerRow;
	int inThisRow = size - row * cellsPerRow;

	if (inThisRow > cellsPerRow)
	{
		inThisRow = cellsPerRow;
	}

	float startX = area.position.x + (area.size.x - cellWidth * inThisRow) / 2.0f;
	float y = arrayTop + 28.0f + row * ROW_PITCH + 24.0f;

	return FloatRect({ startX + column * cellWidth + 2.0f, y }, { cellWidth - 4.0f, 40.0f });
}

// True when the point is on the chest of active-heap index i
bool HeapView::chestContains(int index, Vector2f point) const
{
	Vector2f p = nodePosition(index);
	float halfWidth = SandboxTreeView::CHEST_WIDTH * scale / 2.0f;
	float halfHeight = SandboxTreeView::CHEST_HEIGHT * scale / 2.0f;

	return point.x >= p.x - halfWidth && point.x <= p.x + halfWidth &&
		point.y >= p.y - halfHeight && point.y <= p.y + halfHeight;
}

// Cell index under the mouse (tree chest or array cell), or -1
int HeapView::hoveredIndex() const
{
	for (int i = 0; i < heapSize; i++)
	{
		if (chestContains(i, mouse))
		{
			return i;
		}
	}

	for (int i = 0; i < size; i++)
	{
		if (cellRect(i).contains(mouse))
		{
			return i;
		}
	}

	return -1;
}

// Active heap as chests: parent(i) = (i - 1) / 2, gold lines first, then chests
void HeapView::drawTree(RenderTarget& target, const Font& font) const
{
	for (int i = 1; i < heapSize; i++)
	{
		SandboxTreeView::drawGoldLine(target, nodePosition((i - 1) / 2), nodePosition(i), scale);
	}

	int hovered = hoveredIndex();

	for (int i = 0; i < heapSize; i++)
	{
		Vector2f center = nodePosition(i);
		const Texture* texture = &closedTexture;
		Color tint = Color::White;
		int tagState = SandboxTreeView::STATE_NORMAL;

		if (isHighlighted(i) && highlightColor == HIGHLIGHT_BLUE)
		{
			texture = &glowingTexture;
			tint = Color(170, 205, 255);
			tagState = SandboxTreeView::STATE_VISITING;
		}
		else if (isHighlighted(i) && highlightColor == HIGHLIGHT_GOLD)
		{
			texture = &glowingTexture;
			tagState = SandboxTreeView::STATE_RESULT;
		}

		float grow = 1.0f;

		if (hovered == i)
		{
			texture = &glowingTexture;
		}

		float width = SandboxTreeView::CHEST_WIDTH * scale * grow;
		float height = SandboxTreeView::CHEST_HEIGHT * scale * grow;

		SandboxTreeView::drawChest(target, *texture, center, width, height, tint);
		SandboxTreeView::drawChestValue(target, chestFont, values[i], center, scale * grow);

		// Index above the chest links the tree to the array below
		SandboxTreeView::drawOutlinedText(target, font, "[" + intToString(i) + "]", 14,
			{ center.x, center.y - height / 2.0f - 10.0f }, Color(230, 215, 245));

		if (isHighlighted(i) && !highlightLabel.empty())
		{
			Color textColor = Color::White;

			if (tagState == SandboxTreeView::STATE_RESULT)
			{
				textColor = Color(40, 22, 50);
			}

			SandboxTreeView::drawTag(target, font, highlightLabel, { center.x, center.y + height / 2.0f + 3.0f },
				SandboxTreeView::tagFill(tagState), textColor);
		}
	}
}

// One wood/gold cell: brown (active), green (sorted), blue or gold (highlighted)
void HeapView::drawCell(RenderTarget& target, const Font& font, int index) const
{
	FloatRect cell = cellRect(index);

	Color outerFill(126, 70, 32);
	Color innerFill(150, 88, 40);
	Color outline(246, 190, 75);

	if (index >= heapSize)
	{
		outerFill = Color(52, 92, 58);
		innerFill = Color(70, 120, 72);
		outline = Color(150, 220, 140);
	}
	if (isHighlighted(index) && highlightColor == HIGHLIGHT_BLUE)
	{
		outerFill = Color(40, 90, 190);
		innerFill = Color(60, 120, 225);
		outline = Color(170, 210, 255);
	}
	else if (isHighlighted(index) && highlightColor == HIGHLIGHT_GOLD)
	{
		outerFill = Color(200, 140, 40);
		innerFill = Color(235, 180, 60);
		outline = Color(255, 240, 170);
	}

	RectangleShape shadow(cell.size);
	shadow.setPosition({ cell.position.x + 3.0f, cell.position.y + 4.0f });
	shadow.setFillColor(Color(8, 5, 18, 170));
	target.draw(shadow);

	RectangleShape outer(cell.size);
	outer.setPosition(cell.position);
	outer.setFillColor(outerFill);
	outer.setOutlineThickness(2.0f);
	outer.setOutlineColor(outline);
	target.draw(outer);

	RectangleShape inner({ cell.size.x - 6.0f, cell.size.y - 6.0f });
	inner.setPosition({ cell.position.x + 3.0f, cell.position.y + 3.0f });
	inner.setFillColor(innerFill);
	inner.setOutlineThickness(1.0f);
	inner.setOutlineColor(Color(255, 217, 135, 150));
	target.draw(inner);

	Vector2f center = { cell.position.x + cell.size.x / 2.0f, cell.position.y + cell.size.y / 2.0f };
	unsigned int textSize = 20;

	if (cell.size.x < 34.0f)
	{
		textSize = 14;
	}

	Text number(chestFont, intToString(values[index]), textSize);
	number.setStyle(Text::Bold);
	number.setFillColor(Color(255, 248, 222));
	number.setOutlineColor(Color(48, 23, 12));
	number.setOutlineThickness(1.5f);
	FloatRect bounds = number.getLocalBounds();
	number.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
	number.setPosition(center);
	target.draw(number);

	SandboxTreeView::drawOutlinedText(target, font, intToString(index), 12,
		{ center.x, cell.position.y + cell.size.y + 10.0f }, Color(230, 215, 245));

	// Text label above a highlighted cell, so the state is never shown by colour alone
	if (isHighlighted(index) && !highlightLabel.empty())
	{
		SandboxTreeView::drawOutlinedText(target, font, highlightLabel, 14,
			{ center.x, cell.position.y - 12.0f }, outline);
	}
}

// Gold bar under the active heap cells and green bar under the sorted cells, labelled once each
void HeapView::drawRegionBars(RenderTarget& target, const Font& font) const
{
	bool activeLabelled = false;
	bool sortedLabelled = false;

	for (int row = 0; row < rowCount; row++)
	{
		int first = row * cellsPerRow;
		int last = first + cellsPerRow - 1;

		if (last > size - 1)
		{
			last = size - 1;
		}

		// Part of this row in each region: [first, split - 1] active, [split, last] sorted
		int split = heapSize;

		if (split < first)
		{
			split = first;
		}
		if (split > last + 1)
		{
			split = last + 1;
		}

		if (first <= split - 1)
		{
			drawBar(target, font, first, split - 1, Color(240, 184, 80),
				"ACTIVE HEAP (" + intToString(heapSize) + ")", !activeLabelled);
			activeLabelled = true;
		}

		if (split <= last)
		{
			drawBar(target, font, split, last, Color(130, 200, 140),
				"SORTED (" + intToString(size - heapSize) + ")", !sortedLabelled);
			sortedLabelled = true;
		}
	}
}

// One bar under cells from..to (same row), with its label if showLabel is true
void HeapView::drawBar(RenderTarget& target, const Font& font, int from, int to, Color color,
	const string& label, bool showLabel) const
{
	float left = cellRect(from).position.x;
	float right = cellRect(to).position.x + cellRect(to).size.x;
	float y = cellRect(from).position.y + 40.0f + 21.0f;

	RectangleShape bar({ right - left, 3.0f });
	bar.setPosition({ left, y });
	bar.setFillColor(color);
	target.draw(bar);

	if (showLabel)
	{
		SandboxTreeView::drawOutlinedText(target, font, label, 15, { (left + right) / 2.0f, y + 3.0f }, color);
	}
}

// "ARRAY" title, every cell, then the region bars
void HeapView::drawArray(RenderTarget& target, const Font& font) const
{
	SandboxTreeView::drawOutlinedText(target, font, "ARRAY", 18,
		{ area.position.x + area.size.x / 2.0f, arrayTop + 10.0f }, Color(255, 226, 165));

	for (int i = 0; i < size; i++)
	{
		drawCell(target, font, i);
	}

	drawRegionBars(target, font);
}

// Facts about the hovered cell: value, index, depth, parent and region
void HeapView::drawTooltip(RenderTarget& target, const Font& font) const
{
	int index = hoveredIndex();

	if (index == -1)
	{
		return;
	}

	string lines[4];
	int lineCount = 0;

	lines[lineCount++] = "Value: " + intToString(values[index]);
	lines[lineCount++] = "Index: " + intToString(index) + "  Depth: " + intToString(depthOf(index));

	if (index > 0)
	{
		lines[lineCount++] = "Parent index: " + intToString((index - 1) / 2);
	}

	if (index < heapSize)
	{
		lines[lineCount++] = "Region: active heap";
	}
	else
	{
		lines[lineCount++] = "Region: sorted";
	}

	SandboxTreeView::drawTooltipBox(target, font, lines, lineCount, mouse);
}

// Tree on top, array below, tooltip last so it is never covered
void HeapView::draw(RenderTarget& target, const Font& font) const
{
	Vector2f middle = { area.position.x + area.size.x / 2.0f, area.position.y + area.size.y / 2.0f };

	if (size == 0)
	{
		SandboxTreeView::drawOutlinedText(target, font, "Empty heap - press Build Random or Insert", 24,
			middle, Color(255, 226, 165));
		return;
	}

	if (heapSize == 0)
	{
		SandboxTreeView::drawOutlinedText(target, font, "Active heap is empty - all values are sorted", 22,
			{ middle.x, treeArea.position.y + treeArea.size.y / 2.0f }, Color(150, 225, 160));
	}
	else
	{
		drawTree(target, font);
	}

	drawArray(target, font);
	drawTooltip(target, font);
}

int HeapView::getClickedIndex(sf::Vector2f point) const
{
	for (int i = 0; i < heapSize; i++)
	{
		if (chestContains(i, point)) return i;
	}
	for (int i = 0; i < size; i++)
	{
		if (cellRect(i).contains(point)) return i;
	}
	return -1;
}
