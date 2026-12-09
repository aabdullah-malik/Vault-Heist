#include "SandboxTreeView.h"
#include "NumberToString.h"
#include <cmath>
#include <iostream>

using namespace sf;
using namespace std;

// ---------------- Shared drawing helpers ----------------

// Campaign connection: soft glow, dark border, gold line, bright centre (thinner for small chests)
void SandboxTreeView::drawGoldLine(RenderTarget& target, Vector2f from, Vector2f to, float scale)
{
	float dx = to.x - from.x;
	float dy = to.y - from.y;
	float length = std::sqrt(dx * dx + dy * dy);

	if (length <= 0.0f)
	{
		return;
	}

	float t = scale;

	if (t < 0.35f)
	{
		t = 0.35f;
	}
	if (t > 1.0f)
	{
		t = 1.0f;
	}

	float angle = std::atan2(dy, dx) * 180.0f / 3.14159265f;
	float widths[4] = { 13.0f * t, 9.0f * t, 5.0f * t, 1.5f * t };
	Color colors[4] = { Color(255, 174, 44, 55), Color(75, 36, 20, 240), Color(255, 196, 75), Color(255, 236, 165) };

	for (int i = 0; i < 4; i++)
	{
		RectangleShape line({ length, widths[i] });
		line.setOrigin({ 0.0f, widths[i] / 2.0f });
		line.setPosition(from);
		line.setRotation(degrees(angle));
		line.setFillColor(colors[i]);
		target.draw(line);
	}
}

// One chest sprite centred on a point, stretched to width x height, tinted (alpha fades it)
void SandboxTreeView::drawChest(RenderTarget& target, const Texture& texture, Vector2f center,
	float width, float height, Color tint)
{
	Vector2u size = texture.getSize();

	if (size.x == 0 || size.y == 0)
	{
		// Texture missing: brown box like ChestRenderer's fallback
		RectangleShape fallback({ width, height });
		fallback.setOrigin({ width / 2.0f, height / 2.0f });
		fallback.setPosition(center);
		fallback.setFillColor(Color(126, 70, 32, tint.a));
		fallback.setOutlineColor(Color(246, 190, 75, tint.a));
		fallback.setOutlineThickness(3.0f);
		target.draw(fallback);
		return;
	}

	Sprite chest(texture);
	chest.setOrigin({ size.x / 2.0f, size.y / 2.0f });
	chest.setPosition(center);
	chest.setScale({ width / size.x, height / size.y });
	chest.setColor(tint);
	target.draw(chest);
}

// Value written on the chest like the campaign: bold cream text with a dark outline
void SandboxTreeView::drawChestValue(RenderTarget& target, const Font& font, int value,
	Vector2f center, float scale)
{
	unsigned int size = (unsigned int)(32.0f * scale);

	// Never smaller than 13 px, so the value stays readable on small chests
	if (size < 13)
	{
		size = 13;
	}

	float outline = 2.0f * scale;

	if (outline < 1.0f)
	{
		outline = 1.0f;
	}

	Text number(font, intToString(value), size);
	number.setStyle(Text::Bold);
	number.setFillColor(Color(255, 248, 222));
	number.setOutlineColor(Color(48, 23, 12));
	number.setOutlineThickness(outline);

	FloatRect bounds = number.getLocalBounds();
	number.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
	number.setPosition({ center.x, center.y + 12.0f * scale });
	target.draw(number);
}

// Small coloured label box (VISIT, FOUND, SKIP, ...) whose top edge is centred on a point
void SandboxTreeView::drawTag(RenderTarget& target, const Font& font, const string& text,
	Vector2f topCenter, Color fill, Color textColor)
{
	Text label(font, text, 14);
	label.setStyle(Text::Bold);
	FloatRect bounds = label.getLocalBounds();

	RectangleShape box({ bounds.size.x + 10.0f, 19.0f });
	box.setOrigin({ box.getSize().x / 2.0f, 0.0f });
	box.setPosition(topCenter);
	box.setFillColor(fill);
	box.setOutlineThickness(1.0f);
	box.setOutlineColor(Color(255, 217, 135));
	target.draw(box);

	label.setFillColor(textColor);
	label.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
	label.setPosition({ topCenter.x, topCenter.y + 9.5f });
	target.draw(label);
}

// Centred text with a dark outline so it reads on the dungeon background
void SandboxTreeView::drawOutlinedText(RenderTarget& target, const Font& font, const string& text,
	unsigned int size, Vector2f center, Color color)
{
	Text label(font, text, size);
	label.setFillColor(color);
	label.setOutlineColor(Color(20, 10, 25));
	label.setOutlineThickness(2.0f);

	FloatRect bounds = label.getLocalBounds();
	label.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
	label.setPosition(center);
	target.draw(label);
}

