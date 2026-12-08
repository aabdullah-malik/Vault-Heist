#include "AVL.h"

// Memory management
void AVL::destroyTree(TreeNode* node)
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
TreeNode* AVL::insertRecursive(TreeNode* node, int value)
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
	else
	{
		return node;  // ignoring duplicates
	}

	return balanceNode(node);
}
TreeNode* AVL::deleteRecursive(TreeNode* node, int value)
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

	return balanceNode(node);
}


// Manual AVL operations retain valid height and subtree-size metadata
TreeNode* AVL::insertWithoutBalanceRecursive(TreeNode* node, int value)
{
	if (node == NULL)
	{
		return createNode(value);
	}
	if (value < node->getKey())
	{
		node->left = insertWithoutBalanceRecursive(node->left, value);
	}
	else if (value > node->getKey())
	{
		node->right = insertWithoutBalanceRecursive(node->right, value);
	}
	updateHeight(node);
	return node;
}

bool AVL::insertWithoutBalance(int value)
{
	if (contains(value))
	{
		return false;
	}
	root = insertWithoutBalanceRecursive(root, value);
	return true;
}

TreeNode* AVL::deleteWithoutBalanceRecursive(TreeNode* node, int value)
{
	if (node == NULL)
	{
		return NULL;
	}
	if (value < node->getKey())
	{
		node->left = deleteWithoutBalanceRecursive(node->left, value);
	}
	else if (value > node->getKey())
	{
		node->right = deleteWithoutBalanceRecursive(node->right, value);
	}
	else
	{
		if (node->left == NULL || node->right == NULL)
		{
			TreeNode* child = node->left != NULL ? node->left : node->right;
			delete node;
			return child;
		}
		TreeNode* successor = findMinNode(node->right);
		int successorKey = successor->getKey();
		node->setKey(successorKey);
		node->setTreasure(successor->getTreasure());
		node->right = deleteWithoutBalanceRecursive(node->right, successorKey);
	}
	updateHeight(node);
	return node;
}

bool AVL::deleteWithoutBalance(int value)
{
	if (!contains(value))
	{
		return false;
	}
	root = deleteWithoutBalanceRecursive(root, value);
	return true;
}

TreeNode* AVL::rotateAtRecursive(TreeNode* node, int pivotId, bool left, bool& changed)
{
	if (node == NULL)
	{
		return NULL;
	}
	if (node->id == pivotId)
	{
		if (left && node->right != NULL)
		{
			changed = true;
			return rotateLeft(node);
		}
		if (!left && node->left != NULL)
		{
			changed = true;
			return rotateRight(node);
		}
		return node;
	}
	node->left = rotateAtRecursive(node->left, pivotId, left, changed);
	if (!changed)
	{
		node->right = rotateAtRecursive(node->right, pivotId, left, changed);
	}
	updateHeight(node);
	return node;
}

bool AVL::rotateAt(int pivotId, bool left)
{
	bool changed = false;
	root = rotateAtRecursive(root, pivotId, left, changed);
	return changed;
}

bool AVL::checkMetadataRecursive(TreeNode* node, int& height, int& size)
{
	if (node == NULL)
	{
		height = 0;
		size = 0;
		return true;
	}
	int leftHeight = 0;
	int rightHeight = 0;
	int leftSize = 0;
	int rightSize = 0;
	if (!checkMetadataRecursive(node->left, leftHeight, leftSize))
	{
		return false;
	}
	if (!checkMetadataRecursive(node->right, rightHeight, rightSize))
	{
		return false;
	}
	height = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
	size = 1 + leftSize + rightSize;
	return node->getHeight() == height && node->getSize() == size;
}

bool AVL::validateMetadata()
{
	int height = 0;
	int size = 0;
	return checkMetadataRecursive(root, height, size);
}

// Searching
TreeNode* AVL::searchRecursive(TreeNode* node, int value)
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
TreeNode* AVL::findMinNode(TreeNode* node)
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
TreeNode* AVL::findMaxNode(TreeNode* node)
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

