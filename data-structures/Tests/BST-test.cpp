#include "BST.h"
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

bool equalArrays(const int actual[], const int expected[], int actualSize, int expectedSize)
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

bool uniqueIds(TreeNode* node, bool seen[], int capacity)
{
	if (node == NULL)
	{
		return true;
	}
	if (node->id <= 0 || node->id >= capacity || seen[node->id])
	{
		return false;
	}
	seen[node->id] = true;
	return uniqueIds(node->left, seen, capacity) &&
		uniqueIds(node->right, seen, capacity);
}

void checkInorder(TestResults& t, BST& tree, const int expected[], int expectedSize, const char* name)
{
	int actual[256];
	int size = -1;
	tree.inorder(actual, size);
	t.check(equalArrays(actual, expected, size, expectedSize), name);
}

void fillStandard(BST& tree)
{
	int values[] = { 50, 30, 70, 20, 40, 60, 80, 35, 45, 65 };
	for (int i = 0; i < 10; i++)
	{
		tree.insert(values[i]);
	}
}

void testEmpty(TestResults& t)
{
	cout << "\n=== Empty tree ===\n";
	BST tree;
	t.check(tree.getRoot() == NULL, "Empty: root NULL");
	t.check(tree.countNodes() == 0, "Empty: count 0");
	t.check(tree.search(10) == NULL, "Empty: search NULL");
	t.check(!tree.contains(10), "Empty: contains false");
	t.check(tree.findMin() == NULL, "Empty: min NULL");
	t.check(tree.findMax() == NULL, "Empty: max NULL");
	t.check(tree.successor(10) == NULL, "Empty: successor NULL");
	t.check(tree.predecessor(10) == NULL, "Empty: predecessor NULL");
	t.check(tree.isValidBST(), "Empty: valid BST");
	int expected[] = { 0 };
	checkInorder(t, tree, expected, 0, "Empty: inorder empty");
	tree.remove(10);
	t.check(tree.getRoot() == NULL && tree.countNodes() == 0, "Empty: remove missing safe");
}

void testInsertionAndSearch(TestResults& t)
{
	cout << "\n=== Insertion and search ===\n";
	BST tree;
	fillStandard(tree);
	t.check(tree.countNodes() == 10, "Insert: count 10");
	t.check(tree.getRoot() != NULL && tree.getRoot()->value == 50, "Insert: root 50");
	t.check(tree.getRoot() != NULL && tree.getRoot()->getKey() == 50, "Insert: root key correct");
	t.check(tree.isValidBST(), "Insert: valid BST");
	int expected[] = { 20, 30, 35, 40, 45, 50, 60, 65, 70, 80 };
	checkInorder(t, tree, expected, 10, "Insert: inorder sorted values");
	t.check(tree.search(35) != NULL && tree.search(35)->value == 35, "Search: existing deep node");
	t.check(tree.search(50) == tree.getRoot(), "Search: root");
	t.check(tree.search(999) == NULL, "Search: absent large value");
	t.check(tree.search(-999) == NULL, "Search: absent small value");
	t.check(tree.contains(65), "Contains: present");
	t.check(!tree.contains(66), "Contains: absent");
	t.check(tree.findMin() != NULL && tree.findMin()->value == 20, "Min: leftmost");
	t.check(tree.findMax() != NULL && tree.findMax()->value == 80, "Max: rightmost");
	bool seen[256] = { false };
	t.check(uniqueIds(tree.getRoot(), seen, 256), "IDs: unique and positive");
	TreeNode* old = tree.search(40);
	int oldId = old->id;
	tree.insert(40);
	tree.insert(50);
	t.check(tree.countNodes() == 10, "Duplicates: count unchanged");
	t.check(tree.search(40) == old && tree.search(40)->id == oldId, "Duplicates: original node retained");
}