// Campaign feedback-box style tooltip next to the mouse, kept on screen
void SandboxTreeView::drawTooltipBox(RenderTarget& target, const Font& font, const string lines[],
	int lineCount, Vector2f mouse)
{
	float width = 205.0f;
	float height = 14.0f + lineCount * 24.0f;
	float x = mouse.x + 18.0f;
	float y = mouse.y + 18.0f;

	if (x + width > 1590.0f)
	{
		x = mouse.x - width - 12.0f;
	}
	if (y + height > 890.0f)
	{
		y = mouse.y - height - 12.0f;
	}

	RectangleShape shadow({ width, height });
	shadow.setPosition({ x + 4.0f, y + 6.0f });
	shadow.setFillColor(Color(7, 5, 18, 170));
	target.draw(shadow);

	RectangleShape box({ width, height });
	box.setPosition({ x, y });
	box.setFillColor(Color(33, 23, 52, 245));
	box.setOutlineThickness(3.0f);
	box.setOutlineColor(Color(241, 187, 87));
	target.draw(box);

	for (int i = 0; i < lineCount; i++)
	{
		Text text(font, lines[i], 17);
		text.setFillColor(Color(255, 235, 196));
		text.setPosition({ x + 10.0f, y + 7.0f + i * 24.0f });
		target.draw(text);
	}
}

// Tag colour for each state (the same colours appear in the Sandbox legend)
Color SandboxTreeView::tagFill(int state)
{
	if (state == STATE_VISITING)
	{
		return Color(50, 110, 220);
	}
	if (state == STATE_RESULT)
	{
		return Color(235, 180, 60);
	}
	if (state == STATE_SKIPPED)
	{
		return Color(95, 95, 105);
	}
	if (state == STATE_DONE)
	{
		return Color(120, 85, 160);
	}
	return Color(33, 23, 52);
}

// ---------------- Tree view ----------------

// Loads the campaign chest textures and chest font; starts with an empty tree
SandboxTreeView::SandboxTreeView()
{
	bool closedLoaded = closedTexture.loadFromFile("assets/images/chests/chest_closed.png");
	bool openLoaded = openTexture.loadFromFile("assets/images/chests/chest_open.png");
	bool glowingLoaded = glowingTexture.loadFromFile("assets/images/chests/chest_glowing.png");

	bool fontLoaded = chestFont.openFromFile("assets/fonts/georgiab.ttf");
	if (!fontLoaded)
	{
		fontLoaded = chestFont.openFromFile("assets/fonts/corbel.ttf");
	}

	// drawChest() falls back to a plain box for any texture that did not load
	if (!closedLoaded || !openLoaded || !glowingLoaded || !fontLoaded)
	{
		cout << "Sandbox: could not load chest images or font" << endl;
	}

	area = FloatRect({ 0.0f, 0.0f }, { 100.0f, 100.0f });
	root = NULL;
	showAvlInfo = false;
	nodeCount = 0;
	scale = 1.0f;
	markCount = 0;
	mouse = { -1000.0f, -1000.0f };
}

void SandboxTreeView::setArea(FloatRect newArea)
{
	area = newArea;
	buildLayout();
}

// Must be called after every change to the tree, because nodes may be deleted or rotated
void SandboxTreeView::setTree(TreeNode* newRoot)
{
	root = newRoot;
	buildLayout();
}

void SandboxTreeView::setShowAvlInfo(bool on)
{
	showAvlInfo = on;
}

void SandboxTreeView::clearMarks()
{
	markCount = 0;
}

// Gives a node a state and a text label (replaces an older mark on the same node)
void SandboxTreeView::markNode(int id, int state, const string& label)
{
	int index = findMark(id);

	if (index == -1)
	{
		if (markCount >= MAX_NODES)
		{
			return;
		}

		index = markCount;
		markIds[index] = id;
		markCount++;
	}

	markStates[index] = state;
	markLabels[index] = label;
}

// Position in the mark list of the node with this id, or -1
int SandboxTreeView::findMark(int id) const
{
	for (int i = 0; i < markCount; i++)
	{
		if (markIds[i] == id)
		{
			return i;
		}
	}
	return -1;
}

void SandboxTreeView::setMouse(Vector2f point)
{
	mouse = point;
}

// Inorder walk: the k-th node visited gets column k, and its depth gives the row
void SandboxTreeView::collectInorder(TreeNode* node, int depth, int& maxDepth)
{
	if (node == NULL || nodeCount >= MAX_NODES)
	{
		return;
	}

	collectInorder(node->left, depth + 1, maxDepth);

	if (nodeCount < MAX_NODES)
	{
		nodes[nodeCount] = node;
		nodeDepth[nodeCount] = depth;
		nodeCount++;
	}

	if (depth > maxDepth)
	{
		maxDepth = depth;
	}

	collectInorder(node->right, depth + 1, maxDepth);
}

