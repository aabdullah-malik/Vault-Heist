#include "SandboxScreen.h"
#include "NumberToString.h"
#include <cstdlib>

using namespace sf;
using namespace std;

// ---------------- Setup ----------------

// Loads the campaign font and panel images, places the controls and opens the Binary Tree tab
SandboxScreen::SandboxScreen()
{
	bool fontLoaded = font.openFromFile("assets/fonts/corbel.ttf");
	if (!fontLoaded)
	{
		fontLoaded = font.openFromFile("assets/fonts/georgiab.ttf");
	}

	backgroundLoaded = backgroundTexture.loadFromFile("assets/images/backgrounds/sandbox.png");
	missionLoaded = missionTexture.loadFromFile("assets/images/ui/mission_panel.png");
	logLoaded = logTexture.loadFromFile("assets/images/ui/action_log_panel.png");
	alarmLoaded = alarmTexture.loadFromFile("assets/images/ui/alarm_panel.png");

	mode = MODE_BINARY_TREE;
	opCount = 0;
	logCount = 0;
	lastCounter = "";

	animCount = 0;
	animIndex = 0;
	animKind = ANIM_NONE;
	animTarget = 0;
	animName = "";

	pickingLca = false;
	lcaFirstId = -1;
	pendingRangeOperation = "";
	pendingFirstValue = 0;

	viewSize = 0;
	viewHeapSize = 0;
	eventCount = 0;
	eventIndex = 0;
	autoPlay = false;
	randomSeeded = false;

	heap.setRecording(true);

	// Centre area: between the mission and log panels, below the alarm, above the buttons
	FloatRect centre({ 425.0f, 210.0f }, { 750.0f, 580.0f });
	treeView.setArea(centre);
	heapView.setArea(centre);

	setupControls();
	addLog("Welcome to the Sandbox!");
	switchMode(MODE_BINARY_TREE);
}

// Mode tabs top-right; the Value box and Random button sit inside the mission panel
void SandboxScreen::setupControls()
{
	string names[MODE_COUNT] = { "Binary Tree", "BST", "AVL", "Max Heap" };

	for (int i = 0; i < MODE_COUNT; i++)
	{
		tabs[i].setup(names[i], 1033.0f + i * 140.0f, 20.0f, 132.0f, 58.0f);
	}

	input.setArea(130.0f, 398.0f, 100.0f, 42.0f);
	randomButton.setup("Random", 242.0f, 398.0f, 132.0f, 42.0f);
}

// Changes the selected structure; any running animation or playback is stopped first
void SandboxScreen::switchMode(int newMode)
{
	if (mode == MODE_HEAP)
	{
		finishHeapPlayback();
	}

	stopTreeAnimation();
	pickingLca = false;
	pendingRangeOperation = "";
	treeView.clearMarks();
	lastCounter = "";

	mode = newMode;

	for (int i = 0; i < MODE_COUNT; i++)
	{
		tabs[i].setSelected(i == mode);
	}

	setOperationLabels();
	treeView.setShowAvlInfo(mode == MODE_AVL);
	refreshTreeView();

	if (mode == MODE_HEAP)
	{
		syncHeapView();
	}

	addLog("Mode: " + modeName());
}

// Fills the left panel with the buttons of the current mode and hides the rest
void SandboxScreen::setOperationLabels()
{
	string labels[MAX_BUTTONS];
	int count = 0;

	if (mode == MODE_BINARY_TREE)
	{
		labels[count++] = "Insert";
		labels[count++] = "Delete";
		labels[count++] = "Search";
		labels[count++] = "Random Tree";
		labels[count++] = "Preorder";
		labels[count++] = "Inorder";
		labels[count++] = "Postorder";
		labels[count++] = "Level Order";
		labels[count++] = "Mirror";
		labels[count++] = "Height";
		labels[count++] = "Diameter";
		labels[count++] = "LCA (click 2)";
		labels[count++] = "Clear";
	}
	else if (mode == MODE_BST)
	{
		labels[count++] = "Insert";
		labels[count++] = "Delete";
		labels[count++] = "Search";
		labels[count++] = "Min";
		labels[count++] = "Max";
		labels[count++] = "Successor";
		labels[count++] = "Predecessor";
		labels[count++] = "Range Query";
		labels[count++] = "K-th Smallest";
		labels[count++] = "LCA (BST)";
		labels[count++] = "Random";
		labels[count++] = "Clear";
	}
	else if (mode == MODE_AVL)
	{
		labels[count++] = "Insert";
		labels[count++] = "Delete";
		labels[count++] = "Search";
		labels[count++] = "Min";
		labels[count++] = "Max";
		labels[count++] = "K-th Largest";
		labels[count++] = "K-th Smallest";
		labels[count++] = "Rank";
		labels[count++] = "Count Range";
		labels[count++] = "Height";
		labels[count++] = "Valid AVL?";
		labels[count++] = "Random";
		labels[count++] = "Clear";
	}
	else
	{
		labels[count++] = "Insert";
		labels[count++] = "Extract Max";
		labels[count++] = "Build Random";
		labels[count++] = "Heap Sort";
		labels[count++] = "Clear";
		labels[count++] = "Next Step";
		labels[count++] = "Auto Play";
	}

	opCount = count;

	// One row along the bottom, like the campaign's Hint / Reset bar (y 805, height 70).
	// Too many buttons for one row: two shorter rows (y 798 and 850, height 44).
	float gap = 10.0f;
	int perRow = count;
	float top = 805.0f;
	float height = 70.0f;

	if (count > BUTTONS_PER_ROW)
	{
		perRow = (count + 1) / 2;
		top = 798.0f;
		height = 44.0f;
	}

	float width = (1564.0f - (perRow - 1) * gap) / perRow;

	for (int i = 0; i < MAX_BUTTONS; i++)
	{
		if (i < count)
		{
			int row = i / perRow;
			int column = i % perRow;
			opButtons[i].setup(labels[i], 18.0f + column * (width + gap), top + row * (height + 8.0f), width, height);
		}
		else
		{
			opButtons[i].setVisible(false);
		}
	}
}

// ---------------- Input and update ----------------