void testSuccessorPredecessor(TestResults& t)
{
	cout << "\n=== Successor and predecessor ===\n";
	BST tree;
	fillStandard(tree);
	t.check(tree.successor(30) != NULL && tree.successor(30)->value == 35, "Successor: minimum of right subtree");
	t.check(tree.successor(45) != NULL && tree.successor(45)->value == 50, "Successor: climb multiple ancestors");
	t.check(tree.successor(65) != NULL && tree.successor(65)->value == 70, "Successor: climb from right child");
	t.check(tree.successor(20) != NULL && tree.successor(20)->value == 30, "Successor: immediate ancestor");
	t.check(tree.successor(50) != NULL && tree.successor(50)->value == 60, "Successor: root with right subtree");
	t.check(tree.successor(80) == NULL, "Successor: maximum has none");
	t.check(tree.successor(999) == NULL, "Successor: missing value NULL");
	t.check(tree.predecessor(70) != NULL && tree.predecessor(70)->value == 65, "Predecessor: maximum of left subtree");
	t.check(tree.predecessor(35) != NULL && tree.predecessor(35)->value == 30, "Predecessor: climb from left child");
	t.check(tree.predecessor(60) != NULL && tree.predecessor(60)->value == 50, "Predecessor: climb multiple ancestors");
	t.check(tree.predecessor(80) != NULL && tree.predecessor(80)->value == 70, "Predecessor: immediate ancestor");
	t.check(tree.predecessor(50) != NULL && tree.predecessor(50)->value == 45, "Predecessor: root with left subtree");
	t.check(tree.predecessor(20) == NULL, "Predecessor: minimum has none");
	t.check(tree.predecessor(999) == NULL, "Predecessor: missing value NULL");
}

void testDeletion(TestResults& t)
{
	cout << "\n=== Deletion cases ===\n";
	BST tree;
	fillStandard(tree);
	tree.remove(999);
	t.check(tree.countNodes() == 10 && tree.isValidBST(), "Delete: missing value unchanged");
	tree.remove(35);
	t.check(!tree.contains(35) && tree.countNodes() == 9, "Delete: leaf");
	t.check(tree.isValidBST(), "Delete leaf: BST valid");
	tree.remove(40);
	t.check(!tree.contains(40) && tree.countNodes() == 8, "Delete: one right child");
	t.check(tree.search(30)->right != NULL && tree.search(30)->right->value == 45, "Delete right child: promoted");
	t.check(tree.isValidBST(), "Delete right child: BST valid");
	tree.remove(70);
	t.check(!tree.contains(70) && tree.countNodes() == 7, "Delete: two children");
	t.check(tree.isValidBST(), "Delete two children: BST valid");
	int expected[] = { 20, 30, 45, 50, 60, 65, 80 };
	checkInorder(t, tree, expected, 7, "Delete: correct inorder after three cases");
	tree.remove(50);
	t.check(!tree.contains(50) && tree.countNodes() == 6, "Delete: root with two children");
	t.check(tree.getRoot() != NULL && tree.getRoot()->value == 60, "Delete root: successor value replaces root");
	t.check(tree.isValidBST(), "Delete root: BST valid");
	tree.remove(20);
	tree.remove(30);
	tree.remove(45);
	tree.remove(60);
	tree.remove(65);
	tree.remove(80);
	t.check(tree.getRoot() == NULL && tree.countNodes() == 0, "Delete: remove all nodes");
	t.check(tree.isValidBST(), "Delete: empty result valid");
}

void testRootAndOneChild(TestResults& t)
{
	cout << "\n=== Root and single-child cases ===\n";
	{
		BST tree;
		tree.insert(10);
		tree.remove(10);
		t.check(tree.getRoot() == NULL && tree.countNodes() == 0, "Root: delete only node");
		tree.insert(20);
		t.check(tree.getRoot() != NULL && tree.getRoot()->value == 20, "Root: insert after emptying");
	}
	{
		BST tree;
		tree.insert(10);
		tree.insert(5);
		tree.remove(10);
		t.check(tree.getRoot() != NULL && tree.getRoot()->value == 5, "Root: promote left child");
		t.check(tree.getRoot() != NULL && tree.getRoot()->left == NULL && tree.getRoot()->right == NULL, "Root: promoted left child has no children");
	}
	{
		BST tree;
		tree.insert(10);
		tree.insert(15);
		tree.remove(10);
		t.check(tree.getRoot() != NULL && tree.getRoot()->value == 15, "Root: promote right child");
		t.check(tree.getRoot() != NULL && tree.getRoot()->left == NULL && tree.getRoot()->right == NULL, "Root: promoted right child has no children");
	}
	{
		BST tree;
		tree.insert(20);
		tree.insert(10);
		tree.insert(5);
		tree.remove(10);
		t.check(tree.getRoot()->left != NULL && tree.getRoot()->left->value == 5, "Nonroot: promote left child");
		t.check(tree.isValidBST(), "Nonroot: left promotion keeps BST valid");
	}
	{
		BST tree;
		tree.insert(20);
		tree.insert(10);
		tree.insert(15);
		tree.remove(10);
		t.check(tree.getRoot()->left != NULL && tree.getRoot()->left->value == 15, "Nonroot: promote right child");
		t.check(tree.isValidBST(), "Nonroot: right promotion keeps BST valid");
	}
}

