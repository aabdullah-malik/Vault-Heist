#include "BinaryTree.h"
#include <iostream>
using namespace std;

// Counts results without global variables (same pattern as MaxHeap-test)
class TestResults
{
public:
	int passed;
	int failed;

	TestResults()
	{
		passed = 0;
		failed = 0;
	}

	void check(bool condition, const char* name)
	{
		if (condition)
		{
			cout << "[PASS] " << name << endl;
			passed++;
		}
		else
		{
			cout << "[FAIL] " << name << endl;
			failed++;
		}
	}
};

bool equalArrays(int actual[], int expected[], int actualSize, int expectedSize)
{
	if (actualSize != expectedSize)
	{
		return false;
	}
	for (int i = 0; i < expectedSize; i++)
	{
		if (actual[i] != expected[i])
		{
			return false;
		}
	}
	return true;
}

void testEmptyTree(TestResults& t)
{
	BinaryTree tree;
	int result[100];
	int size = -1;
	t.check(tree.getRoot() == NULL, "Empty: root is NULL");
	t.check(tree.countNodes() == 0, "Empty: node count is 0");
	t.check(tree.height() == 0, "Empty: height is 0");
	t.check(tree.diameter() == 0, "Empty: diameter is 0");
	tree.preorder(result, size);
	t.check(size == 0, "Empty: preorder is empty");
	tree.inorder(result, size);
	t.check(size == 0, "Empty: inorder is empty");
	tree.postorder(result, size);
	t.check(size == 0, "Empty: postorder is empty");
	tree.preorderIterative(result, size);
	t.check(size == 0, "Empty: iterative preorder is empty");
	tree.inorderIterative(result, size);
	t.check(size == 0, "Empty: iterative inorder is empty");
	tree.postorderIterative(result, size);
	t.check(size == 0, "Empty: iterative postorder is empty");
	tree.levelOrder(result, size);
	t.check(size == 0, "Empty: level order is empty");
	t.check(tree.lca(1, 2) == NULL, "Empty: LCA is NULL");
	t.check(tree.pathLength(1, 2) == -1, "Empty: path length is -1");
	int length = 99;
	t.check(!tree.pathTo(1, result, length) && length == 0, "Empty: missing path resets length");
	t.check(tree.isSymmetric(), "Empty: symmetric");
	tree.mirror();
	t.check(tree.getRoot() == NULL, "Empty: mirror is safe");
}

void testSingleNode(TestResults& t)
{
	BinaryTree tree;
	int preorder[] = { 42 };
	int inorder[] = { 42 };
	tree.buildFromPreorderInorder(preorder, inorder, 1);
	TreeNode* root = tree.getRoot();
	t.check(root != NULL && root->value == 42, "Single: root value");
	if (root == NULL)
	{
		return;
	}
	t.check(root->left == NULL && root->right == NULL, "Single: links are NULL");
	t.check(tree.countNodes() == 1, "Single: node count");
	t.check(tree.height() == 1, "Single: height is 1");
	t.check(tree.diameter() == 0, "Single: diameter is 0 edges");
	int result[100];
	int size = 0;
	int expected[] = { root->id };
	tree.preorder(result, size);
	t.check(equalArrays(result, expected, size, 1), "Single: preorder");
	tree.inorder(result, size);
	t.check(equalArrays(result, expected, size, 1), "Single: inorder");
	tree.postorder(result, size);
	t.check(equalArrays(result, expected, size, 1), "Single: postorder");
	tree.levelOrder(result, size);
	t.check(equalArrays(result, expected, size, 1), "Single: level order");
	t.check(tree.lca(root->id, root->id) == root, "Single: LCA with same ID");
	t.check(tree.pathLength(root->id, root->id) == 0, "Single: same-node path length");
	t.check(tree.isSymmetric(), "Single: symmetric");
}

