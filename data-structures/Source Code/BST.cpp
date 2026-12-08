
#include "BST.h"

// Memory management
void BST::destroyTree(TreeNode* node)
{
	if (node == NULL)
	{
		return;
	}

	destroyTree(node->left);
	destroyTree(node->right);

	delete node;
}

// Insertion and deletion
TreeNode* BST::insertRecursive(TreeNode* node, int value)
{
	if (node == NULL)
	{
		return createNode(value);
	}

	if (value < node->getKey())
	{
		node->left = insertRecursive(node->left, value);
	}
	else if (value > node->getKey())
	{
		node->right = insertRecursive(node->right, value);
	}

	return node;
}
TreeNode* BST::deleteRecursive(TreeNode* node, int value)
{
	if (node == NULL)
	{
		return NULL;
	}

	if (value < node->getKey())
	{
		node->left = deleteRecursive(node->left, value);
	}
	else if (value > node->getKey())
	{
		node->right = deleteRecursive(node->right, value);
	}
	else
	{
		// No children
		if (node->left == NULL && node->right == NULL)
		{
			delete node;
			return NULL;
		}

		// Only left child
		if (node->left != NULL && node->right == NULL)
		{
			TreeNode* temp = node->left;
			delete node;
			return temp;
		}

		// Only right child
		if (node->left == NULL && node->right != NULL)
		{
			TreeNode* temp = node->right;
			delete node;
			return temp;
		}

		// Both children
		TreeNode* successor = findMinNode(node->right);

		int successorKey = successor->getKey();
		int successorTreasure = successor->getTreasure();

		node->setKey(successorKey);
		node->setTreasure(successorTreasure);

		node->right = deleteRecursive(node->right, successorKey);
	}

	return node;
}


// Searching
TreeNode* BST::searchRecursive(TreeNode* node, int value)
{
	if (node == NULL)
	{
		return NULL;
	}

	if (node->getKey() == value)
	{
		return node;
	}

	if (value < node->getKey())
	{
		return searchRecursive(node->left, value);
	}
	else
	{
		return searchRecursive(node->right, value);
	}
}

// Minimum and maximum
TreeNode* BST::findMinNode(TreeNode* node)
{
	if (node == NULL)
	{
		return NULL;
	}

	if (node->left == NULL)
	{
		return node;
	}

	return findMinNode(node->left);
}

TreeNode* BST::findMaxNode(TreeNode* node)
{
	if (node == NULL)
	{
		return NULL;
	}

	if (node->right == NULL)
	{
		return node;
	}

	return findMaxNode(node->right);
}

// BST validation
bool BST::validateBST(TreeNode* node, long long minValue, long long maxValue)
{
	if (node == NULL)
	{
		return true;
	}

	if (node->getKey() >= maxValue || node->getKey() <= minValue)
	{
		return false;
	}

	if (node->value != node->getKey())
	{
		return false;
	}

	bool left = validateBST(node->left, minValue, node->getKey());
	bool right = validateBST(node->right, node->getKey(), maxValue);

	return left && right;
}

// Traversal
void BST::inorderRecursive(TreeNode* node, int result[], int& index)
{
	if (node == NULL)
	{
		return;
	}

	inorderRecursive(node->left, result, index);

	result[index++] = node->getKey();

	inorderRecursive(node->right, result, index);
}

// Range query: skip branches that cannot contain a key in the requested range.
void BST::rangeQueryRecursive(TreeNode* node, int lo, int hi, int result[], int& size)
{
	if (node == NULL)
	{
		return;
	}

	if (node->getKey() > lo)
	{
		rangeQueryRecursive(node->left, lo, hi, result, size);
	}

	if (node->getKey() >= lo && node->getKey() <= hi)
	{
		result[size++] = node->getKey();
	}

	if (node->getKey() < hi)
	{
		rangeQueryRecursive(node->right, lo, hi, result, size);
	}
}

// Count visited nodes in inorder order until the k-th smallest is reached.
TreeNode* BST::kthSmallestRecursive(TreeNode* node, int k, int& count)
{
	if (node == NULL)
	{
		return NULL;
	}

	TreeNode* found = kthSmallestRecursive(node->left, k, count);
	if (found != NULL)
	{
		return found;
	}

	count++;
	if (count == k)
	{
		return node;
	}

	return kthSmallestRecursive(node->right, k, count);
}

// Counting nodes
int BST::countNodesRecursive(TreeNode* node)
{
	if (node == NULL)
	{
		return 0;
	}

	return 1 + countNodesRecursive(node->left) + countNodesRecursive(node->right);
}

// Constructor and destructor
BST::BST()
{
	root = NULL;
	nextId = 1;
}

BST::~BST()
{
	destroyTree(root);
	root = NULL;
}

// Basic operations
TreeNode* BST::getRoot()
{
	return root;
}

TreeNode* BST::createNode(int value)
{
	TreeNode* node = new BSTNode(nextId, value, 0);
	nextId++;

	return node;
}

int BST::countNodes()
{
	return countNodesRecursive(root);
}

// Insertion and deletion
void BST::insert(int value)
{
	root = insertRecursive(root, value);
}
void BST::remove(int value)
{
	root = deleteRecursive(root, value);
}

// Searching
TreeNode* BST::search(int value)
{
	return searchRecursive(root, value);
}

bool BST::contains(int value)
{
	return searchRecursive(root, value) != NULL;
}

// Minimum and maximum
TreeNode* BST::findMin()
{
	return findMinNode(root);
}
TreeNode* BST::findMax()
{
	return findMaxNode(root);
}

// Successor and predecessor
TreeNode* BST::successor(int value)
{
	if (!contains(value))
	{
		return NULL;
	}

	TreeNode* current = root;
	TreeNode* successorNode = NULL;

	while (current != NULL)
	{
		if (value < current->getKey())
		{
			successorNode = current;
			current = current->left;
		}
		else
		{
			current = current->right;
		}
	}

	return successorNode;
}
TreeNode* BST::predecessor(int value)
{
	if (!contains(value))
	{
		return NULL;
	}

	TreeNode* current = root;
	TreeNode* predecessorNode = NULL;

	while (current != NULL)
	{
		if (value > current->getKey())
		{
			predecessorNode = current;
			current = current->right;
		}
		else
		{
			current = current->left;
		}
	}

	return predecessorNode;
}


// BST validation
bool BST::isValidBST()
{
	return validateBST(root, -2147483649LL, 2147483648LL);
}

// Traversal
void BST::inorder(int result[], int& size)
{
	size = 0;
	inorderRecursive(root, result, size);
}


void BST::rangeQuery(int lo, int hi, int result[], int& size)
{
	size = 0;
	if (lo > hi)
	{
		return;
	}

	rangeQueryRecursive(root, lo, hi, result, size);
}

TreeNode* BST::kthSmallest(int k)
{
	if (k <= 0)
	{
		return NULL;
	}

	int count = 0;
	return kthSmallestRecursive(root, k, count);
}

TreeNode* BST::lcaBST(int a, int b)
{
	// Both keys must exist for their lowest common ancestor to be meaningful.
	if (!contains(a) || !contains(b))
	{
		return NULL;
	}

	TreeNode* current = root;
	while (current != NULL)
	{
		if (a < current->getKey() && b < current->getKey())
		{
			current = current->left;
		}
		else if (a > current->getKey() && b > current->getKey())
		{
			current = current->right;
		}
		else
		{
			return current;
		}
	}

	return NULL;
}

void BST::clear()
{
	destroyTree(root);
	root = NULL;
	nextId = 1;
}