// Mouse hover/clicks, typed digits for the value box, and Space for heap steps
void SandboxScreen::handleEvent(const Event& event, RenderTarget& target)
{
	View gameView(FloatRect({ 0.0f, 0.0f }, { 1600.0f, 900.0f }));

	if (const Event::MouseMoved* moved = event.getIf<Event::MouseMoved>())
	{
		Vector2f point = target.mapPixelToCoords(moved->position, gameView);

		for (int i = 0; i < MODE_COUNT; i++)
		{
			tabs[i].updateHover(point);
		}
		for (int i = 0; i < MAX_BUTTONS; i++)
		{
			opButtons[i].updateHover(point);
		}

		randomButton.updateHover(point);
		treeView.setMouse(point);
		heapView.setMouse(point);
	}

	if (const Event::MouseButtonPressed* pressed = event.getIf<Event::MouseButtonPressed>())
	{
		if (pressed->button != Mouse::Button::Left)
		{
			return;
		}

		Vector2f point = target.mapPixelToCoords(pressed->position, gameView);

		// Clicking the Value box focuses it, clicking anywhere else unfocuses it
		input.handleClick(point);
		pressButtons(point);

		if (mode == MODE_BINARY_TREE && pickingLca)
		{
			TreeNode* clicked = treeView.getNodeAt(point);

			if (clicked != NULL)
			{
				pickLcaNode(clicked);
			}
		}
	}

	if (const Event::MouseButtonReleased* released = event.getIf<Event::MouseButtonReleased>())
	{
		if (released->button == Mouse::Button::Left)
		{
			releaseButtons(target.mapPixelToCoords(released->position, gameView));
		}
	}

	// The Value box ignores typing unless it is focused
	if (const Event::TextEntered* typed = event.getIf<Event::TextEntered>())
	{
		input.handleTextEntered(typed->unicode);
	}

	if (const Event::KeyPressed* key = event.getIf<Event::KeyPressed>())
	{
		if (key->code == Keyboard::Key::Space && mode == MODE_HEAP)
		{
			runHeapOperation("Next Step");
		}

		// Enter in the focused Value box = Insert; otherwise Enter explains how to use it
		if (key->code == Keyboard::Key::Enter)
		{
			if (input.isFocused())
			{
				runOperation("Insert");
			}
			else
			{
				addLog("Click the Value box, then press Enter");
			}
		}
	}
}

// Mouse went down: the button under it is drawn pressed (3 px lower) until release
void SandboxScreen::pressButtons(Vector2f point)
{
	for (int i = 0; i < MODE_COUNT; i++)
	{
		tabs[i].setPressed(tabs[i].contains(point));
	}
	for (int i = 0; i < MAX_BUTTONS; i++)
	{
		opButtons[i].setPressed(opButtons[i].contains(point));
	}

	randomButton.setPressed(randomButton.contains(point));
}

// Mouse released: run the button only if it was pressed and the mouse is still on it
void SandboxScreen::releaseButtons(Vector2f point)
{
	int tabClicked = -1;
	int opClicked = -1;
	bool randomClicked = randomButton.isPressed() && randomButton.contains(point);

	for (int i = 0; i < MODE_COUNT; i++)
	{
		if (tabs[i].isPressed() && tabs[i].contains(point))
		{
			tabClicked = i;
		}
		tabs[i].setPressed(false);
	}

	for (int i = 0; i < MAX_BUTTONS; i++)
	{
		if (i < opCount && opButtons[i].isPressed() && opButtons[i].contains(point))
		{
			opClicked = i;
		}
		opButtons[i].setPressed(false);
	}

	randomButton.setPressed(false);

	if (tabClicked != -1 && tabClicked != mode)
	{
		switchMode(tabClicked);
	}
	else if (randomClicked)
	{
		runRandom();
	}
	else if (opClicked != -1)
	{
		runOperation(opButtons[opClicked].getLabel());
	}
}

// Advances the tree animation every 0.5 s and heap auto-play every 0.4 s
void SandboxScreen::update()
{
	if (animKind != ANIM_NONE && animClock.getElapsedTime().asSeconds() >= 0.5f)
	{
		animClock.restart();
		stepTreeAnimation();
	}

	if (mode == MODE_HEAP && autoPlay && heapClock.getElapsedTime().asSeconds() >= 0.4f)
	{
		heapClock.restart();
		stepHeapPlayback();
	}
}

// ---------------- Operations ----------------

// Runs the button with this label for the current mode
void SandboxScreen::runOperation(const string& name)
{
	if (mode == MODE_HEAP)
	{
		runHeapOperation(name);
		return;
	}

	stopTreeAnimation();
	pickingLca = false;
	if (pendingRangeOperation != name)
	{
		pendingRangeOperation = "";
	}
	treeView.clearMarks();
	lastCounter = "";

	if (mode == MODE_BINARY_TREE)
	{
		runBinaryTreeOperation(name);
	}
	else
	{
		runSearchTreeOperation(name);
	}

	refreshTreeView();
}

// The top-bar Random button does the "random" operation of the current mode
void SandboxScreen::runRandom()
{
	if (mode == MODE_BINARY_TREE)
	{
		runOperation("Random Tree");
	}
	else if (mode == MODE_HEAP)
	{
		runOperation("Build Random");
	}
	else
	{
		runOperation("Random");
	}
}

// Binary Tree buttons
void SandboxScreen::runBinaryTreeOperation(const string& name)
{
	if (name == "Random Tree")
	{
		randomBinaryTree();
		return;
	}

	if (name == "Clear")
	{
		clearBinaryTree();
		return;
	}

	if (name == "Insert")
	{
		insertBinaryTree();
		return;
	}

	if (binaryTree.getRoot() == NULL)
	{
		addLog("Tree is empty - insert a value or press Random Tree");
		return;
	}

	int value = 0;

	if (name == "Delete")
	{
		deleteBinaryTree();
	}
	else if (name == "Search")
	{
		if (readInput(value))
		{
			startLevelSearch(value);
		}
	}

	else if (name == "Preorder" || name == "Inorder" || name == "Postorder" || name == "Level Order")
	{
		startTraversal(name);
	}
	else if (name == "Mirror")
	{
		binaryTree.mirror();
		addLog("Mirror: every left and right child swapped");
	}
	else if (name == "Height")
	{
		addLog("Height = " + intToString(binaryTree.height()) + " (leaf height = 1)");
	}
	else if (name == "Diameter")
	{
		addLog("Diameter = " + intToString(binaryTree.diameter()) + " edges (longest path)");
	}
	else if (name == "LCA (click 2)")
	{
		pickingLca = true;
		lcaFirstId = -1;
		addLog("LCA: click the first node");
	}
}

// Builds a random tree of 6-15 distinct values through buildFromLevelOrder
void SandboxScreen::randomBinaryTree()
{
	seedRandom();

	int count = 6 + rand() % 10;
	int chosen[15];
	fillDistinct(chosen, count);

	int levelValues[MAX_TREE_NODES + 1];
	bool isNull[MAX_TREE_NODES + 1];
	int length = 0;
	int placed = 0;
	int openSlots = 1;  // child slots still waiting to be filled in level order
	string description = "Level order:";

	while (placed < count && length < MAX_TREE_NODES)
	{
		// A gap is only allowed while another free slot remains, so every value still gets placed
		if (length > 0 && openSlots > 1 && rand() % 4 == 0)
		{
			levelValues[length] = 0;
			isNull[length] = true;
			openSlots--;
			description += " null";
		}
		else
		{
			levelValues[length] = chosen[placed];
			isNull[length] = false;
			placed++;
			openSlots++;  // uses one slot, opens two child slots
			description += " " + intToString(levelValues[length]);
		}

		length++;
	}

	binaryTree.buildFromLevelOrder(levelValues, isNull, length);

	addLog("Random tree with " + intToString(count) + " distinct values");
	addLog(description);
}

// buildFromLevelOrder with no values deletes the whole tree
void SandboxScreen::clearBinaryTree()
{
	int noValues[1] = { 0 };
	bool noNulls[1] = { true };

	binaryTree.buildFromLevelOrder(noValues, noNulls, 0);
	addLog("Binary Tree cleared");
}

