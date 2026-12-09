#pragma once
#include <SFML/Graphics.hpp>
#include "TreeNode.h"
#include "ChestRenderer.h"
using namespace sf;

class TreeRenderer
{
private:
	static const int MAX_NODES = 100;

	TreeNode* nodes[MAX_NODES];
	int nodeIds[MAX_NODES];

	Vector2f positions[MAX_NODES];
	Vector2f animationStart[MAX_NODES];

	int states[MAX_NODES];
	int nodeCount;
	
	// Animation and selection variables
	Clock animationClock;
	Vector2f getDrawPosition(int index) const;
	
	int hoveredNodeId;
	int selectedNodeId;
	bool hideUnopenedValues;

	// Rendering and spacing variables
	ChestRenderer chestRenderer;
	float startY;
	float verticalSpacing;

	int treeDepth(TreeNode* node) const;
	float placeNodes(TreeNode* node, int depth, float leafSpacing);
	int findNodeIndex(int nodeId) const;
	void shiftSubtree(TreeNode* node, float amount);
	void getContour(TreeNode* node, int level, float& minimum, float& maximum) const;
	void moveTreeToCenter();

public:
	TreeRenderer();
	void setHoveredNode(int nodeId);
	void setSelectedNode(int nodeId);
	void setTree(TreeNode* root);
	void draw(RenderWindow& window);
	void drawBalanceBadges(RenderWindow& window, const Font& font);
	void drawSizeBadges(RenderWindow& window, const Font& font);
	int getClickedNode(Vector2f mousePosition) const;
	void setChestState(int nodeId, int state);
	void resetChestStates();
	void setHideUnopenedValues(bool hide);
};