// Height and size
int AVL::getHeight(TreeNode* node)
{
	if (node == NULL)
	{
		return 0;
	}

	return node->getHeight();
}
int AVL::getSize(TreeNode* node)
{
	if (node == NULL)
	{
		return 0;
	}

	return node->getSize();
}
void AVL::updateHeight(TreeNode* node)
{
	if (node == NULL)
	{
		return;
	}

	int leftHeight = getHeight(node->left);
	int rightHeight = getHeight(node->right);

	if (leftHeight > rightHeight)
	{
		node->setHeight(1 + leftHeight);
	}
	else
	{
		node->setHeight(1 + rightHeight);
	}

	node->setSize(1 + getSize(node->left) + getSize(node->right));
}

// Balancing 
int AVL::getBalanceFactor(TreeNode* node)
{
	if (node == NULL)
	{
		return 0;
	}

	return getHeight(node->left) - getHeight(node->right);
}
TreeNode* AVL::rotateLeft(TreeNode* node)
{
	TreeNode* y = node->right;
	TreeNode* x = y->left;

	y->left = node;
	node->right = x;

	updateHeight(node);
	updateHeight(y);

	return y;
}
TreeNode* AVL::rotateRight(TreeNode* node)
{
	TreeNode* y = node->left;
	TreeNode* x = y->right;

	y->right = node;
	node->left = x;

	updateHeight(node);
	updateHeight(y);

	return y;
}
TreeNode* AVL::balanceNode(TreeNode* node)
{
	if (node == NULL)
	{
		return node;
	}
	updateHeight(node);

	int bf = getBalanceFactor(node);
	if (bf > 1 || bf < -1)
	{
		record(GameEvent::BALANCE_ALERT, node->getKey(), bf);
	}

	// LL Case
	if (bf > 1 && getBalanceFactor(node->left) >= 0)
	{
		record(GameEvent::ROTATE, CASE_LL, node->getKey(), currentOperation);
		return rotateRight(node);
	}
	// LR case
	if (bf > 1 && getBalanceFactor(node->left) < 0)
	{
		record(GameEvent::ROTATE, CASE_LR, node->getKey(), currentOperation);
		node->left = rotateLeft(node->left);
		return rotateRight(node);
	}
	// RR Case
	if (bf < -1 && getBalanceFactor(node->right) <= 0)
	{
		record(GameEvent::ROTATE, CASE_RR, node->getKey(), currentOperation);
		return rotateLeft(node);
	}
	// RL Case
	if (bf < -1 && getBalanceFactor(node->right) > 0)
	{
		record(GameEvent::ROTATE, CASE_RL, node->getKey(), currentOperation);
		node->right = rotateRight(node->right);
		return rotateLeft(node);
	}

	return node;
}

// AVL validation
bool AVL::validateAVL(TreeNode* node, long long minValue, long long maxValue, int& height, int& size)
{
	if (node == NULL)
	{
		height = 0;
		size = 0;
		return true;
	}

	if (node->value != node->getKey())
	{
		return false;
	}

	if (node->getKey() <= minValue || node->getKey() >= maxValue)
	{
		return false;
	}

	int leftHeight = 0, rightHeight = 0;
	int leftSize = 0, rightSize = 0;

	if (!validateAVL(node->left, minValue, node->getKey(), leftHeight, leftSize))
	{
		return false;
	}

	if (!validateAVL(node->right, node->getKey(), maxValue, rightHeight, rightSize))
	{
		return false;
	}

	// clculate actual height and size
	height = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
	size = 1 + leftSize + rightSize;

	int bf = leftHeight - rightHeight;

	if (bf < -1 || bf > 1)
	{
		return false;
	}

	// Check stored height
	if (node->getHeight() != height)
	{
		return false;
	}
	if (node->getSize() != size)
	{
		return false;
	}
	return true;
}

// Traversal
void AVL::inorderRecursive(TreeNode* node, int result[], int& index)
{
	if (node == NULL)
	{
		return;
	}

	inorderRecursive(node->left, result, index);

	result[index++] = node->getKey();

	inorderRecursive(node->right, result, index);
}