// Insert puts the value in the first empty slot in level order; duplicates are refused
void SandboxScreen::insertBinaryTree()
{
	int value = 0;

	if (!readInput(value))
	{
		return;
	}

	if (binaryTree.countNodes() >= MAX_TREE_NODES)
	{
		addLog("Tree is full (99 nodes) - " + intToString(value) + " not inserted");
		return;
	}

	if (!binaryTree.insertLevelOrder(value))
	{
		addLog("Duplicate rejected: " + intToString(value) + " is already in the tree");
		treeView.markNode(binaryTree.findValue(value)->id, SandboxTreeView::STATE_SKIPPED, "DUPLICATE");
		return;
	}

	refreshTreeView();
	treeView.markNode(binaryTree.findValue(value)->id, SandboxTreeView::STATE_RESULT, "NEW");
	addLog("Inserted " + intToString(value) + " (first free slot)");
}

// Delete copies the deepest rightmost value into the deleted node, then removes the deepest node
void SandboxScreen::deleteBinaryTree()
{
	int value = 0;

	if (!readInput(value))
	{
		return;
	}

	TreeNode* target = binaryTree.findValue(value);

	if (target == NULL)
	{
		addLog(intToString(value) + " not found - nothing deleted");
		return;
	}

	// The deepest rightmost node is the last one in level order
	int ids[MAX_TREE_NODES + 1];
	int count = 0;
	binaryTree.levelOrder(ids, count);
	TreeNode* deepest = findById(binaryTree.getRoot(), ids[count - 1]);
	int movedValue = deepest->value;

	binaryTree.removeValue(value);
	refreshTreeView();

	if (count == 1)
	{
		addLog("Deleted " + intToString(value) + " - it was the only chest");
		return;
	}

	if (deepest == target)
	{
		addLog("Deleted " + intToString(value) + " (the deepest node)");
		return;
	}

	treeView.markNode(target->id, SandboxTreeView::STATE_RESULT, "MOVED");
	addLog("Deleted " + intToString(value) + ": deepest value " + intToString(movedValue) + " moved into its place");
}

// Search checks chests in level order, one every 0.5 s, until it finds the value
void SandboxScreen::startLevelSearch(int value)
{
	int ids[MAX_TREE_NODES + 1];
	int count = 0;
	binaryTree.levelOrder(ids, count);

	animCount = 0;

	for (int i = 0; i < count && animCount <= MAX_TREE_NODES; i++)
	{
		TreeNode* node = findById(binaryTree.getRoot(), ids[i]);

		if (node != NULL)
		{
			animNodes[animCount] = node;
			animCount++;

			if (node->value == value)
			{
				break;
			}
		}
	}

	animKind = ANIM_LEVEL_SEARCH;
	animTarget = value;
	animName = "Search";
	animIndex = 0;

	addLog("Search " + intToString(value) + " in level order");
	stepTreeAnimation();
	animClock.restart();
}

// Gets the traversal order (node ids) and animates it one node at a time
void SandboxScreen::startTraversal(const string& name)
{
	int ids[MAX_TREE_NODES + 1];
	int count = 0;

	if (name == "Preorder")
	{
		binaryTree.preorder(ids, count);
	}
	else if (name == "Inorder")
	{
		binaryTree.inorder(ids, count);
	}
	else if (name == "Postorder")
	{
		binaryTree.postorder(ids, count);
	}
	else
	{
		binaryTree.levelOrder(ids, count);
	}

	animCount = 0;

	for (int i = 0; i < count && animCount <= MAX_TREE_NODES; i++)
	{
		TreeNode* node = findById(binaryTree.getRoot(), ids[i]);

		if (node != NULL)
		{
			animNodes[animCount] = node;
			animCount++;
		}
	}

	animKind = ANIM_TRAVERSAL;
	animName = name;
	animIndex = 0;

	addLog(name + " traversal started");
	stepTreeAnimation();
	animClock.restart();
}

// First click picks node 1, second click picks node 2 and shows their LCA and path length
void SandboxScreen::pickLcaNode(TreeNode* node)
{
	if (lcaFirstId == -1)
	{
		lcaFirstId = node->id;
		treeView.markNode(node->id, SandboxTreeView::STATE_VISITING, "PICK 1");
		addLog("LCA: first node " + intToString(node->getKey()) + ", now click the second");
		return;
	}

	int firstId = lcaFirstId;
	int secondId = node->id;

	pickingLca = false;
	lcaFirstId = -1;

	if (secondId == firstId)
	{
		treeView.markNode(secondId, SandboxTreeView::STATE_VISITING, "PICK 1+2");
	}
	else
	{
		treeView.markNode(secondId, SandboxTreeView::STATE_VISITING, "PICK 2");
	}

	TreeNode* first = findById(binaryTree.getRoot(), firstId);
	TreeNode* lca = binaryTree.lca(firstId, secondId);
	int length = binaryTree.pathLength(firstId, secondId);

	if (lca == NULL || first == NULL)
	{
		addLog("LCA not found");
		return;
	}

	treeView.markNode(lca->id, SandboxTreeView::STATE_RESULT, "LCA");

	addLog("LCA of " + intToString(first->getKey()) + " and " + intToString(node->getKey()) +
		" = " + intToString(lca->getKey()));
	addLog("Path length = " + intToString(length) + " edges");
}