void testTraversalsAndProperties(TestResults& t)
{
	//       10
	//      /  \
	//     20   30
	//    /  \
	//   40   50
	BinaryTree tree;
	int preorder[] = { 10, 20, 40, 50, 30 };
	int inorder[] = { 40, 20, 50, 10, 30 };
	tree.buildFromPreorderInorder(preorder, inorder, 5);
	TreeNode* a = tree.getRoot();
	t.check(a != NULL && a->value == 10, "Pre+In: root is 10");
	if (a == NULL || a->left == NULL || a->right == NULL || a->left->left == NULL || a->left->right == NULL)
	{
		t.check(false, "Pre+In: expected tree shape");
		return;
	}
	TreeNode* b = a->left;
	TreeNode* c = a->right;
	TreeNode* d = b->left;
	TreeNode* e = b->right;
	t.check(b->value == 20 && c->value == 30 && d->value == 40 && e->value == 50, "Pre+In: correct shape and values");
	t.check(a->left == b && a->right == c && b->left == d && b->right == e, "Pre+In: child links correct");
	t.check(a->id != b->id && a->id != c->id && b->id != d->id && d->id != e->id, "Pre+In: IDs assigned");
	t.check(tree.countNodes() == 5, "Tree: count is 5");
	t.check(tree.height() == 3, "Tree: height is 3 nodes");
	t.check(tree.diameter() == 3, "Tree: diameter is 3 edges");
	int preExpected[] = { a->id, b->id, d->id, e->id, c->id };
	int inExpected[] = { d->id, b->id, e->id, a->id, c->id };
	int postExpected[] = { d->id, e->id, b->id, c->id, a->id };
	int levelExpected[] = { a->id, b->id, c->id, d->id, e->id };
	int result[100];
	int size = 0;
	tree.preorder(result, size);
	t.check(equalArrays(result, preExpected, size, 5), "Traversal: recursive preorder");
	tree.inorder(result, size);
	t.check(equalArrays(result, inExpected, size, 5), "Traversal: recursive inorder");
	tree.postorder(result, size);
	t.check(equalArrays(result, postExpected, size, 5), "Traversal: recursive postorder");
	tree.preorderIterative(result, size);
	t.check(equalArrays(result, preExpected, size, 5), "Traversal: iterative preorder");
	tree.inorderIterative(result, size);
	t.check(equalArrays(result, inExpected, size, 5), "Traversal: iterative inorder");
	tree.postorderIterative(result, size);
	t.check(equalArrays(result, postExpected, size, 5), "Traversal: iterative postorder");
	tree.levelOrder(result, size);
	t.check(equalArrays(result, levelExpected, size, 5), "Traversal: level order");
	t.check(tree.lca(d->id, e->id) == b, "LCA: siblings 40 and 50 => 20");
	t.check(tree.lca(d->id, c->id) == a, "LCA: 40 and 30 => 10");
	t.check(tree.lca(b->id, d->id) == b, "LCA: ancestor and descendant");
	t.check(tree.pathLength(d->id, e->id) == 2, "Path length: siblings => 2 edges");
	t.check(tree.pathLength(d->id, c->id) == 3, "Path length: 40 to 30 => 3 edges");
	t.check(tree.pathLength(b->id, d->id) == 1, "Path length: parent to child => 1 edge");
	t.check(tree.pathLength(d->id, d->id) == 0, "Path length: same node => 0");
	t.check(tree.pathLength(d->id, 99999) == -1, "Path length: missing ID => -1");
	int length = 0;
	t.check(tree.pathTo(e->id, result, length) && length == 3 && result[0] == a->id && result[1] == b->id && result[2] == e->id, "Path: root to 50");
	length = 123;
	t.check(!tree.pathTo(99999, result, length) && length == 0, "Path: missing ID resets length");
	t.check(!tree.isSymmetric(), "Tree: asymmetric");
	// Mirroring twice must restore the original structure and traversal.
	tree.mirror();
	t.check(a->left == c && a->right == b && b->left == e && b->right == d, "Mirror: children swapped");
	t.check(a->left == c && a->right == b && b->left == e && b->right == d, "Mirror: child links correct");
	tree.mirror();
	tree.preorder(result, size);
	t.check(equalArrays(result, preExpected, size, 5), "Mirror twice: original preorder restored");
}

void testPostorderReconstruction(TestResults& t)
{
	BinaryTree tree;
	int postorder[] = { 40, 50, 20, 30, 10 };
	int inorder[] = { 40, 20, 50, 10, 30 };
	tree.buildFromPostorderInorder(postorder, inorder, 5);
	TreeNode* a = tree.getRoot();
	bool shape = a != NULL && a->value == 10 && a->left != NULL && a->right != NULL && a->left->left != NULL && a->left->right != NULL;
	t.check(shape, "Post+In: expected shape");
	if (!shape)
	{
		return;
	}
	t.check(a->left->value == 20 && a->right->value == 30 && a->left->left->value == 40 && a->left->right->value == 50, "Post+In: correct values");
	t.check(a->left->left->value == 40 && a->left->right->value == 50, "Post+In: child links correct");
	int expected[] = { a->left->left->id, a->left->right->id, a->left->id, a->right->id, a->id };
	int result[100];
	int size = 0;
	tree.postorder(result, size);
	t.check(equalArrays(result, expected, size, 5), "Post+In: postorder IDs");
	t.check(tree.countNodes() == 5, "Post+In: node count");
	// Reconstructing again must replace rather than append to the previous tree.
	int single[] = { 77 };
	tree.buildFromPreorderInorder(single, single, 1);
	t.check(tree.countNodes() == 1 && tree.getRoot() != NULL && tree.getRoot()->value == 77, "Rebuild: previous tree replaced");
	tree.buildFromPostorderInorder(single, single, 0);
	t.check(tree.getRoot() == NULL && tree.countNodes() == 0, "Rebuild: size 0 produces empty tree");
}