// Picks the chest size and every chest position so the whole tree fits inside the area
void SandboxTreeView::buildLayout()
{
	nodeCount = 0;
	int maxDepth = 0;
	collectInorder(root, 0, maxDepth);

	if (nodeCount == 0)
	{
		return;
	}

	// First guess of the row height, using full-size margins
	float rowHeight = 0.0f;

	if (maxDepth > 0)
	{
		rowHeight = (area.size.y - CHEST_HEIGHT - 50.0f) / maxDepth;
	}

	// Chests shrink to fit the columns and rows (never below MIN_CHEST_WIDTH).
	// Two chests on the same row always have their common ancestor between them in
	// inorder, so they are at least 2 columns apart: a chest may be ~1.8 columns wide.
	// Columns are spaced so the outer chests touch the area edges:
	//   spacing = (areaWidth - chestWidth) / (n - 1)  and  chestWidth <= 1.8 * spacing
	//   =>  chestWidth <= 1.8 * areaWidth / (n + 0.8)
	scale = 1.0f;
	float widthLimit = 1.8f * area.size.x / (nodeCount + 0.8f);

	if (widthLimit < CHEST_WIDTH * scale)
	{
		scale = widthLimit / CHEST_WIDTH;
	}
	if (maxDepth > 0 && rowHeight * 0.72f < CHEST_HEIGHT * scale)
	{
		scale = rowHeight * 0.72f / CHEST_HEIGHT;
	}
	if (scale * CHEST_WIDTH < MIN_CHEST_WIDTH)
	{
		scale = (float)MIN_CHEST_WIDTH / CHEST_WIDTH;
	}

	// Room above the top chest (AVL badge) and below the bottom chest (state label)
	float halfHeight = CHEST_HEIGHT * scale / 2.0f;
	float topMargin = halfHeight + 24.0f;
	float bottomMargin = halfHeight + 26.0f;

	if (maxDepth > 0)
	{
		rowHeight = (area.size.y - topMargin - bottomMargin) / maxDepth;

		if (rowHeight > 160.0f)
		{
			rowHeight = 160.0f;
		}
	}

	float halfWidth = CHEST_WIDTH * scale / 2.0f;
	float spacing = 0.0f;

	if (nodeCount > 1)
	{
		spacing = (area.size.x - 2.0f * halfWidth) / (nodeCount - 1);
	}

	for (int i = 0; i < nodeCount; i++)
	{
		if (nodeCount == 1)
		{
			nodeX[i] = area.position.x + area.size.x / 2.0f;
		}
		else
		{
			nodeX[i] = area.position.x + halfWidth + i * spacing;
		}

		nodeY[i] = area.position.y + topMargin + nodeDepth[i] * rowHeight;
	}
}

// Layout index of a node, or -1 if it is not in the current layout
int SandboxTreeView::findIndexOf(TreeNode* node) const
{
	for (int i = 0; i < nodeCount; i++)
	{
		if (nodes[i] == node)
		{
			return i;
		}
	}
	return -1;
}

// Stored height (leaf = 1, empty = 0)
int SandboxTreeView::heightOf(TreeNode* node) const
{
	if (node == NULL)
	{
		return 0;
	}
	return node->getHeight();
}

// Node whose chest rectangle contains the point, or NULL
TreeNode* SandboxTreeView::getNodeAt(Vector2f point) const
{
	float halfWidth = CHEST_WIDTH * scale / 2.0f;
	float halfHeight = CHEST_HEIGHT * scale / 2.0f;

	for (int i = 0; i < nodeCount; i++)
	{
		if (point.x >= nodeX[i] - halfWidth && point.x <= nodeX[i] + halfWidth &&
			point.y >= nodeY[i] - halfHeight && point.y <= nodeY[i] + halfHeight)
		{
			return nodes[i];
		}
	}
	return NULL;
}