// BST and AVL buttons (Successor/Predecessor are BST only, K-th/Height/Valid are AVL only)
void SandboxScreen::runSearchTreeOperation(const string& name)
{
	int value = 0;

	if (name == "Random")
	{
		randomSearchTree();
		return;
	}

	if (name == "Clear")
	{
		searchTreeClear();
		addLog(modeName() + " cleared");
		return;
	}

	if (name == "Range Query" || name == "LCA (BST)" || name == "Count Range")
	{
		int first = 0;
		int second = 0;
		if (!readPairInput(name, first, second))
		{
			return;
		}

		if (name == "Range Query")
		{
			int matches[MAX_TREE_NODES + 1];
			int matchCount = 0;
			bst.rangeQuery(first, second, matches, matchCount);
			markRangePruning(bst.getRoot(), first, second);
			for (int i = 0; i < matchCount; i++)
			{
				TreeNode* node = bst.search(matches[i]);
				if (node != NULL)
				{
					treeView.markNode(node->id, SandboxTreeView::STATE_RESULT, "IN RANGE");
				}
				addLog("Range match: " + intToString(matches[i]));
			}
			addLog("Range [" + intToString(first) + ", " + intToString(second) + "]: " + intToString(matchCount) + " keys");
		}
		else if (name == "LCA (BST)")
		{
			TreeNode* found = bst.lcaBST(first, second);
			if (found == NULL)
			{
				addLog("Both keys must exist in BST for LCA");
			}
			else
			{
				treeView.markNode(found->id, SandboxTreeView::STATE_RESULT, "LCA");
				addLog("LCA(" + intToString(first) + ", " + intToString(second) + ") = " + intToString(found->getKey()));
			}
		}
		else
		{
			int count = avl.countInRange(first, second);
			addLog("AVL count in [" + intToString(first) + ", " + intToString(second) + "] = " + intToString(count));
			int sorted[MAX_TREE_NODES + 1];
			int sortedCount = 0;
			avl.inorder(sorted, sortedCount);
			for (int i = 0; i < sortedCount; i++)
			{
				if (sorted[i] >= first && sorted[i] <= second)
				{
					TreeNode* node = avl.search(sorted[i]);
					if (node != NULL)
					{
						treeView.markNode(node->id, SandboxTreeView::STATE_RESULT, "IN RANGE");
					}
				}
			}
		}
		return;
	}

	if (name == "K-th Smallest")
	{
		if (!readInput(value))
		{
			return;
		}
		TreeNode* found = mode == MODE_BST ? bst.kthSmallest(value) : avl.kth(value);
		if (found == NULL)
		{
			addLog("k = " + intToString(value) + " is out of range (1 to " + intToString(searchTreeCount()) + ")");
			return;
		}
		treeView.markNode(found->id, SandboxTreeView::STATE_RESULT, "K=" + intToString(value));
		addLog(intToString(value) + "-th smallest = " + intToString(found->getKey()));
		return;
	}

	if (name == "Rank")
	{
		if (!readInput(value))
		{
			return;
		}
		int result = avl.rank(value);
		TreeNode* found = avl.search(value);
		if (found != NULL)
		{
			treeView.markNode(found->id, SandboxTreeView::STATE_RESULT, "RANK");
		}
		addLog("Rank <= " + intToString(value) + " = " + intToString(result));
		return;
	}

	if (name == "Insert")
	{
		if (!readInput(value))
		{
			return;
		}

		if (searchTreeCount() >= MAX_TREE_NODES)
		{
			addLog("Tree is full (99 nodes) - " + intToString(value) + " not inserted");
			return;
		}

		if (searchTreeContains(value))
		{
			addLog("Duplicate rejected: " + intToString(value) + " is already in the tree");
			treeView.markNode(searchTreeFind(value)->id, SandboxTreeView::STATE_SKIPPED, "DUPLICATE");
			return;
		}

		searchTreeInsert(value);
		refreshTreeView();
		treeView.markNode(searchTreeFind(value)->id, SandboxTreeView::STATE_RESULT, "NEW");

		if (mode == MODE_AVL)
		{
			addLog("Inserted " + intToString(value) + ", AVL height now " + intToString(avl.height()));
			reportAvlRotations();
		}
		else
		{
			addLog("Inserted " + intToString(value));
		}
		return;
	}

	if (searchTreeRoot() == NULL)
	{
		addLog("Tree is empty - insert values or press Random");
		return;
	}

	if (name == "Delete")
	{
		if (!readInput(value))
		{
			return;
		}

		if (!searchTreeContains(value))
		{
			addLog(intToString(value) + " not found - nothing deleted");
			return;
		}

		searchTreeRemove(value);
		addLog("Deleted " + intToString(value));

		if (mode == MODE_AVL)
		{
			refreshTreeView();
			reportAvlRotations();
		}
	}
	else if (name == "Search")
	{
		if (readInput(value))
		{
			startSearch(value);
		}
	}
	else if (name == "Min" || name == "Max")
	{
		TreeNode* found = NULL;

		if (mode == MODE_BST && name == "Min")
		{
			found = bst.findMin();
		}
		else if (mode == MODE_BST)
		{
			found = bst.findMax();
		}
		else if (name == "Min")
		{
			found = avl.findMin();
		}
		else
		{
			found = avl.findMax();
		}

		if (name == "Min")
		{
			treeView.markNode(found->id, SandboxTreeView::STATE_RESULT, "MIN");
			addLog("Minimum = " + intToString(found->getKey()) + " (leftmost node)");
		}
		else
		{
			treeView.markNode(found->id, SandboxTreeView::STATE_RESULT, "MAX");
			addLog("Maximum = " + intToString(found->getKey()) + " (rightmost node)");
		}
	}
	else if (name == "Successor" || name == "Predecessor")
	{
		if (!readInput(value))
		{
			return;
		}

		if (!bst.contains(value))
		{
			addLog(intToString(value) + " is not in the tree");
			return;
		}

		treeView.markNode(bst.search(value)->id, SandboxTreeView::STATE_VISITING, "FROM");

		if (name == "Successor")
		{
			TreeNode* next = bst.successor(value);

			if (next == NULL)
			{
				addLog(intToString(value) + " has no successor (it is the max)");
			}
			else
			{
				treeView.markNode(next->id, SandboxTreeView::STATE_RESULT, "SUCC");
				addLog("Successor of " + intToString(value) + " = " + intToString(next->getKey()));
			}
		}
		else
		{
			TreeNode* previous = bst.predecessor(value);

			if (previous == NULL)
			{
				addLog(intToString(value) + " has no predecessor (it is the min)");
			}
			else
			{
				treeView.markNode(previous->id, SandboxTreeView::STATE_RESULT, "PRED");
				addLog("Predecessor of " + intToString(value) + " = " + intToString(previous->getKey()));
			}
		}
	}
	else if (name == "K-th Largest")
	{
		if (!readInput(value))
		{
			return;
		}

		TreeNode* found = avl.kthLargest(value);

		if (found == NULL)
		{
			addLog("k = " + intToString(value) + " is out of range (1 to " + intToString(avl.countNodes()) + ")");
			return;
		}

		treeView.markNode(found->id, SandboxTreeView::STATE_RESULT, "K=" + intToString(value));
		addLog(intToString(value) + "-th largest = " + intToString(found->getKey()));
	}
	else if (name == "Height")
	{
		addLog("AVL height = " + intToString(avl.height()) + " (leaf height = 1)");
	}
	else if (name == "Valid AVL?")
	{
		if (avl.isValidAVL())
		{
			addLog("isValidAVL() = true: order, balance and heights are correct");
		}
		else
		{
			addLog("isValidAVL() = false: the tree breaks an AVL rule");
		}
	}
}

// Clears the BST/AVL and inserts 8-12 distinct random values
void SandboxScreen::randomSearchTree()
{
	seedRandom();
	searchTreeClear();

	int count = 8 + rand() % 5;
	int values[12];
	fillDistinct(values, count);

	string description = "Inserted:";

	for (int i = 0; i < count; i++)
	{
		searchTreeInsert(values[i]);
		description += " " + intToString(values[i]);
	}

	addLog("Random " + modeName() + " with " + intToString(count) + " values");
	addLog(description);
}

// Records the path a search walks from the root, then animates it
void SandboxScreen::startSearch(int value)
{
	animCount = 0;
	TreeNode* current = searchTreeRoot();

	while (current != NULL && animCount <= MAX_TREE_NODES)
	{
		animNodes[animCount] = current;
		animCount++;

		if (value == current->getKey())
		{
			break;
		}

		if (value < current->getKey())
		{
			current = current->left;
		}
		else
		{
			current = current->right;
		}
	}

	animKind = ANIM_SEARCH;
	animTarget = value;
	animName = "Search";
	animIndex = 0;

	addLog("Search " + intToString(value) + " starting at the root");
	stepTreeAnimation();
	animClock.restart();
}

// Marks every node of a subtree (used to grey out the half a search skips)
// Reads two values from the existing Value box, one click at a time
bool SandboxScreen::readPairInput(const string& name, int& first, int& second)
{
	int value = 0;
	if (!readInput(value))
	{
		return false;
	}
	if (pendingRangeOperation != name)
	{
		pendingRangeOperation = name;
		pendingFirstValue = value;
		input.clear();
		addLog("First value: " + intToString(value) + ". Enter second value and click " + name + " again");
		return false;
	}
	first = pendingFirstValue;
	second = value;
	pendingRangeOperation = "";
	return true;
}

