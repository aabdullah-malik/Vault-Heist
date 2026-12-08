#pragma once
#include "AVLNode.h"
#include "EventLog.h"
#include <cmath>
using namespace std;

class AVL
{
public:
	static const int CASE_LL = 1;
	static const int CASE_RR = 2;
	static const int CASE_LR = 3;
	static const int CASE_RL = 4;
	static const int OP_INSERT = 1;
	static const int OP_DELETE = 2;
private:
	bool recording;
	EventLog log;
	int currentOperation;
	void record(int type, int a = 0, int b = 0, int c = 0);
	
	TreeNode* root;
	int nextId;

	// Memory management
	void destroyTree(TreeNode* node);

	// Insertion and deletion
	TreeNode* insertRecursive(TreeNode* node, int value);
	TreeNode* deleteRecursive(TreeNode* node, int value);

	// Manual operations (do not automatically rebalance)
	TreeNode* insertWithoutBalanceRecursive(TreeNode* node, int value);
	TreeNode* rotateAtRecursive(TreeNode* node, int pivotId, bool left, bool& changed);
	TreeNode* deleteWithoutBalanceRecursive(TreeNode* node, int value);
	bool checkMetadataRecursive(TreeNode* node, int& height, int& size);

	// Searching
	TreeNode* searchRecursive(TreeNode* node, int value);

	// Minimum and maximum
	TreeNode* findMinNode(TreeNode* node);
	TreeNode* findMaxNode(TreeNode* node);

	// Height and size
	int getHeight(TreeNode* node);
	int getSize(TreeNode* node);
	void updateHeight(TreeNode* node);

	// Balancing
	int getBalanceFactor(TreeNode* node);
	TreeNode* rotateLeft(TreeNode* node);
	TreeNode* rotateRight(TreeNode* node);
	TreeNode* balanceNode(TreeNode* node);

	// AVL validation
	bool validateAVL(TreeNode* node, long long minValue, long long maxValue, int& height, int& size);

	// Traversal
	void inorderRecursive(TreeNode* node, int result[], int& index);

	// Counting nodes
	int countNodesRecursive(TreeNode* node);

public:
	// Constructor and destructor
	AVL();
	~AVL();

	// Basic operations
	TreeNode* getRoot();
	TreeNode* createNode(int value);
	int countNodes();

	// Insertion and deletion
	void insert(int value);
	void remove(int value);

	// Manual rotation support for Act 3
	bool insertWithoutBalance(int value);
	bool rotateAt(int pivotId, bool left);
	bool deleteWithoutBalance(int value);
	bool validateMetadata();

	// Searching
	TreeNode* search(int value);
	bool contains(int value);

	// Minimum and maximum
	TreeNode* findMin();
	TreeNode* findMax();

	// AVL properties
	int height();
	bool isValidAVL();

	// Order statistics
	TreeNode* kthLargest(int k);
	TreeNode* kth(int k);
	int rank(int key);
	int countInRange(int lo, int hi);

	// Traversal
	void inorder(int result[], int& size);

	void clear();
	void setRecording(bool on);
	bool isRecording() const;
	const EventLog& getLog() const;
	void clearLog();
};
