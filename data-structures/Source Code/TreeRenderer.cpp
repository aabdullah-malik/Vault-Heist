#include "NumberToString.h"
#include "TreeRenderer.h"
#include <cmath>

TreeRenderer::TreeRenderer()
{
	nodeCount = 0;
	hoveredNodeId = -1;
	selectedNodeId = -1;
	hideUnopenedValues = false;
	startY = 310.0f;
	verticalSpacing = 145.0f;

	for (int i = 0; i < MAX_NODES; i++)
	{
		nodes[i] = NULL;
		nodeIds[i] = -1;
		positions[i] = { 0.0f, 0.0f };
		animationStart[i] = { 0.0f, 0.0f };
		states[i] = 0;
	}
}

void TreeRenderer::setHoveredNode(int nodeId)
{
	hoveredNodeId = nodeId;
}

void TreeRenderer::setSelectedNode(int nodeId)
{
	selectedNodeId = nodeId;
}

// It is used to calculate vertical spacing and determine 
// how many levels two sibling subtrees share
int TreeRenderer::treeDepth(TreeNode* node) const
{
	if (node == NULL) return 0;
	int left = treeDepth(node->left);
	int right = treeDepth(node->right);
	return 1 + (left > right ? left : right);
}

// It moves a node and all its descendants horizontally
// this is necessary because moving only the parent would leave its children behind
void TreeRenderer::shiftSubtree(TreeNode* node, float amount)
{
	if (node == NULL) return;
	for (int i = 0; i < nodeCount; i++)
	{
		if (nodes[i] == node)
		{
			positions[i].x += amount;
			break;
		}
	}
	shiftSubtree(node->left, amount);
	shiftSubtree(node->right, amount);
}

// Find subtree boundaries
// It is used by placeNodes() to determine whether the left and right subtrees are too close together
void TreeRenderer::getContour(TreeNode* node, int level,
	float& minimum, float& maximum) const
{
	if (node == NULL) return;
	if (level == 0)
	{
		for (int i = 0; i < nodeCount; i++)
		{
			if (nodes[i] == node)
			{
				if (positions[i].x < minimum)
				{
					minimum = positions[i].x;
				}
				if (positions[i].x > maximum) 
				{
					maximum = positions[i].x;
				}
				return;
			}
		}
		return;
	}
	getContour(node->left, level - 1, minimum, maximum);
	getContour(node->right, level - 1, minimum, maximum);
}

// Calculate chest positions
float TreeRenderer::placeNodes(TreeNode* node, int depth, float leafSpacing)
{
	if (node == NULL) return 0.0f;
	if (nodeCount >= MAX_NODES) return 0.0f;

	int index = nodeCount++;
	nodes[index] = node;
	nodeIds[index] = node->id;
	states[index] = 0;
	positions[index] = { 0.0f, startY + depth * verticalSpacing };

	if (node->left == NULL && node->right == NULL)
	{
		return 0.0f;
	}

	// the function recursively calculates the positions of the children before finalizing the parent's horizontal position
	if (node->left != NULL)
	{
		placeNodes(node->left, depth + 1, leafSpacing);
	}
	if (node->right != NULL)
	{
		placeNodes(node->right, depth + 1, leafSpacing);
	}

	if (node->left != NULL && node->right != NULL)
	{
		// Compare both subtree contours at EVERY shared depth.
		// Shift the whole right subtree, not just one chest.
		float requiredShift = 0.0f;
		int leftDepth = treeDepth(node->left);
		int rightDepth = treeDepth(node->right);
		int shared = leftDepth < rightDepth ? leftDepth : rightDepth;
		for (int level = 0; level < shared; level++)
		{
			float leftMin = 1000000.0f, leftMax = -1000000.0f;
			float rightMin = 1000000.0f, rightMax = -1000000.0f;
			getContour(node->left, level, leftMin, leftMax);
			getContour(node->right, level, rightMin, rightMax);
			float shift = leftMax + leafSpacing - rightMin;
			if (shift > requiredShift) requiredShift = shift;
		}
		shiftSubtree(node->right, requiredShift);
		int leftIndex = -1, rightIndex = -1;
		for (int i = 0; i < nodeCount; i++)
		{
			if (nodes[i] == node->left) leftIndex = i;
			if (nodes[i] == node->right) rightIndex = i;
		}
		if (leftIndex >= 0 && rightIndex >= 0)
		{
			positions[index].x = (positions[leftIndex].x + positions[rightIndex].x) / 2.0f;
		}
	}
	else
	{
		TreeNode* child = node->left != NULL ? node->left : node->right;
		for (int i = 0; i < nodeCount; i++)
		{
			if (nodes[i] == child)
			{
				float offset = leafSpacing * 0.45f;
				positions[index].x = positions[i].x + (node->left != NULL ? offset : -offset);
				break;
			}
		}
	}
	return positions[index].x;
}

