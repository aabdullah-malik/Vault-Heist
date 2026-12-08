#include "BinaryTree.h"

// Memory management
void BinaryTree::destroyTree(TreeNode* node)
{
	if (node == NULL)
	{
		return;
	}

	destroyTree(node->left);
	destroyTree(node->right);

	delete node;
}

// Recursive traversals
void BinaryTree::preorderRecursive(TreeNode* node, int result[], int& index)
{
	if (node == NULL)
	{
		return;
	}

	result[index++] = node->id;
	preorderRecursive(node->left, result, index);
	preorderRecursive(node->right, result, index);
}
void BinaryTree::inorderRecursive(TreeNode* node, int result[], int& index)
{
	if (node == NULL)
	{
		return;
	}

	inorderRecursive(node->left, result, index);
	result[index++] = node->id;
	inorderRecursive(node->right, result, index);
}
void BinaryTree::postorderRecursive(TreeNode* node, int result[], int& index)
{
	if (node == NULL)
	{
		return;
	}

	postorderRecursive(node->left, result, index);
	postorderRecursive(node->right, result, index);
	result[index++] = node->id;
}

// Tree properties
int BinaryTree::calculateHeight(TreeNode* node)
{
	if (node == NULL)
	{
		return 0;
	}

	int left = 1 + calculateHeight(node->left);
	int right = 1 + calculateHeight(node->right);

	if (left > right)
	{
		return left;
	}
	else
	{
		return right;
	}
}
int BinaryTree::calculateDiameter(TreeNode* node, int& height)
{
	if (node == nullptr)
	{
		height = 0;
		return 0;
	}

	int leftHeight = 0;
	int rightHeight = 0;

	int leftDiameter = calculateDiameter(node->left, leftHeight);
	int rightDiameter = calculateDiameter(node->right, rightHeight);

	height = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);

	int currentDiameter = leftHeight + rightHeight;

	int largerSubtree = leftDiameter > rightDiameter ? leftDiameter : rightDiameter;
	return currentDiameter > largerSubtree ? currentDiameter : largerSubtree;
}

// Reconstruction

TreeNode* BinaryTree::buildFromPreIn(int preorder[], int inorder[], int inStart, int inEnd, int& preIndex)
{
	if (inStart > inEnd)
	{
		return NULL;
	}

	TreeNode* root = createNode(preorder[preIndex]);
	preIndex++;

	int rootIdx = -1;

	for (int i = inStart; i <= inEnd; i++)
	{
		if (inorder[i] == root->value)
		{
			rootIdx = i;
			break;
		}
	}

	root->left = buildFromPreIn(preorder, inorder, inStart, rootIdx - 1, preIndex);
	root->right = buildFromPreIn(preorder, inorder, rootIdx + 1, inEnd, preIndex);

	return root;
}
TreeNode* BinaryTree::buildFromPostIn(int postorder[], int inorder[], int inStart, int inEnd, int& postIndex)
{
	if (inStart > inEnd)
	{
		return NULL;
	}

	TreeNode* root = createNode(postorder[postIndex]);
	postIndex--;

	int rootIdx = -1;

	for (int i = inStart; i <= inEnd; i++)
	{
		if (inorder[i] == root->value)
		{
			rootIdx = i;
			break;
		}
	}

	root->right = buildFromPostIn(postorder, inorder, rootIdx + 1, inEnd, postIndex);
	root->left = buildFromPostIn(postorder, inorder, inStart, rootIdx - 1, postIndex);

	return root;
}

// LCA and paths
TreeNode* BinaryTree::findLCA(TreeNode* node, int id1, int id2)
{
	if (node == NULL || node->id == id1 || node->id == id2)
	{
		return node;
	}

	TreeNode* leftLCA = findLCA(node->left, id1, id2);
	TreeNode* rightLCA = findLCA(node->right, id1, id2);

	if (leftLCA == NULL && rightLCA == NULL)
	{
		return NULL;
	}
	if (leftLCA != NULL && rightLCA != NULL)
	{
		return node;
	}
	if (leftLCA != NULL)
	{
		return leftLCA;
	}
	else
	{
		return rightLCA;
	}

}
bool BinaryTree::findPath(TreeNode* node, int id, int path[], int& length)
{
	if (node == NULL)
	{
		return false;
	}

	path[length] = node->id;
	length++;

	if (node->id == id)
	{
		return true;
	}

	if (findPath(node->left, id, path, length))
	{
		return true;
	}
	if (findPath(node->right, id, path, length))
	{
		return true;
	}

	length--;
	return false;
}

