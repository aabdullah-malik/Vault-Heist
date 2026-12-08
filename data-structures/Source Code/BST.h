#pragma once
#include "BSTNode.h"

class BST
{
private:
	TreeNode* root;
	int nextId;

	// Memory management
	void destroyTree(TreeNode* node);

	// Insertion and deletion
	TreeNode* insertRecursive(TreeNode* node, int value);
	TreeNode* deleteRecursive(TreeNode* node, int value);

	// Searching
	TreeNode* searchRecursive(TreeNode* node, int value);

	// Minimum and maximum
	TreeNode* findMinNode(TreeNode* node);
	TreeNode* findMaxNode(TreeNode* node);

	// BST validation
	bool validateBST(TreeNode* node, long long minValue, long long maxValue);

	// Traversal
	void inorderRecursive(TreeNode* node, int result[], int& index);
	void rangeQueryRecursive(TreeNode* node, int lo, int hi, int result[], int& size);
	TreeNode* kthSmallestRecursive(TreeNode* node, int k, int& count);

	// Counting nodes
	int countNodesRecursive(TreeNode* node);

public:
	// Constructor and destructor
	BST();
	~BST();

	// Basic operations
	TreeNode* getRoot();
	TreeNode* createNode(int value);
	int countNodes();

	// Insertion and deletion
	void insert(int value);
	void remove(int value);

	// Searching
	TreeNode* search(int value);
	bool contains(int value);

	// Minimum and maximum
	TreeNode* findMin();
	TreeNode* findMax();

	// Successor and predecessor
	TreeNode* successor(int value);
	TreeNode* predecessor(int value);

	// BST validation
	bool isValidBST();

	// Traversal
	void inorder(int result[], int& size);

	// Range query, order statistics, and lowest common ancestor
	void rangeQuery(int lo, int hi, int result[], int& size);
	TreeNode* kthSmallest(int k);
	TreeNode* lcaBST(int a, int b);

	void clear();
};