void testComparisonAndSymmetry(TestResults& t)
{
	BinaryTree first;
	BinaryTree second;
	BinaryTree third;
	int pre[] = { 10, 20, 30 };
	int in[] = { 20, 10, 30 };
	first.buildFromPreorderInorder(pre, in, 3);
	second.buildFromPreorderInorder(pre, in, 3);
	t.check(first.isSameTree(second), "Comparison: identical trees");
	int differentPre[] = { 10, 20, 99 };
	int differentIn[] = { 20, 10, 99 };
	third.buildFromPreorderInorder(differentPre, differentIn, 3);
	t.check(!first.isSameTree(third), "Comparison: different values");
	third.buildFromPreorderInorder(pre, in, 3);
	third.mirror();
	// Mirror of [20,10,30] has left=30, right=20, so it is different.
	t.check(!first.isSameTree(third), "Comparison: different structure/positions");
	BinaryTree empty;
	t.check(!first.isSameTree(empty), "Comparison: nonempty vs empty");
	BinaryTree alsoEmpty;
	t.check(empty.isSameTree(alsoEmpty), "Comparison: two empty trees");
	// Build a symmetric tree with repeated VALUES by attaching children manually.
	BinaryTree symmetric;
	int one[] = { 1 };
	symmetric.buildFromPreorderInorder(one, one, 1);
	TreeNode* root = symmetric.getRoot();
	root->left = symmetric.createNode(2);
	root->right = symmetric.createNode(2);
	root->left->left = symmetric.createNode(3);
	root->right->right = symmetric.createNode(3);
	t.check(symmetric.isSymmetric(), "Symmetry: mirrored values and structure");
	root->right->right->value = 4;
	t.check(!symmetric.isSymmetric(), "Symmetry: mismatched mirror values");
	root->right->right->value = 3;
	delete root->right->right;
	root->right->right = NULL;
	t.check(!symmetric.isSymmetric(), "Symmetry: one missing mirrored child");
}

void testSkewedTree(TestResults& t)
{
	BinaryTree tree;
	int preorder[] = { 1, 2, 3, 4 };
	int inorder[] = { 1, 2, 3, 4 };
	tree.buildFromPreorderInorder(preorder, inorder, 4);
	t.check(tree.countNodes() == 4, "Skewed: count is 4");
	t.check(tree.height() == 4, "Skewed: height is 4");
	t.check(tree.diameter() == 3, "Skewed: diameter is 3");
	TreeNode* a = tree.getRoot();
	bool chain = a != NULL && a->left == NULL && a->right != NULL && a->right->right != NULL && a->right->right->right != NULL;
	t.check(chain, "Skewed: right-only chain");
	if (chain)
	{
		t.check(tree.pathLength(a->id, a->right->right->right->id) == 3, "Skewed: end-to-end distance");
	}
}

// Checks levelOrder() against the expected values (levelOrder gives IDs, so each value is looked up first)
bool levelOrderIs(BinaryTree& tree, int values[], int count)
{
	int expected[100];
	for (int i = 0; i < count; i++)
	{
		TreeNode* node = tree.findValue(values[i]);
		if (node == NULL)
		{
			return false;
		}
		expected[i] = node->id;
	}
	int result[100];
	int size = -1;
	tree.levelOrder(result, size);
	return equalArrays(result, expected, size, count);
}

