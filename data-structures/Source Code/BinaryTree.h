#pragma once
#include "TreeNode.h"
#include <iostream>
#include <cmath>
using namespace std;

class BinaryTree
{
private:
	TreeNode* root;
	int nextId;

	// Memory management
	void destroyTree(TreeNode* node);

	// Recursive traversals
	void preorderRecursive(TreeNode* node, int result[], int& index);
	void inorderRecursive(TreeNode* node, int result[], int& index);
	void postorderRecursive(TreeNode* node, int result[], int& index);

	// Tree properties
	int calculateHeight(TreeNode* node);
	int calculateDiameter(TreeNode* node, int& height);

	// Reconstruction
	TreeNode* buildFromPreIn(int preorder[], int inorder[], int inStart, int inEnd, int& preIndex);
	TreeNode* buildFromPostIn(int postorder[], int inorder[], int inStart, int inEnd, int& postIndex);

	// LCA and paths
	TreeNode* findLCA(TreeNode* node, int id1, int id2);
	bool findPath(TreeNode* node, int id, int path[], int& length);

	// Mirror and comparison
	void mirrorRecursive(TreeNode* node);
	bool compareTrees(TreeNode* first, TreeNode* second);
	bool checkSymmetric(TreeNode* left, TreeNode* right);

	// counting nodes
	int countNodesRecursive(TreeNode* node);

public:
	// Constructor and destructor
	BinaryTree();
	~BinaryTree();

	// Basic operations
	TreeNode* getRoot();
	TreeNode* createNode(int value);
	int countNodes();

	// Recursive traversals
	void preorder(int result[], int& size);
	void inorder(int result[], int& size);
	void postorder(int result[], int& size);

	// Iterative traversals
	void preorderIterative(int result[], int& size);
	void inorderIterative(int result[], int& size);
	void postorderIterative(int result[], int& size);
	void levelOrder(int result[], int& size);

	// Reconstruction
	void buildFromPreorderInorder(int preorder[], int inorder[], int size);
	void buildFromPostorderInorder(int postorder[], int inorder[], int size);

	// Tree properties
	int height();
	int diameter();

	// LCA and paths
	TreeNode* lca(int id1, int id2);
	bool pathTo(int id, int path[], int& length);
	int pathLength(int id1, int id2);

	// Mirror and comparison
	void mirror();
	bool isSameTree(BinaryTree& other);
	bool isSymmetric();

	void buildFromLevelOrder(const int values[], const bool isNull[], int count);
	bool insertLevelOrder(int value);
	bool removeValue(int value);
	TreeNode* findValue(int value);
};