// Marks the branches that a BST range query skips without changing the BST
void SandboxScreen::markRangePruning(TreeNode* node, int lo, int hi)
{
	if (node == NULL)
	{
		return;
	}
	if (node->getKey() > lo)
	{
		markRangePruning(node->left, lo, hi);
	}
	else
	{
		markSubtree(node->left, SandboxTreeView::STATE_SKIPPED, "SKIP");
	}
	if (node->getKey() < hi)
	{
		markRangePruning(node->right, lo, hi);
	}
	else
	{
		markSubtree(node->right, SandboxTreeView::STATE_SKIPPED, "SKIP");
	}
}

void SandboxScreen::markSubtree(TreeNode* node, int state, const string& label)
{
	if (node == NULL)
	{
		return;
	}

	treeView.markNode(node->id, state, label);
	markSubtree(node->left, state, label);
	markSubtree(node->right, state, label);
}

// ---------------- BST / AVL helpers ----------------

// Root of the BST or AVL, whichever tab is open
TreeNode* SandboxScreen::searchTreeRoot()
{
	if (mode == MODE_BST)
	{
		return bst.getRoot();
	}
	return avl.getRoot();
}

bool SandboxScreen::searchTreeContains(int value)
{
	if (mode == MODE_BST)
	{
		return bst.contains(value);
	}
	return avl.contains(value);
}

// AVL: the event log is cleared first, so afterwards it holds only this operation's rotations
void SandboxScreen::searchTreeInsert(int value)
{
	if (mode == MODE_BST)
	{
		bst.insert(value);
	}
	else
	{
		avl.clearLog();
		avl.insert(value);
	}
}

void SandboxScreen::searchTreeRemove(int value)
{
	if (mode == MODE_BST)
	{
		bst.remove(value);
	}
	else
	{
		avl.clearLog();
		avl.remove(value);
	}
}

// Writes the AVL's BALANCE_ALERT / ROTATE events into the log and tags each pivot chest with its case
void SandboxScreen::reportAvlRotations()
{
	string caseNames[5] = { "?", "LL", "RR", "LR", "RL" };
	const EventLog& events = avl.getLog();

	for (int i = 0; i < events.size(); i++)
	{
		const GameEvent& event = events.get(i);

		if (event.type != GameEvent::ROTATE && event.type != GameEvent::BALANCE_ALERT)
		{
			continue;
		}

		addLog(event.describe());

		if (event.type == GameEvent::ROTATE)
		{
			TreeNode* pivot = avl.search(event.b);

			if (pivot != NULL && event.a >= 1 && event.a <= 4)
			{
				treeView.markNode(pivot->id, SandboxTreeView::STATE_VISITING, caseNames[event.a]);
			}
		}
	}
}

TreeNode* SandboxScreen::searchTreeFind(int value)
{
	if (mode == MODE_BST)
	{
		return bst.search(value);
	}
	return avl.search(value);
}

int SandboxScreen::searchTreeCount()
{
	if (mode == MODE_BST)
	{
		return bst.countNodes();
	}
	return avl.countNodes();
}

void SandboxScreen::searchTreeClear()
{
	if (mode == MODE_BST)
	{
		bst.clear();
	}
	else
	{
		avl.clear();
	}
}

// ---------------- Tree animation ----------------

void SandboxScreen::stopTreeAnimation()
{
	animKind = ANIM_NONE;
	animCount = 0;
	animIndex = 0;
}

// Shows the next node of the running traversal or search (blue = visiting)
void SandboxScreen::stepTreeAnimation()
{
	// The node shown in the last step becomes "done"
	if (animIndex > 0)
	{
		TreeNode* previous = animNodes[animIndex - 1];

		if (animKind == ANIM_TRAVERSAL || animKind == ANIM_LEVEL_SEARCH)
		{
			treeView.markNode(previous->id, SandboxTreeView::STATE_DONE, "#" + intToString(animIndex));
		}
		else
		{
			treeView.markNode(previous->id, SandboxTreeView::STATE_DONE, "PATH");
		}
	}

	if (animIndex >= animCount)
	{
		finishTreeAnimation();
		return;
	}

	TreeNode* current = animNodes[animIndex];
	int key = current->getKey();

	treeView.markNode(current->id, SandboxTreeView::STATE_VISITING, "VISIT");

	if (animKind == ANIM_TRAVERSAL)
	{
		addLog(animName + ": visit " + intToString(key));
	}
	else if (animKind == ANIM_LEVEL_SEARCH)
	{
		if (animTarget == key)
		{
			addLog("Check " + intToString(key) + ": equal");
		}
		else
		{
			addLog("Check " + intToString(key) + ": not " + intToString(animTarget) + ", next in level order");
		}
	}
	else if (animTarget == key)
	{
		addLog("Compare with " + intToString(key) + ": equal");
	}
	else if (animTarget < key)
	{
		addLog("Compare with " + intToString(key) + ": smaller, go left");
		markSubtree(current->right, SandboxTreeView::STATE_SKIPPED, "SKIP");
	}
	else
	{
		addLog("Compare with " + intToString(key) + ": bigger, go right");
		markSubtree(current->left, SandboxTreeView::STATE_SKIPPED, "SKIP");
	}

	animIndex++;
}

// Writes the final result of the traversal or search into the log
void SandboxScreen::finishTreeAnimation()
{
	if (animKind == ANIM_TRAVERSAL)
	{
		string order = animName + ":";

		for (int i = 0; i < animCount; i++)
		{
			order += " " + intToString(animNodes[i]->getKey());
		}

		addLog(order);
		lastCounter = upperCase(animName) + ": " + intToString(animCount) + "/" + intToString(animCount);
	}
	else if (animKind == ANIM_SEARCH)
	{
		lastCounter = "COMPARISONS: " + intToString(animCount);
		TreeNode* last = NULL;

		if (animCount > 0)
		{
			last = animNodes[animCount - 1];
		}

		if (last != NULL && last->getKey() == animTarget)
		{
			treeView.markNode(last->id, SandboxTreeView::STATE_RESULT, "FOUND");
			addLog("Found " + intToString(animTarget) + " after " + countText(animCount, "comparison"));
		}
		else
		{
			addLog(intToString(animTarget) + " not found after " + countText(animCount, "comparison"));
		}
	}
	else if (animKind == ANIM_LEVEL_SEARCH)
	{
		lastCounter = "CHECKED: " + intToString(animCount);
		TreeNode* found = binaryTree.findValue(animTarget);

		if (found != NULL)
		{
			treeView.markNode(found->id, SandboxTreeView::STATE_RESULT, "FOUND");
			addLog("Found " + intToString(animTarget) + " after checking " + countText(animCount, "chest"));
		}
		else
		{
			addLog(intToString(animTarget) + " not found after checking all " + countText(animCount, "chest"));
		}
	}

	animKind = ANIM_NONE;
}

// ---------------- Max Heap ----------------

