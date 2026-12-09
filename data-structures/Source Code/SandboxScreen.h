#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "BinaryTree.h"
#include "BST.h"
#include "AVL.h"
#include "MaxHeap.h"
#include "SandboxTreeView.h"
#include "HeapView.h"
#include "UIButton.h"
#include "NumberInput.h"

// Free-play screen: pick a structure (Binary Tree, BST, AVL, Max Heap),
// run its operations and watch them step by step. Uses the 1600x900 game view.
class SandboxScreen
{
public:
	// Modes (one tab each)
	static const int MODE_BINARY_TREE = 0;
	static const int MODE_BST = 1;
	static const int MODE_AVL = 2;
	static const int MODE_HEAP = 3;
	static const int MODE_COUNT = 4;

	// Tree animation kinds
	static const int ANIM_NONE = 0;
	static const int ANIM_TRAVERSAL = 1;
	static const int ANIM_SEARCH = 2;
	static const int ANIM_LEVEL_SEARCH = 3;   // Binary Tree search: level-order walk

	// BinaryTree traversals use fixed 100-element arrays, so trees stop at 99 nodes
	static const int MAX_TREE_NODES = 99;
	static const int MAX_BUTTONS = 14;
	static const int BUTTONS_PER_ROW = 10;    // more buttons than this -> two rows
	static const int LOG_LINES = 12;
	static const int LOG_WIDTH = 38;  // characters per log line before wrapping

private:
	// Same font and panel images as the campaign (GameplayScreen)
	sf::Font font;
	sf::Texture backgroundTexture;
	sf::Texture missionTexture;
	sf::Texture logTexture;
	sf::Texture alarmTexture;
	bool backgroundLoaded;
	bool missionLoaded;
	bool logLoaded;
	bool alarmLoaded;

	int mode;

	// The four data structures (each one owns its own nodes / array)
	BinaryTree binaryTree;
	BST bst;
	AVL avl;
	MaxHeap heap;

	SandboxTreeView treeView;
	HeapView heapView;

	// Top bar and left panel controls
	UIButton tabs[MODE_COUNT];
	UIButton randomButton;
	NumberInput input;
	UIButton opButtons[MAX_BUTTONS];
	int opCount;

	// Event log (oldest first). A long message wraps onto several lines;
	// only its first line gets a marker and a divider above it.
	std::string logLines[LOG_LINES];
	bool logStarts[LOG_LINES];  // true = first line of a message
	bool logError[LOG_LINES];   // true = red marker, false = green marker
	int logCount;

	// Alarm panel text kept after an animation ends (e.g. "COMPARISONS: 3")
	std::string lastCounter;

	// Tree animation: one node highlighted every 0.5 s
	TreeNode* animNodes[MAX_TREE_NODES + 1];
	int animCount;
	int animIndex;
	int animKind;
	int animTarget;         // value being searched for
	std::string animName;   // "Preorder", "Search", ...
	sf::Clock animClock;

	// LCA: the player clicks two nodes
	bool pickingLca;
	int lcaFirstId;

	// First value for sandbox operations that need two inputs
	std::string pendingRangeOperation;
	int pendingFirstValue;

	// Heap playback: events are replayed on a snapshot of the array
	int viewValues[MAX_TREE_NODES + 1];
	int viewSize;
	int viewHeapSize;
	int eventCount;
	int eventIndex;
	bool autoPlay;
	sf::Clock heapClock;

	bool randomSeeded;
	sf::Clock seedClock;

	// Setup and mode switching
	void setupControls();
	void switchMode(int newMode);
	void setOperationLabels();

	// Operations
	void runOperation(const std::string& name);
	void runBinaryTreeOperation(const std::string& name);
	void runSearchTreeOperation(const std::string& name);
	void runHeapOperation(const std::string& name);
	void runRandom();

	// Binary Tree
	void randomBinaryTree();
	void clearBinaryTree();
	void insertBinaryTree();
	void deleteBinaryTree();
	void startLevelSearch(int value);
	void startTraversal(const std::string& name);
	void pickLcaNode(TreeNode* node);

	// BST / AVL helpers (call the right structure for the current mode)
	TreeNode* searchTreeRoot();
	bool searchTreeContains(int value);
	void searchTreeInsert(int value);
	void searchTreeRemove(int value);
	TreeNode* searchTreeFind(int value);
	int searchTreeCount();
	void searchTreeClear();
	void randomSearchTree();
	void startSearch(int value);
	void reportAvlRotations();
	void markSubtree(TreeNode* node, int state, const std::string& label);
	void markRangePruning(TreeNode* node, int lo, int hi);
	bool readPairInput(const std::string& name, int& first, int& second);

	// Tree animation
	void stopTreeAnimation();
	void stepTreeAnimation();
	void finishTreeAnimation();

	// Heap playback
	void syncHeapView();
	void startHeapPlayback(const std::string& title);
	void stepHeapPlayback();
	void applyHeapEvent(const GameEvent& event);
	void finishHeapPlayback();
	void setAutoPlay(bool on);

	// Helpers
	TreeNode* currentRoot();
	TreeNode* findById(TreeNode* node, int id);
	void refreshTreeView();
	bool readInput(int& value);
	void seedRandom();
	void fillDistinct(int out[], int count);
	void addLog(const std::string& message);
	void pushLogLine(const std::string& line, bool startsMessage, bool isError);
	bool isErrorMessage(const std::string& message) const;
	std::string modeName() const;
	std::string upperCase(const std::string& value) const;
	std::string countText(int count, const std::string& word) const;
	std::string counterText();

	// Mouse buttons: an action runs when the mouse is released over the button it went down on
	void pressButtons(sf::Vector2f point);
	void releaseButtons(sf::Vector2f point);

	// Drawing (positions copied from GameplayScreen::draw)
	void drawImage(sf::RenderTarget& target, const sf::Texture& texture, sf::Vector2f position, sf::Vector2f size) const;
	void drawText(sf::RenderTarget& target, const std::string& value, unsigned int size,
		sf::Vector2f position, sf::Color color) const;
	void drawCenteredText(sf::RenderTarget& target, const std::string& value, unsigned int size,
		sf::Vector2f center, sf::Color color, bool bold) const;
	void drawSwatch(sf::RenderTarget& target, float x, float y, sf::Color color, const std::string& label) const;
	void drawMissionPanel(sf::RenderTarget& target) const;
	void drawLegend(sf::RenderTarget& target) const;
	void drawLogPanel(sf::RenderTarget& target) const;
	void hintLines(std::string& first, std::string& second) const;

public:
	SandboxScreen();

	void handleEvent(const sf::Event& event, sf::RenderTarget& target);
	void update();
	void draw(sf::RenderTarget& target);
};