// Mirror and comparison
void BinaryTree::mirrorRecursive(TreeNode* node)
{
	if (node == NULL)
	{
		return;
	}

	TreeNode* temp = node->left;
	node->left = node->right;
	node->right = temp;

	mirrorRecursive(node->left);
	mirrorRecursive(node->right);
}
bool BinaryTree::compareTrees(TreeNode* first, TreeNode* second)
{
	if (first == NULL && second == NULL)
	{
		return true;
	}

	if (first == NULL || second == NULL)
	{
		return false;
	}

	if (first->value != second->value)
	{
		return false;
	}

	bool left = compareTrees(first->left, second->left);
	bool right = compareTrees(first->right, second->right);

	return left && right;
}
bool BinaryTree::checkSymmetric(TreeNode* left, TreeNode* right)
{
	if (left == NULL && right == NULL)
	{
		return true;
	}

	if (left == NULL || right == NULL)
	{
		return false;
	}

	if (left->value != right->value)
	{
		return false;
	}

	bool check1 = checkSymmetric(left->left, right->right);
	bool check2 = checkSymmetric(left->right, right->left);

	return check1 && check2;
}

// counting nodes
int BinaryTree::countNodesRecursive(TreeNode* node)
{
	if (node == NULL)
	{
		return 0;
	}

	return 1 + countNodesRecursive(node->left) + countNodesRecursive(node->right);
}

// Constructor and destructor
BinaryTree::BinaryTree()
{
	root = nullptr;
	nextId = 1;
}
BinaryTree::~BinaryTree()
{
	destroyTree(root);
	root = NULL;
}

// Basic operations
TreeNode* BinaryTree::getRoot()
{
	return root;
}
TreeNode* BinaryTree::createNode(int value)
{
	TreeNode* node = new TreeNode(nextId, value);
	nextId++;

	return node;
}
int BinaryTree::countNodes()
{
	return countNodesRecursive(root);
}

// Recursive traversals
void BinaryTree::preorder(int result[], int& size)
{
	size = 0;
	preorderRecursive(root, result, size);
}
void BinaryTree::inorder(int result[], int& size)
{
	size = 0;
	inorderRecursive(root, result, size);
}
void BinaryTree::postorder(int result[], int& size)
{
	size = 0;
	postorderRecursive(root, result, size);
}

// Iterative traversals
void BinaryTree::preorderIterative(int result[], int& size)
{
	size = 0;
	if (root == NULL)
	{
		return;
	}

	TreeNode* stack[100];
	int top = -1;

	stack[++top] = root;

	while (top != -1)
	{
		TreeNode* temp = stack[top];
		top--;

		result[size++] = temp->id;

		if (temp->right != NULL)  // pushing right first because stack processes in LIFO order and we need to have left before right
		{
			stack[++top] = temp->right;
		}
		if (temp->left != NULL)
		{
			stack[++top] = temp->left;
		}
	}
}
void BinaryTree::inorderIterative(int result[], int& size)
{
	size = 0;
	if (root == NULL)
	{
		return;
	}

	TreeNode* stack[100];
	int top = -1;

	TreeNode* curr = root;

	while (curr != NULL || top != -1)
	{
		if (curr != NULL)
		{
			stack[++top] = curr;
			curr = curr->left;
		}
		else
		{
			curr = stack[top];
			top--;
			result[size++] = curr->id;
			curr = curr->right;
		}
	}
}
void BinaryTree::postorderIterative(int result[], int& size)
{
	size = 0;
	if (root == NULL)
	{
		return;
	}

	TreeNode* stack1[100];  // used for root->right->left
	int top1 = -1;
	TreeNode* stack2[100];  // reverses first into left->right->root
	int top2 = -1;
	
	stack1[++top1] = root;

	while (top1 != -1)
	{
		TreeNode* temp = stack1[top1];
		top1--;

		stack2[++top2] = temp;

		if (temp->left != NULL)  // pushing right first because stack processes in LIFO order and we need to have left before right
		{
			stack1[++top1] = temp->left;
		}
		if (temp->right != NULL)
		{
			stack1[++top1] = temp->right;
		}
	}

	while (top2 != -1)
	{
		result[size++] = stack2[top2--]->id;
	}
}
void BinaryTree::levelOrder(int result[], int& size)
{
	size = 0;

	if (root == NULL)
	{
		return;
	}

	TreeNode* queue[100];
	int front = 0;
	int rear = 0;

	queue[rear++] = root;

	while (front < rear)
	{
		TreeNode* current = queue[front++];

		result[size++] = current->id;

		if (current->left != NULL)
		{
			queue[rear++] = current->left;
		}

		if (current->right != NULL)
		{
			queue[rear++] = current->right;
		}
	}
}

// Reconstruction
void BinaryTree::buildFromPreorderInorder(int preorder[], int inorder[], int size)
{
	destroyTree(root);
	nextId = 1;
	root = NULL;

	int preIdx = 0;
	root = buildFromPreIn(preorder, inorder, 0, size - 1, preIdx);
}
void BinaryTree::buildFromPostorderInorder(int postorder[], int inorder[], int size)
{
	destroyTree(root);
	nextId = 1;
	root = NULL;

	int postIdx = size - 1;
	root = buildFromPostIn(postorder, inorder, 0, size - 1, postIdx);
}