// Max Heap buttons. Each real operation: snapshot the array, run it with
// event recording on, then replay the recorded events on the snapshot.
void SandboxScreen::runHeapOperation(const string& name)
{
	if (name == "Next Step")
	{
		if (eventIndex < eventCount)
		{
			setAutoPlay(false);
			stepHeapPlayback();
		}
		else
		{
			addLog("No steps left - run an operation first");
		}
		return;
	}

	if (name == "Auto Play" || name == "Pause")
	{
		if (eventIndex < eventCount)
		{
			setAutoPlay(!autoPlay);
		}
		else
		{
			addLog("No steps left - run an operation first");
		}
		return;
	}

	// Any other operation first jumps to the end of the current playback
	finishHeapPlayback();

	if (name == "Insert")
	{
		int value = 0;

		if (!readInput(value))
		{
			return;
		}

		if (heap.getSize() >= MAX_TREE_NODES)
		{
			addLog("Heap is full (99 values) - " + intToString(value) + " not inserted");
			return;
		}

		if (heap.getHeapSize() != heap.getSize())
		{
			addLog("Insert blocked: a sorted region exists. Press Build Random or Clear first");
			return;
		}

		syncHeapView();
		heap.clearLog();
		heap.insert(value);
		startHeapPlayback("Insert " + intToString(value));
	}
	else if (name == "Extract Max")
	{
		if (heap.isEmpty())
		{
			addLog("Active heap is empty - nothing to extract");
			return;
		}

		int value = 0;
		syncHeapView();
		heap.clearLog();
		heap.extractMax(value);
		startHeapPlayback("Extract Max");
	}
	else if (name == "Build Random")
	{
		seedRandom();

		int count = 8 + rand() % 8;
		int values[15];
		fillDistinct(values, count);

		string description = "Random array:";

		for (int i = 0; i < count; i++)
		{
			description += " " + intToString(values[i]);
		}

		addLog(description);

		heap.loadArray(values, count);
		syncHeapView();
		heap.clearLog();
		heap.buildMaxHeap();
		startHeapPlayback("Build max heap");
	}
	else if (name == "Heap Sort")
	{
		if (heap.getSize() == 0)
		{
			addLog("Heap is empty - press Build Random first");
			return;
		}

		syncHeapView();
		heap.clearLog();
		heap.heapSort();
		startHeapPlayback("Heap sort");
	}
	else if (name == "Clear")
	{
		heap.clear();
		heap.clearLog();
		eventCount = 0;
		eventIndex = 0;
		syncHeapView();
		heapView.clearHighlight();
		addLog("Max Heap cleared");
	}
}

// Copies the real heap's array into the view (the snapshot used for replay)
void SandboxScreen::syncHeapView()
{
	viewSize = heap.getSize();

	if (viewSize > MAX_TREE_NODES)
	{
		viewSize = MAX_TREE_NODES;
	}

	for (int i = 0; i < viewSize; i++)
	{
		viewValues[i] = heap.get(i);
	}

	viewHeapSize = heap.getHeapSize();
	heapView.setState(viewValues, viewSize, viewHeapSize);
}

// Starts replaying the events the last heap operation recorded
void SandboxScreen::startHeapPlayback(const string& title)
{
	eventCount = heap.getLog().size();
	eventIndex = 0;

	heapView.clearHighlight();
	heapView.setState(viewValues, viewSize, viewHeapSize);

	addLog(title + ": " + intToString(eventCount) + " steps");

	if (eventCount > 0)
	{
		setAutoPlay(true);
		heapClock.restart();
	}
}

// Applies one recorded event to the snapshot and writes its text to the log
void SandboxScreen::stepHeapPlayback()
{
	if (eventIndex >= eventCount)
	{
		return;
	}

	const GameEvent& event = heap.getLog().get(eventIndex);
	eventIndex++;

	addLog(event.describe());
	applyHeapEvent(event);
	heapView.setState(viewValues, viewSize, viewHeapSize);

	if (eventIndex >= eventCount)
	{
		addLog("Playback finished");
		setAutoPlay(false);
		syncHeapView();
	}
}

// What each heap event does to the snapshot (field meanings are listed in GameEvent.h)
void SandboxScreen::applyHeapEvent(const GameEvent& event)
{
	int a = event.a;
	int b = event.b;
	bool aValid = a >= 0 && a <= MAX_TREE_NODES;
	bool bValid = b >= 0 && b <= MAX_TREE_NODES;

	if (event.type == GameEvent::HEAP_COMPARE)
	{
		heapView.setHighlight(a, b, HeapView::HIGHLIGHT_BLUE, "CMP");
	}
	else if (event.type == GameEvent::HEAP_SWAP && aValid && bValid)
	{
		int temp = viewValues[a];
		viewValues[a] = viewValues[b];
		viewValues[b] = temp;
		heapView.setHighlight(a, b, HeapView::HIGHLIGHT_GOLD, "SWAP");
	}
	else if (event.type == GameEvent::HEAP_INSERT && aValid)
	{
		viewValues[a] = b;
		viewSize = a + 1;
		viewHeapSize = viewSize;
		heapView.setHighlight(a, -1, HeapView::HIGHLIGHT_GOLD, "NEW");
	}
	else if (event.type == GameEvent::HEAP_SIZE_CHANGE)
	{
		viewHeapSize = b;
	}
	else if (event.type == GameEvent::MARK_SORTED)
	{
		if (a < viewHeapSize)
		{
			viewHeapSize = a;
		}
		heapView.setHighlight(a, -1, HeapView::HIGHLIGHT_GOLD, "SORTED");
	}
	else if (event.type == GameEvent::HEAP_BUILD)
	{
		viewHeapSize = viewSize;
		heapView.clearHighlight();
	}
	else if (event.type == GameEvent::EXTRACT_MAX)
	{
		heapView.setHighlight(0, -1, HeapView::HIGHLIGHT_GOLD, "MAX");
	}
	else if (event.type == GameEvent::HEAPIFY_START)
	{
		heapView.setHighlight(a, -1, HeapView::HIGHLIGHT_BLUE, "HEAPIFY");
	}
	else
	{
		heapView.clearHighlight();
	}
}

// Skips the rest of the playback and shows the real heap
void SandboxScreen::finishHeapPlayback()
{
	if (eventIndex < eventCount)
	{
		addLog("Skipped " + intToString(eventCount - eventIndex) + " remaining steps");
	}

	eventIndex = eventCount;
	setAutoPlay(false);
	syncHeapView();
	heapView.clearHighlight();
}

// Turns auto play on/off and swaps the button label between "Auto Play" and "Pause"
void SandboxScreen::setAutoPlay(bool on)
{
	autoPlay = on;

	if (mode != MODE_HEAP)
	{
		return;
	}

	for (int i = 0; i < opCount; i++)
	{
		if (opButtons[i].getLabel() == "Auto Play" || opButtons[i].getLabel() == "Pause")
		{
			if (on)
			{
				opButtons[i].setLabel("Pause");
			}
			else
			{
				opButtons[i].setLabel("Auto Play");
			}
		}
	}
}

// ---------------- General helpers ----------------

// Root of the tree shown in the current mode (NULL in heap mode)
TreeNode* SandboxScreen::currentRoot()
{
	if (mode == MODE_BINARY_TREE)
	{
		return binaryTree.getRoot();
	}
	if (mode == MODE_BST)
	{
		return bst.getRoot();
	}
	if (mode == MODE_AVL)
	{
		return avl.getRoot();
	}
	return NULL;
}

