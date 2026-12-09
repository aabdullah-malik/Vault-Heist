#pragma once
#include <SFML/Graphics.hpp>
#include <string>

// Draws a max heap two ways: as a tree of campaign chests (top) and as a
// row of wood/gold array cells (bottom, wrapping onto more rows if needed).
// It only draws a copy of the values it is given, so the Sandbox can replay
// recorded events on a snapshot one step at a time.
class HeapView
{
public:
	static const int MAX_CELLS = 100;

	static const int HIGHLIGHT_NONE = 0;
	static const int HIGHLIGHT_BLUE = 1;  // comparing / visiting
	static const int HIGHLIGHT_GOLD = 2;  // swapped / result

private:
	static const int MIN_CELL_WIDTH = 28;
	static const int ROW_PITCH = 100;     // height of one row of array cells with its labels

	sf::FloatRect area;      // whole drawing area given by the Sandbox
	sf::FloatRect treeArea;  // upper part: the heap tree
	float arrayTop;          // lower part starts here: the array

	sf::Texture closedTexture;
	sf::Texture glowingTexture;
	sf::Font chestFont;

	int values[MAX_CELLS];
	int size;      // cells in the array (heap + sorted region)
	int heapSize;  // cells still in the active heap

	// Layout numbers, recalculated whenever the size or area changes
	int cellsPerRow;
	int rowCount;
	float cellWidth;
	float scale;       // chest size, 1.0 = campaign size
	float rowHeight;   // vertical gap between tree levels
	float topMargin;

	int highlightA;
	int highlightB;
	int highlightColor;
	std::string highlightLabel;

	sf::Vector2f mouse;

	void relayout();
	int levelCount(int cells) const;
	int depthOf(int index) const;
	sf::Vector2f nodePosition(int index) const;
	sf::FloatRect cellRect(int index) const;
	bool isHighlighted(int index) const;
	bool chestContains(int index, sf::Vector2f point) const;
	int hoveredIndex() const;

	void drawTree(sf::RenderTarget& target, const sf::Font& font) const;
	void drawCell(sf::RenderTarget& target, const sf::Font& font, int index) const;
	void drawRegionBars(sf::RenderTarget& target, const sf::Font& font) const;
	void drawBar(sf::RenderTarget& target, const sf::Font& font, int from, int to, sf::Color color,
		const std::string& label, bool showLabel) const;
	void drawArray(sf::RenderTarget& target, const sf::Font& font) const;
	void drawTooltip(sf::RenderTarget& target, const sf::Font& font) const;

public:
	HeapView();

	void setArea(sf::FloatRect newArea);
	void setState(const int newValues[], int newSize, int newHeapSize);
	void setHighlight(int a, int b, int color, const std::string& label);
	void clearHighlight();
	void setMouse(sf::Vector2f point);
	int getClickedIndex(sf::Vector2f point) const;

	void draw(sf::RenderTarget& target, const sf::Font& font) const;
};