// this function adjusts them to fit the gameplay area
void TreeRenderer::moveTreeToCenter()
{
	if (nodeCount == 0) return;
	float rootX = positions[0].x;
	float minX = positions[0].x, maxX = positions[0].x;
	for (int i = 1; i < nodeCount; i++)
	{
		if (positions[i].x < minX) minX = positions[i].x;
		if (positions[i].x > maxX) maxX = positions[i].x;
	}

	// Root is always exactly under the alarm bar's center.
	// Scale horizontal offsets only when a side would cross the play area.
	float leftSpan = rootX - minX;
	float rightSpan = maxX - rootX;
	float scale = 1.0f;
	if (leftSpan > 300.0f)
	{
		scale = 300.0f / leftSpan;
	}

	if (rightSpan > 300.0f && 300.0f / rightSpan < scale)
	{
		scale = 300.0f / rightSpan;
	}
	for (int i = 0; i < nodeCount; i++)
	{
		positions[i].x = 800.0f + (positions[i].x - rootX) * scale;
	}

	// Pick the largest chest size that fits neighboring nodes on each row.
	float chestWidth = 175.0f;
	if (nodeCount > 9) chestWidth = 160.0f;
	if (nodeCount > 13) chestWidth = 145.0f;

	float nearest = 100000.0f;
	for (int i = 0; i < nodeCount; i++)
	{
		for (int j = i + 1; j < nodeCount; j++)
		{
			if (std::abs(positions[i].y - positions[j].y) < 1.0f)
			{
				float gap = std::abs(positions[i].x - positions[j].x);
				if (gap < nearest) nearest = gap;
			}
		}
	}

	// A chest must not cover the entire edge to the next depth.
	float verticalLimit = verticalSpacing * 0.82f;
	if (chestWidth > verticalLimit) chestWidth = verticalLimit;
	if (nearest < chestWidth + 6.0f)
	{
		chestWidth = nearest - 6.0f;
	}
	if (chestWidth < 70.0f) chestWidth = 70.0f;
	chestRenderer.setSize(chestWidth, chestWidth * (118.0f / 150.0f));
}

// Build or update the displayed tree
void TreeRenderer::setTree(TreeNode* root)
{
	int oldIds[MAX_NODES];
	Vector2f oldPositions[MAX_NODES];
	int oldCount = nodeCount;
	for (int i = 0; i < oldCount; i++)
	{
		oldIds[i] = nodeIds[i];
		oldPositions[i] = getDrawPosition(i);
	}
	nodeCount = 0;
	hoveredNodeId = -1;
	selectedNodeId = -1;
	if (root == NULL) return;

	int depth = treeDepth(root);
	startY = 310.0f;
	verticalSpacing = 135.0f;
	// Keep the final row above the bottom gameplay controls.
	if (depth > 1 && (depth - 1) * verticalSpacing > 405.0f)
	{
		verticalSpacing = 405.0f / (depth - 1);
	}

	// The separation is calculated between the contours of sibling subtrees.
	placeNodes(root, 0, 150.0f);
	moveTreeToCenter();

	for (int i = 0; i < nodeCount; i++)
	{
		animationStart[i] = positions[i];
		for (int j = 0; j < oldCount; j++)
		{
			if (nodes[i]->id == oldIds[j])
			{
				animationStart[i] = oldPositions[j];
				break;
			}
		}
	}
	animationClock.restart();
}

Vector2f TreeRenderer::getDrawPosition(int index) const
{
	// The animation lasts 0.42 seconds
	float progress = animationClock.getElapsedTime().asSeconds() / 0.42f;
	if (progress >= 1.0f)
	{
		return positions[index];
	}
	if (progress < 0.0f)
	{
		progress = 0.0f;
	}
	float eased = progress * progress * (3.0f - 2.0f * progress);
	return animationStart[index] + (positions[index] - animationStart[index]) * eased;
}

int TreeRenderer::findNodeIndex(int nodeId) const
{
	for (int i = 0; i < nodeCount; i++)
	{
		if (nodes[i]->id == nodeId)
		{
			return i;
		}
	}

	return -1;
}