// Chest picture by state: closed / glowing / open / faded closed, value on top, label below
void SandboxTreeView::drawNode(RenderTarget& target, const Font& font, int index) const
{
	TreeNode* node = nodes[index];
	int mark = findMark(node->id);
	int state = STATE_NORMAL;

	if (mark != -1)
	{
		state = markStates[mark];
	}

	const Texture* texture = &closedTexture;
	Color tint = Color::White;

	if (state == STATE_VISITING)
	{
		texture = &glowingTexture;
		tint = Color(170, 205, 255);  // blue tint = currently visiting
	}
	else if (state == STATE_RESULT)
	{
		texture = &glowingTexture;
	}
	else if (state == STATE_DONE)
	{
		texture = &openTexture;
	}
	else if (state == STATE_SKIPPED)
	{
		tint = Color(255, 255, 255, 90);
	}

	// Hovered chests grow a little, like in the campaign
	float grow = 1.0f;

	if (getNodeAt(mouse) == node)
	{
		grow = 1.08f;
	}

	Vector2f center = { nodeX[index], nodeY[index] };
	float width = CHEST_WIDTH * scale * grow;
	float height = CHEST_HEIGHT * scale * grow;

	drawChest(target, *texture, center, width, height, tint);
	drawChestValue(target, chestFont, node->getKey(), center, scale * grow);

	if (mark != -1 && !markLabels[mark].empty())
	{
		Color textColor = Color::White;

		if (state == STATE_RESULT)
		{
			textColor = Color(40, 22, 50);
		}

		drawTag(target, font, markLabels[mark], { center.x, center.y + height / 2.0f + 3.0f },
			tagFill(state), textColor);
	}

	// Badges only when chests are big enough to read them (the tooltip always has the numbers)
	if (showAvlInfo && CHEST_WIDTH * scale >= 48.0f)
	{
		drawAvlBadges(target, font, index);
	}
}

// Height above-left, balance factor badge above-right (green 0, yellow +-1, red otherwise)
void SandboxTreeView::drawAvlBadges(RenderTarget& target, const Font& font, int index) const
{
	TreeNode* node = nodes[index];
	Vector2f center = { nodeX[index], nodeY[index] };
	float halfWidth = CHEST_WIDTH * scale / 2.0f;

	// The chest picture has empty space above the lid, so the badges sit a bit lower
	float top = center.y - CHEST_HEIGHT * scale * 0.36f;

	int balance = heightOf(node->left) - heightOf(node->right);
	Color badgeColor(60, 170, 90);

	if (balance == 1 || balance == -1)
	{
		badgeColor = Color(220, 190, 50);
	}
	else if (balance != 0)
	{
		badgeColor = Color(210, 60, 60);
	}

	string balanceText = intToString(balance);

	if (balance > 0)
	{
		balanceText = "+" + balanceText;
	}

	RectangleShape badge({ 30.0f, 18.0f });
	badge.setPosition({ center.x + halfWidth * 0.15f, top - 20.0f });
	badge.setFillColor(badgeColor);
	badge.setOutlineThickness(1.0f);
	badge.setOutlineColor(Color(48, 23, 12));
	target.draw(badge);

	Text text(font, balanceText, 13);
	text.setStyle(Text::Bold);
	text.setFillColor(Color(20, 12, 34));
	FloatRect bounds = text.getLocalBounds();
	text.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
	text.setPosition({ center.x + halfWidth * 0.15f + 15.0f, top - 11.0f });
	target.draw(text);

	drawOutlinedText(target, font, "h" + intToString(heightOf(node)), 15,
		{ center.x - halfWidth * 0.15f - 12.0f, top - 11.0f }, Color(255, 226, 165));
}

// Facts about the hovered chest
void SandboxTreeView::drawTooltip(RenderTarget& target, const Font& font) const
{
	TreeNode* hovered = getNodeAt(mouse);

	if (hovered == NULL)
	{
		return;
	}

	int index = findIndexOf(hovered);
	string lines[5];
	int lineCount = 0;

	lines[lineCount++] = "Value: " + intToString(hovered->getKey());
	lines[lineCount++] = "Depth: " + intToString(nodeDepth[index]) + (nodeDepth[index] == 0 ? " (root)" : "");

	if (showAvlInfo)
	{
		int balance = heightOf(hovered->left) - heightOf(hovered->right);
		lines[lineCount++] = "Height: " + intToString(hovered->getHeight());
		lines[lineCount++] = "Balance factor: " + intToString(balance);
		lines[lineCount++] = "Subtree size: " + intToString(hovered->getSize());
	}

	drawTooltipBox(target, font, lines, lineCount, mouse);
}

// Gold connections first (so chests cover the line ends), then chests, then the tooltip
void SandboxTreeView::draw(RenderTarget& target, const Font& font) const
{
	if (nodeCount == 0)
	{
		drawOutlinedText(target, font, "Empty vault - type a value or press Random", 24,
			{ area.position.x + area.size.x / 2.0f, area.position.y + area.size.y / 2.0f },
			Color(255, 226, 165));
		return;
	}

	for (int i = 0; i < nodeCount; i++)
	{
		Vector2f from = { nodeX[i], nodeY[i] };

		int left = findIndexOf(nodes[i]->left);
		int right = findIndexOf(nodes[i]->right);

		if (left != -1)
		{
			drawGoldLine(target, from, { nodeX[left], nodeY[left] }, scale);
		}
		if (right != -1)
		{
			drawGoldLine(target, from, { nodeX[right], nodeY[right] }, scale);
		}
	}

	for (int i = 0; i < nodeCount; i++)
	{
		drawNode(target, font, i);
	}

	drawTooltip(target, font);
}