void testInsertLevelOrder(TestResults& t)
{
	BinaryTree tree;
	int result[100];
	int size = -1;
	t.check(tree.insertLevelOrder(10), "Insert: into empty tree");
	int one[] = { 10 };
	t.check(tree.getRoot() != NULL && tree.getRoot()->value == 10 && levelOrderIs(tree, one, 1), "Insert: root is 10");
	t.check(tree.insertLevelOrder(20) && tree.insertLevelOrder(30), "Insert: fill level 2");
	int two[] = { 10, 20, 30 };
	t.check(levelOrderIs(tree, two, 3), "Insert: level order 10 20 30");
	t.check(tree.getRoot()->left->value == 20 && tree.getRoot()->right->value == 30, "Insert: left slot first, then right");
	tree.insertLevelOrder(40);
	tree.insertLevelOrder(50);
	tree.insertLevelOrder(60);
	tree.insertLevelOrder(70);
	int three[] = { 10, 20, 30, 40, 50, 60, 70 };
	t.check(levelOrderIs(tree, three, 7), "Insert: level 3 filled left to right");
	t.check(tree.height() == 3 && tree.countNodes() == 7, "Insert: full tree of height 3");
	t.check(tree.getRoot()->right->left->value == 60, "Insert: 60 is left child of 30");
	t.check(!tree.insertLevelOrder(40), "Insert: duplicate rejected");
	t.check(tree.countNodes() == 7 && levelOrderIs(tree, three, 7), "Insert: duplicate leaves tree unchanged");
	tree.insertLevelOrder(80);
	int four[] = { 10, 20, 30, 40, 50, 60, 70, 80 };
	t.check(levelOrderIs(tree, four, 8) && tree.getRoot()->left->left->left->value == 80, "Insert: next level starts under 40");
	tree.levelOrder(result, size);
	t.check(size == 8, "Insert: level order has 8 entries");
}

void testRemoveValue(TestResults& t)
{
	BinaryTree tree;
	int values[] = { 10, 20, 30, 40, 50, 60 };
	for (int i = 0; i < 6; i++)
	{
		tree.insertLevelOrder(values[i]);
	}
	//        10
	//      /    \
	//     20     30
	//    /  \    /
	//   40  50  60
	t.check(tree.removeValue(60), "Delete: leaf 60 (the deepest node)");
	int a[] = { 10, 20, 30, 40, 50 };
	t.check(levelOrderIs(tree, a, 5) && tree.getRoot()->right->left == NULL, "Delete: 60 gone, 30 has no child");
	t.check(tree.removeValue(20), "Delete: inner node 20");
	int b[] = { 10, 50, 30, 40 };
	t.check(levelOrderIs(tree, b, 4), "Delete: 50 moved into 20's place");
	t.check(tree.getRoot()->left->right == NULL && tree.findValue(20) == NULL, "Delete: deepest node unlinked");
	t.check(tree.removeValue(10), "Delete: root 10");
	int c[] = { 40, 50, 30 };
	t.check(levelOrderIs(tree, c, 3) && tree.getRoot()->value == 40, "Delete: 40 moved into the root");
	t.check(!tree.removeValue(99), "Delete: missing value returns false");
	t.check(levelOrderIs(tree, c, 3) && tree.countNodes() == 3, "Delete: missing value leaves tree unchanged");
	tree.removeValue(50);
	tree.removeValue(30);
	int d[] = { 40 };
	t.check(levelOrderIs(tree, d, 1), "Delete: down to one node");
	t.check(tree.removeValue(40), "Delete: the only node");
	int result[100];
	int size = -1;
	tree.levelOrder(result, size);
	t.check(tree.getRoot() == NULL && size == 0 && tree.countNodes() == 0, "Delete: tree is empty");
	t.check(!tree.removeValue(40), "Delete: from empty tree returns false");
	t.check(tree.insertLevelOrder(5) && tree.getRoot()->value == 5, "Delete: tree reusable after emptying");
}

void testFindValue(TestResults& t)
{
	BinaryTree tree;
	t.check(tree.findValue(1) == NULL, "Search: empty tree");
	int values[] = { 7, 3, 9, 1 };
	for (int i = 0; i < 4; i++)
	{
		tree.insertLevelOrder(values[i]);
	}
	TreeNode* found = tree.findValue(1);
	t.check(found != NULL && found->value == 1 && tree.getRoot()->left->left == found, "Search: found deepest value");
	t.check(tree.findValue(7) == tree.getRoot(), "Search: found root");
	t.check(tree.findValue(42) == NULL, "Search: not found");
	t.check(levelOrderIs(tree, values, 4), "Search: tree unchanged");
}

int main()
{
	TestResults t;
	cout << "========== BinaryTree Tests ==========\n";
	testEmptyTree(t);
	testSingleNode(t);
	testTraversalsAndProperties(t);
	testPostorderReconstruction(t);
	testComparisonAndSymmetry(t);
	testSkewedTree(t);
	testInsertLevelOrder(t);
	testRemoveValue(t);
	testFindValue(t);
	cout << "\n========== Summary ==========\n";
	cout << "Passed: " << t.passed << "\nFailed: " << t.failed << "\n";
	return t.failed == 0 ? 0 : 1;
}