void testSpecialCases(TestResults& t)
{
	cout << "\n=== Special cases ===\n";
	{
		BST tree;
		tree.insert(2147483647);
		tree.insert(-2147483647 - 1);
		tree.insert(0);
		t.check(tree.isValidBST(), "Boundary: INT_MIN and INT_MAX accepted");
		t.check(tree.findMin()->value == (-2147483647 - 1), "Boundary: minimum");
		t.check(tree.findMax()->value == 2147483647, "Boundary: maximum");
		int expected[] = { -2147483647 - 1, 0, 2147483647 };
		checkInorder(t, tree, expected, 3, "Boundary: inorder");
	}
	{
		BST tree;
		for (int i = 1; i <= 40; i++)
		{
			tree.insert(i);
		}
		t.check(tree.countNodes() == 40 && tree.isValidBST(), "Skewed right: insert 40");
		t.check(tree.successor(20)->value == 21, "Skewed right: successor");
		t.check(tree.predecessor(20)->value == 19, "Skewed right: predecessor");
		for (int i = 1; i <= 40; i++)
		{
			tree.remove(i);
		}
		t.check(tree.getRoot() == NULL, "Skewed right: delete all");
	}
	{
		BST tree;
		for (int i = 40; i >= 1; i--)
		{
			tree.insert(i);
		}
		t.check(tree.countNodes() == 40 && tree.isValidBST(), "Skewed left: insert 40");
		for (int i = 40; i >= 1; i--)
		{
			tree.remove(i);
		}
		t.check(tree.getRoot() == NULL, "Skewed left: delete all");
	}
}

void testValidationAndIdentity(TestResults& t)
{
	cout << "\n=== Validation and identity ===\n";
	BST tree;
	fillStandard(tree);
	TreeNode* originalRoot = tree.getRoot();
	int originalId = originalRoot->id;
	tree.remove(50);
	t.check(tree.getRoot() == originalRoot, "Identity: two-child deletion preserves root address");
	t.check(tree.getRoot()->id == originalId, "Identity: two-child deletion preserves root ID");
	t.check(tree.getRoot()->value == 60, "Identity: successor value copied");
	t.check(tree.isValidBST(), "Identity: BST valid after successor deletion");
	bool seen[256] = { false };
	t.check(uniqueIds(tree.getRoot(), seen, 256), "Identity: surviving node IDs unique");
	TreeNode* root = tree.getRoot();
	int saved = root->left->value;
	root->left->value = 1000;
	t.check(!tree.isValidBST(), "Validation: detects wrong value in left subtree");
	root->left->value = saved;
	t.check(tree.isValidBST(), "Validation: valid again after restore");
	TreeNode* deep = tree.search(35);
	if (deep != NULL)
	{
		int old = deep->value;
		deep->value = 1000;
		t.check(!tree.isValidBST(), "Validation: detects deep ancestor-bound violation");
		deep->value = old;
		t.check(tree.isValidBST(), "Validation: deep value restored");
	}
	else
	{
		t.check(false, "Validation: deep node exists");
	}
}

int main()
{
	TestResults t;
	testEmpty(t);
	testInsertionAndSearch(t);
	testSuccessorPredecessor(t);
	testDeletion(t);
	testRootAndOneChild(t);
	testSpecialCases(t);
	testValidationAndIdentity(t);
	cout << "\n================================\n";
	cout << "PASSED: " << t.passed << endl;
	cout << "FAILED: " << t.failed << endl;
	cout << "TOTAL:  " << t.passed + t.failed << endl;
	cout << "================================\n";
	return t.failed == 0 ? 0 : 1;
}