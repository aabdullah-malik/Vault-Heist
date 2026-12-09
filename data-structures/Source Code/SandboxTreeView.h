#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "TreeNode.h"

// Draws any TreeNode* tree (Binary Tree, BST or AVL) as campaign chests.
// Layout: x = inorder position, y = depth, scaled to fit the drawing area.
// The view does NOT own the nodes: the data structure that built them deletes them.
class SandboxTreeView
{
public:
	static const int MAX_NODES = 100;

	// Node states (each one also gets a text label, never colour alone)
	static const int STATE_NORMAL = 0;    // closed chest
	static const int STATE_VISITING = 1;  // glowing chest, blue label
	static const int STATE_RESULT = 2;    // glowing chest, gold label
	static const int STATE_SKIPPED = 3;   // faded closed chest, grey label
	static const int STATE_DONE = 4;      // open chest, purple label

	// Campaign chest size (ChestRenderer draws 150 x 118) and the smallest size we allow
	static const int CHEST_WIDTH = 150;
	static const int CHEST_HEIGHT = 118;
	static const int MIN_CHEST_WIDTH = 22;

	// Shared drawing helpers (HeapView uses them too, so both views look the same)
	static void drawGoldLine(sf::RenderTarget& target, sf::Vector2f from, sf::Vector2f to, float scale);
	static void drawChest(sf::RenderTarget& target, const sf::Texture& texture, sf::Vector2f center,
		float width, float height, sf::Color tint);
	static void drawChestValue(sf::RenderTarget& target, const sf::Font& font, int value,
		sf::Vector2f center, float scale);
	static void drawTag(sf::RenderTarget& target, const sf::Font& font, const std::string& text,
		sf::Vector2f topCenter, sf::Color fill, sf::Color textColor);
	static void drawOutlinedText(sf::RenderTarget& target, const sf::Font& font, const std::string& text,
		unsigned int size, sf::Vector2f center, sf::Color color);
	static void drawTooltipBox(sf::RenderTarget& target, const sf::Font& font, const std::string lines[],
		int lineCount, sf::Vector2f mouse);
	static sf::Color tagFill(int state);

private:
	sf::FloatRect area;
	TreeNode* root;
	bool showAvlInfo;  // height + balance badge on every chest

	sf::Texture closedTexture;
	sf::Texture openTexture;
	sf::Texture glowingTexture;
	sf::Font chestFont;  // Georgia Bold, like the campaign chest numbers

	// Layout of the current tree, in inorder order
	TreeNode* nodes[MAX_NODES];
	int nodeDepth[MAX_NODES];
	float nodeX[MAX_NODES];
	float nodeY[MAX_NODES];
	int nodeCount;
	float scale;  // 1.0 = campaign chest size

	// Marked nodes, looked up by node id
	int markIds[MAX_NODES];
	int markStates[MAX_NODES];
	std::string markLabels[MAX_NODES];
	int markCount;

	sf::Vector2f mouse;

	void collectInorder(TreeNode* node, int depth, int& maxDepth);
	void buildLayout();
	int findIndexOf(TreeNode* node) const;
	int findMark(int id) const;
	int heightOf(TreeNode* node) const;

	void drawNode(sf::RenderTarget& target, const sf::Font& font, int index) const;
	void drawAvlBadges(sf::RenderTarget& target, const sf::Font& font, int index) const;
	void drawTooltip(sf::RenderTarget& target, const sf::Font& font) const;

public:
	SandboxTreeView();

	void setArea(sf::FloatRect newArea);
	void setTree(TreeNode* newRoot);
	void setShowAvlInfo(bool on);

	void clearMarks();
	void markNode(int id, int state, const std::string& label);

	void setMouse(sf::Vector2f point);
	TreeNode* getNodeAt(sf::Vector2f point) const;

	void draw(sf::RenderTarget& target, const sf::Font& font) const;
};