// Depth-first search for the node with this id
TreeNode* SandboxScreen::findById(TreeNode* node, int id)
{
	if (node == NULL || node->id == id)
	{
		return node;
	}

	TreeNode* found = findById(node->left, id);

	if (found != NULL)
	{
		return found;
	}

	return findById(node->right, id);
}

// Gives the view the current root (needed after every change: nodes move or get deleted)
void SandboxScreen::refreshTreeView()
{
	treeView.setTree(currentRoot());
}

// Reads the value box; writes a hint to the log if it is empty
bool SandboxScreen::readInput(int& value)
{
	if (!input.getValue(value))
	{
		addLog("Type a number in the Value box first");
		return false;
	}
	return true;
}

// Seeds rand() once, using how long the player waited before the first Random
void SandboxScreen::seedRandom()
{
	if (!randomSeeded)
	{
		srand((unsigned int)seedClock.getElapsedTime().asMicroseconds());
		randomSeeded = true;
	}
}

// Fills out[] with count different random values between 1 and 99
void SandboxScreen::fillDistinct(int out[], int count)
{
	int filled = 0;

	while (filled < count)
	{
		int candidate = 1 + rand() % 99;
		bool used = false;

		for (int i = 0; i < filled; i++)
		{
			if (out[i] == candidate)
			{
				used = true;
			}
		}

		if (!used)
		{
			out[filled] = candidate;
			filled++;
		}
	}
}

// Adds a message to the log, wrapping long messages at spaces
void SandboxScreen::addLog(const string& message)
{
	bool error = isErrorMessage(message);
	bool first = true;
	string rest = message;

	while ((int)rest.length() > LOG_WIDTH)
	{
		int cut = LOG_WIDTH;

		while (cut > 0 && rest[cut] != ' ')
		{
			cut--;
		}

		if (cut == 0)
		{
			pushLogLine(rest.substr(0, LOG_WIDTH), first, error);
			rest = rest.substr(LOG_WIDTH);
		}
		else
		{
			pushLogLine(rest.substr(0, cut), first, error);
			rest = rest.substr(cut + 1);
		}

		first = false;
	}

	pushLogLine(rest, first, error);
}

// Appends one line; when the log is full the oldest line is dropped
void SandboxScreen::pushLogLine(const string& line, bool startsMessage, bool isError)
{
	if (logCount == LOG_LINES)
	{
		for (int i = 1; i < LOG_LINES; i++)
		{
			logLines[i - 1] = logLines[i];
			logStarts[i - 1] = logStarts[i];
			logError[i - 1] = logError[i];
		}

		logCount--;
	}

	logLines[logCount] = line;
	logStarts[logCount] = startsMessage;
	logError[logCount] = isError;
	logCount++;
}

// Messages about something that failed or was refused get a red marker (like "Wrong chest")
bool SandboxScreen::isErrorMessage(const string& message) const
{
	string words[11] = { "not found", "rejected", "blocked", "full", "empty", "= false",
		"out of range", "Type a number", "No steps", "not in the tree", "has no" };

	for (int i = 0; i < 11; i++)
	{
		if (message.find(words[i]) != string::npos)
		{
			return true;
		}
	}
	return false;
}

string SandboxScreen::modeName() const
{
	if (mode == MODE_BINARY_TREE)
	{
		return "Binary Tree";
	}
	if (mode == MODE_BST)
	{
		return "BST";
	}
	if (mode == MODE_AVL)
	{
		return "AVL";
	}
	return "Max Heap";
}

// Copy of the text with a-z turned into A-Z
string SandboxScreen::upperCase(const string& value) const
{
	string result = value;

	for (int i = 0; i < (int)result.length(); i++)
	{
		if (result[i] >= 'a' && result[i] <= 'z')
		{
			result[i] = (char)(result[i] - 'a' + 'A');
		}
	}

	return result;
}

// "1 comparison", "3 comparisons" (singular when the count is 1)
string SandboxScreen::countText(int count, const string& word) const
{
	if (count == 1)
	{
		return "1 " + word;
	}
	return intToString(count) + " " + word + "s";
}

// Live counter on the alarm panel: traversal steps, search comparisons or heap playback step
string SandboxScreen::counterText()
{
	if (animKind == ANIM_TRAVERSAL)
	{
		return upperCase(animName) + ": " + intToString(animIndex) + "/" + intToString(animCount);
	}

	if (animKind == ANIM_SEARCH)
	{
		return "COMPARISONS: " + intToString(animIndex);
	}

	if (animKind == ANIM_LEVEL_SEARCH)
	{
		return "CHECKED: " + intToString(animIndex);
	}

	if (mode == MODE_HEAP && eventCount > 0)
	{
		return "STEP: " + intToString(eventIndex) + "/" + intToString(eventCount);
	}

	if (!lastCounter.empty())
	{
		return lastCounter;
	}

	if (mode == MODE_HEAP)
	{
		return "HEAP SIZE: " + intToString(heap.getSize());
	}

	if (mode == MODE_BINARY_TREE)
	{
		return "CHESTS: " + intToString(binaryTree.countNodes());
	}

	return "CHESTS: " + intToString(searchTreeCount());
}

// ---------------- Drawing ----------------

// Draws a texture stretched to a rectangle (same as GameplayScreen::drawImage)
void SandboxScreen::drawImage(RenderTarget& target, const Texture& texture, Vector2f position, Vector2f size) const
{
	Vector2u original = texture.getSize();

	if (original.x == 0 || original.y == 0)
	{
		return;
	}

	Sprite sprite(texture);
	sprite.setPosition(position);
	sprite.setScale({ size.x / original.x, size.y / original.y });
	target.draw(sprite);
}

// Plain text, top-left at position
void SandboxScreen::drawText(RenderTarget& target, const string& value, unsigned int size,
	Vector2f position, Color color) const
{
	Text text(font, value, size);
	text.setFillColor(color);
	text.setPosition(position);
	target.draw(text);
}

// Text centred on a point, optionally bold
void SandboxScreen::drawCenteredText(RenderTarget& target, const string& value, unsigned int size,
	Vector2f center, Color color, bool bold) const
{
	Text text(font, value, size);

	if (bold)
	{
		text.setStyle(Text::Bold);
	}

	text.setFillColor(color);

	FloatRect bounds = text.getLocalBounds();
	text.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
	text.setPosition(center);
	target.draw(text);
}

// Small coloured square followed by its meaning
void SandboxScreen::drawSwatch(RenderTarget& target, float x, float y, Color color, const string& label) const
{
	RectangleShape box({ 14.0f, 14.0f });
	box.setPosition({ x, y + 3.0f });
	box.setFillColor(color);
	box.setOutlineThickness(1.0f);
	box.setOutlineColor(Color(255, 217, 135));
	target.draw(box);

	drawText(target, label, 15, { x + 20.0f, y }, Color(244, 226, 202));
}