// Counting nodes
int AVL::countNodesRecursive(TreeNode* node)
{
	if (node == NULL)
	{
		return 0;
	}

	return 1 + countNodesRecursive(node->left) + countNodesRecursive(node->right);
}

// Constructor and destructor
AVL::AVL()
{
	root = NULL;
	nextId = 1;
	recording = true;
	currentOperation = OP_INSERT;
}

AVL::~AVL()
{
	destroyTree(root);
	root = NULL;
}

// Basic operations
TreeNode* AVL::getRoot()
{
	return root;
}

TreeNode* AVL::createNode(int value)
{
	TreeNode* node = new AVLNode(nextId, value);
	nextId++;

	return node;
}

int AVL::countNodes()
{
	return countNodesRecursive(root);
}

// Insertion and deletion
void AVL::insert(int value)
{
	currentOperation = OP_INSERT;
	root = insertRecursive(root, value);
}

void AVL::remove(int value)
{
	currentOperation = OP_DELETE;
	root = deleteRecursive(root, value);
}

// Searching
TreeNode* AVL::search(int value)
{
	return searchRecursive(root, value);
}

bool AVL::contains(int value)
{
	return searchRecursive(root, value) != NULL;
}

// Minimum and maximum
TreeNode* AVL::findMin()
{
	return findMinNode(root);
}

TreeNode* AVL::findMax()
{
	return findMaxNode(root);
}

// AVL properties
int AVL::height()
{
	return getHeight(root);
}
bool AVL::isValidAVL()
{
	int height = 0;
	int size = 0;

	return validateAVL(root, -2147483649LL, 2147483648LL, height, size);
}

// Order statistics
TreeNode* AVL::kthLargest(int k)
{
	if (k <= 0 || k > getSize(root))
	{
		return NULL;
	}

	TreeNode* current = root;

	while (current != NULL)
	{
		int rightSize = getSize(current->right);

		if (k == rightSize + 1)
		{
			return current;
		}
		else if (k <= rightSize)
		{
			current = current->right;
		}
		else
		{
			k = k - rightSize - 1;
			current = current->left;
		}
	}

	return NULL;
}

// Find the k-th smallest key using the stored left-subtree sizes.
TreeNode* AVL::kth(int k)
{
	if (k <= 0 || k > getSize(root))
	{
		return NULL;
	}

	TreeNode* current = root;
	while (current != NULL)
	{
		int leftSize = getSize(current->left);
		if (k == leftSize + 1)
		{
			return current;
		}
		else if (k <= leftSize)
		{
			current = current->left;
		}
		else
		{
			k = k - leftSize - 1;
			current = current->right;
		}
	}

	return NULL;
}

// Count all keys less than or equal to the given key.
int AVL::rank(int key)
{
	int count = 0;
	TreeNode* current = root;
	while (current != NULL)
	{
		if (key < current->getKey())
		{
			current = current->left;
		}
		else
		{
			count += getSize(current->left) + 1;
			current = current->right;
		}
	}

	return count;
}

int AVL::countInRange(int lo, int hi)
{
	if (lo > hi)
	{
		return 0;
	}

	// Handle the smallest integer without overflowing lo - 1.
	if (lo == (-2147483647 - 1))
	{
		return rank(hi);
	}

	return rank(hi) - rank(lo - 1);
}

// Traversal
void AVL::inorder(int result[], int& size)
{
	size = 0;
	inorderRecursive(root, result, size);
}


void AVL::clear()
{
	destroyTree(root);
	root = NULL;
	nextId = 1;
}

// Adds an event to the log, unless recording is turned off (benchmarks)
void AVL::record(int type, int a, int b, int c)
{
	if (recording)
	{
		log.add(type, a, b, c);
	}
}

void AVL::setRecording(bool on)
{
	recording = on;
}

bool AVL::isRecording() const
{
	return recording;
}

const EventLog& AVL::getLog() const
{
	return log;
}

void AVL::clearLog()
{
	log.clear();
}