// Tree properties
int BinaryTree::height()
{
	return calculateHeight(root);
}
int BinaryTree::diameter()
{
	int h = 0;
	return calculateDiameter(root, h);
}

// LCA and paths
TreeNode* BinaryTree::lca(int id1, int id2)
{
	return findLCA(root, id1, id2);
}
bool BinaryTree::pathTo(int id, int path[], int& length)
{
	length = 0;
	return findPath(root, id, path, length);
}
int BinaryTree::pathLength(int id1, int id2)
{
	TreeNode* LCA = lca(id1, id2);

	if (LCA == NULL)
	{
		return -1;
	}

	int len1 = 0;
	int path1[100];

	int len2 = 0;
	int path2[100];

	bool found1 = findPath(LCA, id1, path1, len1);
	bool found2 = findPath(LCA, id2, path2, len2);

	if (!found1 || !found2)
	{
		return -1;
	}

	return len1 + len2 - 2;
}

// Mirror and comparison
void BinaryTree::mirror()
{
	mirrorRecursive(root);
}
bool BinaryTree::isSameTree(BinaryTree& other)
{
	return compareTrees(root, other.root);
}
bool BinaryTree::isSymmetric()
{
	if (root == NULL)
	{
		return true;
	}
	return checkSymmetric(root->left, root->right);
}


// Build Binary Tree from level-order values
void BinaryTree::buildFromLevelOrder(const int values[], const bool isNull[], int count)
{
	destroyTree(root);
	root = NULL;
	nextId = 1;

	// Empty tree
	if (count <= 0 || count > 100 || isNull[0])
	{
		return;
	}

	// create the root
	root = createNode(values[0]);

	// queue to store parents whose children need to be created
	TreeNode* queue[100];
	int front = 0;
	int rear = 0;

	queue[rear++] = root;

	// Index of the next value in the JSON array
	int index = 1;

	while (front < rear && index < count)
	{
		TreeNode* current = queue[front++];

		// Left child
		if (index < count)
		{
			if (!isNull[index])
			{
				current->left = createNode(values[index]);
				queue[rear++] = current->left;
			}

			index++;
		}

		// Right child
		if (index < count)
		{
			if (!isNull[index])
			{
				current->right = createNode(values[index]);
				queue[rear++] = current->right;
			}

			index++;
		}
	}
}

bool BinaryTree::insertLevelOrder(int value)
{
	if (findValue(value) != NULL)
	{
		return false;
	}

	TreeNode* node = createNode(value);

	if (root == NULL)
	{
		root = node;
		return true;
	}

	TreeNode* queue[100];
	int front = 0;
	int rear = 0;

	queue[rear++] = root;

	while (front < rear)
	{
		TreeNode* current = queue[front++];

		if (current->left == NULL)
		{
			current->left = node;
			return true;
		}
		queue[rear++] = current->left;

		if (current->right == NULL)
		{
			current->right = node;
			return true;
		}
		queue[rear++] = current->right;
	}

	return true;
}

// Copies the deepest rightmost value into the target node, then deletes the deepest node
bool BinaryTree::removeValue(int value)
{
	TreeNode* target = findValue(value);

	if (target == NULL)
	{
		return false;
	}

	// Only one node: the tree becomes empty
	if (root->left == NULL && root->right == NULL)
	{
		delete root;
		root = NULL;
		return true;
	}

	// Walk the whole tree in level order; the last node seen is the deepest rightmost one
	TreeNode* queue[100];
	int front = 0;
	int rear = 0;
	TreeNode* deepest = NULL;
	TreeNode* deepestParent = NULL;

	queue[rear++] = root;

	while (front < rear)
	{
		TreeNode* current = queue[front++];

		if (current->left != NULL)
		{
			deepest = current->left;
			deepestParent = current;
			queue[rear++] = current->left;
		}

		if (current->right != NULL)
		{
			deepest = current->right;
			deepestParent = current;
			queue[rear++] = current->right;
		}
	}

	target->value = deepest->value;

	// Unlink the deepest node from its parent and free it
	if (deepestParent->right == deepest)
	{
		deepestParent->right = NULL;
	}
	else
	{
		deepestParent->left = NULL;
	}

	delete deepest;
	return true;
}

// Level-order search for a value; NULL if it is not in the tree
TreeNode* BinaryTree::findValue(int value)
{
	if (root == NULL)
	{
		return NULL;
	}

	TreeNode* queue[100];
	int front = 0;
	int rear = 0;

	queue[rear++] = root;

	while (front < rear)
	{
		TreeNode* current = queue[front++];

		if (current->value == value)
		{
			return current;
		}

		if (current->left != NULL)
		{
			queue[rear++] = current->left;
		}

		if (current->right != NULL)
		{
			queue[rear++] = current->right;
		}
	}

	return NULL;
}