// Two short help lines for the mission panel
void SandboxScreen::hintLines(string& first, string& second) const
{
	if (mode == MODE_BINARY_TREE && pickingLca)
	{
		if (lcaFirstId == -1)
		{
			first = "LCA: click the FIRST chest";
		}
		else
		{
			first = "LCA: click the SECOND chest";
		}
		second = "in the tree.";
	}
	else if (mode == MODE_BINARY_TREE)
	{
		first = "Type a value: Enter = Insert.";
		second = "Search walks in level order";
	}
	else if (mode == MODE_HEAP && eventCount > 0 && eventIndex < eventCount)
	{
		first = "Space / Next Step = 1 event";
		second = "Auto Play runs the rest";
	}
	else if (mode == MODE_AVL)
	{
		first = "Value (or k), then an";
		second = "operation. Enter = Insert";
	}
	else
	{
		first = "Click the box, type a value,";
		second = "pick an operation. Enter = Insert";
	}
}

// Compact colour key (every colour also has its text label on the chests)
void SandboxScreen::drawLegend(RenderTarget& target) const
{
	float left = 67.0f;
	float right = 222.0f;
	float y = 452.0f;
	float row = 22.0f;

	if (mode == MODE_HEAP)
	{
		drawSwatch(target, left, y, SandboxTreeView::tagFill(SandboxTreeView::STATE_VISITING), "CMP / HEAPIFY");
		drawSwatch(target, right, y, SandboxTreeView::tagFill(SandboxTreeView::STATE_RESULT), "SWAP / NEW");
		drawSwatch(target, left, y + row, Color(70, 120, 72), "sorted cell");
		drawSwatch(target, right, y + row, Color(150, 88, 40), "heap cell");
		drawText(target, "Glowing chest = being changed", 15, { left, y + 2.0f * row }, Color(244, 226, 202));
		return;
	}

	drawSwatch(target, left, y, SandboxTreeView::tagFill(SandboxTreeView::STATE_VISITING), "VISIT");
	drawSwatch(target, right, y, SandboxTreeView::tagFill(SandboxTreeView::STATE_RESULT), "FOUND / NEW");
	drawSwatch(target, left, y + row, SandboxTreeView::tagFill(SandboxTreeView::STATE_SKIPPED), "SKIP");
	drawSwatch(target, right, y + row, SandboxTreeView::tagFill(SandboxTreeView::STATE_DONE), "#n / PATH");

	if (mode == MODE_AVL)
	{
		drawSwatch(target, left, y + 2.0f * row, Color(60, 170, 90), "balance 0");
		drawSwatch(target, right, y + 2.0f * row, Color(220, 190, 50), "balance +1/-1");
		drawSwatch(target, left, y + 3.0f * row, Color(210, 60, 60), "balance +2/-2");
		drawText(target, "h = height", 15, { right, y + 3.0f * row }, Color(244, 226, 202));
	}
	else
	{
		drawText(target, "Glow = visiting / result,", 15, { left, y + 2.0f * row }, Color(244, 226, 202));
		drawText(target, "open = visited, faded = skipped", 15, { left, y + 3.0f * row }, Color(244, 226, 202));
	}
}

// Left panel: mode heading, hint, Value box, Random button and legend (inside mission_panel.png)
void SandboxScreen::drawMissionPanel(RenderTarget& target) const
{
	if (missionLoaded)
	{
		drawImage(target, missionTexture, { 18.0f, 185.0f }, { 390.0f, 425.0f });
	}

	drawCenteredText(target, upperCase(modeName()), 27, { 208.0f, 325.0f }, Color(255, 219, 145), true);

	string first;
	string second;
	hintLines(first, second);
	drawText(target, first, 18, { 67.0f, 342.0f }, Color(244, 226, 202));
	drawText(target, second, 18, { 67.0f, 364.0f }, Color(244, 226, 202));

	drawText(target, "Value:", 20, { 67.0f, 406.0f }, Color(255, 217, 132));
	input.draw(target, font);
	randomButton.draw(target, font);

	drawLegend(target);
}

// Right panel: event log on the parchment, dark brown text, green/red markers and dividers
void SandboxScreen::drawLogPanel(RenderTarget& target) const
{
	if (logLoaded)
	{
		drawImage(target, logTexture, { 1195.0f, 185.0f }, { 390.0f, 425.0f });
	}

	drawCenteredText(target, "EVENT LOG", 25, { 1390.0f, 270.0f }, Color(255, 226, 171), true);

	for (int i = 0; i < logCount; i++)
	{
		float y = 305.0f + 20.0f * i;

		if (logStarts[i])
		{
			if (i > 0)
			{
				RectangleShape divider({ 275.0f, 1.0f });
				divider.setPosition({ 1252.0f, y - 2.0f });
				divider.setFillColor(Color(151, 111, 74, 90));
				target.draw(divider);
			}

			CircleShape marker(4.0f);
			marker.setPosition({ 1243.0f, y + 5.0f });

			if (logError[i])
			{
				marker.setFillColor(Color(170, 52, 44));
			}
			else
			{
				marker.setFillColor(Color(51, 125, 64));
			}

			target.draw(marker);
		}

		drawText(target, logLines[i], 15, { 1256.0f, y }, Color(65, 39, 31));
	}
}

// Whole screen, in the campaign's layout: background, title, alarm, panels, buttons, then the vault
void SandboxScreen::draw(RenderTarget& target)
{
	// The tree may have changed since the last frame
	refreshTreeView();

	if (backgroundLoaded)
	{
		drawImage(target, backgroundTexture, { 0.0f, 0.0f }, { 1600.0f, 900.0f });
	}
	else
	{
		RectangleShape background({ 1600.0f, 900.0f });
		background.setFillColor(Color(30, 21, 53));
		target.draw(background);
	}

	if (alarmLoaded)
	{
		drawImage(target, alarmTexture, { 505.0f, 100.0f }, { 590.0f, 100.0f });
	}

	// Campaign-style framed title panels
	RectangleShape gameTitleBox({ 360.0f, 76.0f });
	gameTitleBox.setPosition({ 18.0f, 14.0f });
	gameTitleBox.setFillColor(Color(55, 16, 70, 235));
	gameTitleBox.setOutlineColor(Color(227, 153, 57));
	gameTitleBox.setOutlineThickness(3.0f);
	target.draw(gameTitleBox);

	RectangleShape modeTitleBox({ 420.0f, 76.0f });
	modeTitleBox.setPosition({ 565.0f, 14.0f });
	modeTitleBox.setFillColor(Color(55, 16, 70, 235));
	modeTitleBox.setOutlineColor(Color(227, 153, 57));
	modeTitleBox.setOutlineThickness(3.0f);
	target.draw(modeTitleBox);

	drawCenteredText(target, "VAULT HEIST", 35, { 198.0f, 42.0f }, Color(255, 213, 120), true);
	drawCenteredText(target, "Esc = menu", 15, { 198.0f, 72.0f }, Color(220, 200, 235), false);
	drawCenteredText(target, "Sandbox - " + modeName(), 28, { 775.0f, 52.0f }, Color(255, 226, 165), true);
	drawText(target, counterText(), 26, { 660.0f, 128.0f }, Color(255, 226, 177));

	for (int i = 0; i < MODE_COUNT; i++)
	{
		tabs[i].draw(target, font);
	}

	drawMissionPanel(target);
	drawLogPanel(target);

	for (int i = 0; i < opCount; i++)
	{
		opButtons[i].draw(target, font);
	}

	// The vault last, so a chest tooltip is never hidden under a panel
	if (mode == MODE_HEAP)
	{
		heapView.draw(target, font);
	}
	else
	{
		treeView.draw(target, font);
	}
}