void TreeRenderer::draw(RenderWindow& window)
{
	// Draw all connections before drawing any chests.
	for (int i = 0; i < nodeCount; i++)
	{
		TreeNode* children[2] = {
			nodes[i]->left,
			nodes[i]->right
		};

		for (int j = 0; j < 2; j++)
		{
			if (children[j] == NULL)
			{
				continue;
			}

			int childIndex = findNodeIndex(children[j]->id);

			if (childIndex == -1)
			{
				continue;
			}

			Vector2f start = getDrawPosition(i);
			Vector2f end = getDrawPosition(childIndex);

			float dx = end.x - start.x;
			float dy = end.y - start.y;

			float length = std::sqrt(dx * dx + dy * dy);

			if (length <= 0.0f)
			{
				continue;
			}

			float angle = std::atan2(dy, dx) * 180.0f / 3.14159265f;

			// Soft glow around the connection.
			RectangleShape glow({ length, 13.0f });
			glow.setOrigin({ 0.0f, 6.5f });
			glow.setPosition(start);
			glow.setRotation(degrees(angle));
			glow.setFillColor(Color(255, 174, 44, 55));
			window.draw(glow);

			// Dark border makes the gold line stand out.
			RectangleShape border({ length, 9.0f });
			border.setOrigin({ 0.0f, 4.5f });
			border.setPosition(start);
			border.setRotation(degrees(angle));
			border.setFillColor(Color(75, 36, 20, 240));
			window.draw(border);

			// Main gold connection.
			RectangleShape gold({ length, 5.0f });
			gold.setOrigin({ 0.0f, 2.5f });
			gold.setPosition(start);
			gold.setRotation(degrees(angle));
			gold.setFillColor(Color(255, 196, 75));
			window.draw(gold);

			// Thin bright center highlight.
			RectangleShape highlight({ length, 1.5f });
			highlight.setOrigin({ 0.0f, 0.75f });
			highlight.setPosition(start);
			highlight.setRotation(degrees(angle));
			highlight.setFillColor(Color(255, 236, 165));
			window.draw(highlight);
		}
	}

	// Chests cover the connection endpoints.
	for (int i = 0; i < nodeCount; i++)
	{
		bool hovered = nodes[i]->id == hoveredNodeId;
		int state = states[i];
		if (nodes[i]->id == selectedNodeId && state == 0) state = 3;

		chestRenderer.draw(
			window,
			(hideUnopenedValues && state != 1 ? -1 : nodes[i]->value),
			getDrawPosition(i),
			state,
			hovered
		);
	}
}

int TreeRenderer::getClickedNode(Vector2f mousePosition) const
{
	for (int i = 0; i < nodeCount; i++)
	{
		if (chestRenderer.contains(getDrawPosition(i), mousePosition))
		{
			return nodes[i]->id;
		}
	}

	return -1;
}

void TreeRenderer::setChestState(int nodeId, int state)
{
	int index = findNodeIndex(nodeId);

	if (index >= 0 && state >= 0 && state <= 4)
	{
		states[index] = state;
	}
}

void TreeRenderer::resetChestStates()
{
	for (int i = 0; i < nodeCount; i++)
	{
		states[i] = 0;
	}
}

void TreeRenderer::setHideUnopenedValues(bool hide) 
{
	hideUnopenedValues = hide; 
}

// Displays AVL balance factors, coloring violations red
void TreeRenderer::drawBalanceBadges(RenderWindow& window, const Font& font)
{
	for (int i = 0; i < nodeCount; i++)
	{
		int leftHeight = nodes[i]->left == NULL ? 0 : nodes[i]->left->getHeight();
		int rightHeight = nodes[i]->right == NULL ? 0 : nodes[i]->right->getHeight();
		int bf = leftHeight - rightHeight;

		bool violation = bf < -1 || bf > 1;

		CircleShape badge(22.0f);
		badge.setOrigin({ 22.0f, 22.0f });
		badge.setPosition({ getDrawPosition(i).x + 53.0f, getDrawPosition(i).y - 38.0f });
		badge.setFillColor(violation ? Color(150, 33, 49, 245) : Color(30, 112, 67, 245));
		badge.setOutlineThickness(2.0f);
		badge.setOutlineColor(Color(255, 220, 145));
		window.draw(badge);

		std::string label = bf > 0 ? "+" + intToString(bf) : intToString(bf);
		Text text(font, label, 18);
		text.setStyle(Text::Bold);
		text.setFillColor(Color::White);
		
		FloatRect bounds = text.getLocalBounds();
		text.setOrigin({ bounds.position.x + bounds.size.x / 2.0f,
			bounds.position.y + bounds.size.y / 2.0f });
		text.setPosition(badge.getPosition());
		window.draw(text);
	}
}

// Displays stored subtree sizes and highlights incorrect metadata
void TreeRenderer::drawSizeBadges(RenderWindow& window, const Font& font)
{
	for (int i = 0; i < nodeCount; i++)
	{
		// Get the sizes of the left and right subtrees
		int leftSize = nodes[i]->left == NULL ? 0 : nodes[i]->left->getSize();
		int rightSize = nodes[i]->right == NULL ? 0 : nodes[i]->right->getSize();
		bool correct = nodes[i]->getSize() == 1 + leftSize + rightSize;
		
		RectangleShape badge({ 79.0f, 27.0f });
		badge.setOrigin({ 39.5f, 13.5f });
		badge.setPosition({ getDrawPosition(i).x + 52.0f, getDrawPosition(i).y - 37.0f });
		badge.setFillColor(correct ? Color(29, 102, 66, 240) : Color(156, 36, 48, 245));
		badge.setOutlineThickness(2.0f);
		badge.setOutlineColor(Color(255, 220, 145));
		window.draw(badge);
		
		Text text(font, "sz:" + intToString(nodes[i]->getSize()), 15);
		text.setStyle(Text::Bold);
		
		text.setFillColor(Color::White);
		FloatRect bounds = text.getLocalBounds();
		text.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
		text.setPosition(badge.getPosition());
		window.draw(text);
	}
}
