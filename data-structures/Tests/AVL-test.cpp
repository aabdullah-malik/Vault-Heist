#include "AVL.h"
#include <iostream>
#include <climits>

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

	void check(bool condition, const char* description)
	{
		if (condition)
		{
			passed++;
			cout << "[PASS] " << description << endl;
		}
		else
		{
			failed++;
			cout << "[FAIL] " << description << endl;
		}
	}
};

int maximum(int a, int b)
{
	return a > b ? a : b;
}

// Independently check BST ordering, AVL balance, height and subtree size.
bool inspect(TreeNode* node, long long lower, long long upper, int& height, int& size)
{
	if (node == NULL)
	{
		height = 0;
		size = 0;
		return true;
	}

	int key = node->getKey();
	if (key <= lower || key >= upper || node->value != key)
	{
		return false;
	}

	int leftHeight = 0;
	int rightHeight = 0;
	int leftSize = 0;
	int rightSize = 0;

	if (!inspect(node->left, lower, key, leftHeight, leftSize))
	{
		return false;
	}
	if (!inspect(node->right, key, upper, rightHeight, rightSize))
	{
		return false;
	}

	height = 1 + maximum(leftHeight, rightHeight);
	size = 1 + leftSize + rightSize;

	int balance = leftHeight - rightHeight;
	return balance >= -1 && balance <= 1 &&
		node->getHeight() == height && node->getSize() == size;
}

bool structureValid(AVL& tree)
{
	int height = 0;
	int size = 0;
	bool valid = inspect(tree.getRoot(), (long long)INT_MIN - 1,
		(long long)INT_MAX + 1, height, size);
	return valid && height == tree.height() && size == tree.countNodes();
}

bool matchesInorder(AVL& tree, const int expected[], int expectedSize)
{
	int actual[512];
	int actualSize = 0;
	tree.inorder(actual, actualSize);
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

void testRotations(TestResults& t)
{
	cout << "\n=== FOUR INSERTION ROTATIONS ===\n";
	const int sequences[4][3] =
	{
		{ 30, 20, 10 }, // LL
		{ 10, 20, 30 }, // RR
		{ 30, 10, 20 }, // LR
		{ 10, 30, 20 }  // RL
	};
	const char* names[4] = { "LL", "RR", "LR", "RL" };
	for (int i = 0; i < 4; i++)
	{
		AVL tree;
		for (int j = 0; j < 3; j++)
		{
			tree.insert(sequences[i][j]);
		}
		bool correct = tree.getRoot() != NULL &&
			tree.getRoot()->getKey() == 20 &&
			tree.getRoot()->left != NULL &&
			tree.getRoot()->left->getKey() == 10 &&
			tree.getRoot()->right != NULL &&
			tree.getRoot()->right->getKey() == 30 &&
			tree.height() == 2 && structureValid(tree) && tree.isValidAVL();
		t.check(correct, names[i]);
	}
}

void testEmptyAndSingle(TestResults& t)
{
	cout << "\n=== EMPTY / SINGLE NODE ===\n";
	AVL tree;
	t.check(tree.getRoot() == NULL && tree.height() == 0 && tree.countNodes() == 0,
		"Empty tree root, height and count");
	t.check(tree.isValidAVL() && structureValid(tree), "Empty tree valid");
	t.check(tree.findMin() == NULL && tree.findMax() == NULL &&
		tree.search(5) == NULL && !tree.contains(5), "Empty tree queries");
	t.check(tree.kthLargest(0) == NULL && tree.kthLargest(1) == NULL,
		"Empty tree kthLargest invalid ranks");
	tree.remove(5);
	t.check(tree.getRoot() == NULL, "Deleting from empty tree");
	tree.insert(42);
	t.check(tree.height() == 1 && tree.countNodes() == 1 &&
		tree.getRoot()->getSize() == 1 && structureValid(tree), "Single node metadata");
	t.check(tree.kthLargest(1) == tree.getRoot(), "Single node kthLargest(1)");
	tree.insert(42);
	t.check(tree.countNodes() == 1 && structureValid(tree), "Duplicate insertion ignored");
	tree.remove(42);
	t.check(tree.getRoot() == NULL && tree.height() == 0 &&
		tree.isValidAVL(), "Delete last node");
}

void testQueries(TestResults& t)
{
	cout << "\n=== SEARCH / TRAVERSAL / ORDER STATISTICS ===\n";
	AVL tree;
	int values[] = { 50, 30, 70, 20, 40, 60, 80 };
	int expected[] = { 20, 30, 40, 50, 60, 70, 80 };
	for (int i = 0; i < 7; i++)
	{
		tree.insert(values[i]);
	}
	t.check(matchesInorder(tree, expected, 7), "Inorder sorted");
	t.check(tree.countNodes() == 7 && tree.height() == 3 && structureValid(tree),
		"Count, height, size and balance");
	t.check(tree.findMin() != NULL && tree.findMin()->getKey() == 20 &&
		tree.findMax() != NULL && tree.findMax()->getKey() == 80,
		"Minimum and maximum");
	t.check(tree.contains(40) && tree.search(40) != NULL &&
		!tree.contains(41) && tree.search(41) == NULL, "Search present and missing");
	bool ranksCorrect = true;
	for (int k = 1; k <= 7; k++)
	{
		TreeNode* node = tree.kthLargest(k);
		if (node == NULL || node->getKey() != expected[7 - k])
		{
			ranksCorrect = false;
		}
	}
	t.check(ranksCorrect, "All 7 kthLargest ranks");
	t.check(tree.kthLargest(-1) == NULL && tree.kthLargest(0) == NULL &&
		tree.kthLargest(8) == NULL, "Out-of-range kthLargest");
	TreeNode* saved = tree.search(40);
	tree.insert(40);
	t.check(tree.countNodes() == 7 && tree.search(40) == saved &&
		structureValid(tree), "Duplicate does not replace existing node");
}

void testDeletion(TestResults& t)
{
	cout << "\n=== DELETION CASES ===\n";
	{
		AVL tree;
		int values[] = { 40, 20, 60, 10, 30, 50, 70 };
		for (int i = 0; i < 7; i++) tree.insert(values[i]);
		tree.remove(10);
		int expected[] = { 20, 30, 40, 50, 60, 70 };
		t.check(matchesInorder(tree, expected, 6) && structureValid(tree),
			"Delete leaf");
		tree.remove(20);
		int expected2[] = { 30, 40, 50, 60, 70 };
		t.check(matchesInorder(tree, expected2, 5) && structureValid(tree),
			"Delete node with one child");
		tree.remove(40);
		int expected3[] = { 30, 50, 60, 70 };
		t.check(matchesInorder(tree, expected3, 4) && structureValid(tree),
			"Delete node with two children");
		tree.remove(999);
		t.check(matchesInorder(tree, expected3, 4) && structureValid(tree),
			"Delete nonexistent key");
	}
	{
		AVL tree;
		int values[] = { 50, 30, 70, 20, 40, 60, 80 };
		for (int i = 0; i < 7; i++) tree.insert(values[i]);
		TreeNode* originalRoot = tree.getRoot();
		TreeNode* successor = tree.search(60);
		originalRoot->setTreasure(111);
		successor->setTreasure(777);
		int originalId = originalRoot->id;
		tree.remove(50);
		t.check(tree.search(60) == originalRoot && originalRoot->id == originalId &&
			originalRoot->getTreasure() == 777 && structureValid(tree),
			"Two-child deletion copies successor key/treasure, preserves node ID");
	}
	{
		AVL tree;
		int values[] = { 9, 5, 10, 0, 6, 11, -1, 1, 2 };
		for (int i = 0; i < 9; i++) tree.insert(values[i]);
		tree.remove(10);
		t.check(structureValid(tree) && tree.isValidAVL(),
			"Deletion causing AVL rebalancing");
	}
}

void testExtremes(TestResults& t)
{
	cout << "\n=== INTEGER BOUNDARIES ===\n";
	AVL tree;
	tree.insert(INT_MIN);
	tree.insert(0);
	tree.insert(INT_MAX);
	t.check(structureValid(tree) && tree.isValidAVL(),
		"INT_MIN and INT_MAX BST bounds");
	t.check(tree.kthLargest(1) != NULL &&
		tree.kthLargest(1)->getKey() == INT_MAX &&
		tree.kthLargest(3)->getKey() == INT_MIN,
		"Extreme values kthLargest");
	tree.remove(INT_MIN);
	tree.remove(INT_MAX);
	t.check(structureValid(tree) && tree.countNodes() == 1,
		"Delete extreme values");
}

// Fixed-size reference model: keys 0..199. No STL containers needed.
void testStress(TestResults& t)
{
	cout << "\n=== DETERMINISTIC STRESS TEST ===\n";
	AVL tree;
	bool present[200] = { false };
	unsigned int seed = 123456789u;
	bool allCorrect = true;

	for (int step = 0; step < 2000; step++)
	{
		seed = seed * 1664525u + 1013904223u;
		int key = (seed >> 8) % 200;
		seed = seed * 1664525u + 1013904223u;
		bool inserting = ((seed >> 8) % 2) == 0;
		if (inserting)
		{
			tree.insert(key);
			present[key] = true;
		}
		else
		{
			tree.remove(key);
			present[key] = false;
		}

		int expected[200];
		int count = 0;
		for (int i = 0; i < 200; i++)
		{
			if (present[i]) expected[count++] = i;
		}
		if (!structureValid(tree) || !tree.isValidAVL() ||
			!matchesInorder(tree, expected, count) || tree.countNodes() != count)
		{
			cout << "  First failure at operation " << step + 1 <<
				" (key=" << key << ")" << endl;
			allCorrect = false;
			break;
		}
		for (int k = 1; k <= count; k++)
		{
			TreeNode* found = tree.kthLargest(k);
			if (found == NULL || found->getKey() != expected[count - k])
			{
				cout << "  kthLargest failure at operation " << step + 1 <<
					", k=" << k << endl;
				allCorrect = false;
				break;
			}
		}
		if (!allCorrect) break;
	}
	t.check(allCorrect, "2000 mixed inserts/deletes, independent AVL validation and all ranks");
}

// Copies the ROTATE events of the log into cases[] / pivots[] / ops[]; returns how many there were
int collectRotations(AVL& tree, int cases[], int pivots[], int ops[])
{
	int count = 0;
	const EventLog& log = tree.getLog();
	for (int i = 0; i < log.size(); i++)
	{
		const GameEvent& event = log.get(i);
		if (event.type == GameEvent::ROTATE && count < 10)
		{
			cases[count] = event.a;
			pivots[count] = event.b;
			ops[count] = event.c;
			count++;
		}
	}
	return count;
}

// Inserts three keys; true if exactly one ROTATE (expected case, pivot, insert) was recorded
bool insertGivesRotation(int first, int second, int third, int expectedCase, int expectedPivot)
{
	AVL tree;
	tree.insert(first);
	tree.insert(second);
	bool validBefore = tree.isValidAVL();
	tree.clearLog();
	tree.insert(third);
	int cases[10], pivots[10], ops[10];
	int count = collectRotations(tree, cases, pivots, ops);
	return validBefore && tree.isValidAVL() && count == 1 && cases[0] == expectedCase &&
		pivots[0] == expectedPivot && ops[0] == AVL::OP_INSERT;
}

void testRotationEvents(TestResults& t)
{
	cout << "\n=== ROTATION EVENTS ===\n";
	t.check(insertGivesRotation(30, 20, 10, AVL::CASE_LL, 30), "Insert 30,20,10 records ROTATE LL at 30");
	t.check(insertGivesRotation(10, 20, 30, AVL::CASE_RR, 10), "Insert 10,20,30 records ROTATE RR at 10");
	t.check(insertGivesRotation(30, 10, 20, AVL::CASE_LR, 30), "Insert 30,10,20 records ROTATE LR at 30");
	t.check(insertGivesRotation(10, 30, 20, AVL::CASE_RL, 10), "Insert 10,30,20 records ROTATE RL at 10");

	{
		AVL tree;
		tree.insert(30);
		tree.insert(20);
		tree.insert(10);
		const EventLog& log = tree.getLog();
		bool alertFirst = log.size() == 2 && log.get(0).type == GameEvent::BALANCE_ALERT &&
			log.get(0).a == 30 && log.get(0).b == 2 && log.get(1).type == GameEvent::ROTATE;
		t.check(alertFirst, "BALANCE_ALERT (key 30, balance 2) comes before the ROTATE");
		t.check(log.size() == 2 && log.get(1).describe() == "ROTATE LL at 30", "describe() gives \"ROTATE LL at 30\"");
	}

	{
		AVL tree;
		int keys[] = { 20, 10, 30 };
		bool valid = true;
		for (int i = 0; i < 3; i++)
		{
			tree.insert(keys[i]);
			valid = valid && tree.isValidAVL();
		}
		t.check(tree.getLog().size() == 0 && valid, "Insert 20,10,30 records no ROTATE");
	}

	{
		// 20 / 10 30 / 5: deleting 30 leaves 20 with balance +2 -> LL at 20
		AVL tree;
		int keys[] = { 20, 10, 30, 5 };
		bool valid = true;
		for (int i = 0; i < 4; i++)
		{
			tree.insert(keys[i]);
			valid = valid && tree.isValidAVL();
		}
		tree.clearLog();
		tree.remove(30);
		int cases[10], pivots[10], ops[10];
		int count = collectRotations(tree, cases, pivots, ops);
		t.check(valid && tree.isValidAVL() && count == 1 && cases[0] == AVL::CASE_LL && pivots[0] == 20 &&
			ops[0] == AVL::OP_DELETE, "Delete 30 records ROTATE LL at 20 with c = 2 (delete)");
	}

	{
		// Deleting 28 needs two rotations: LL at 34, then RR at 37 higher up
		AVL tree;
		int keys[] = { 46, 48, 37, 28, 27, 34, 83, 25, 82, 61, 38, 90 };
		bool valid = true;
		for (int i = 0; i < 12; i++)
		{
			tree.insert(keys[i]);
			valid = valid && tree.isValidAVL();
		}
		tree.clearLog();
		tree.remove(28);
		int cases[10], pivots[10], ops[10];
		int count = collectRotations(tree, cases, pivots, ops);
		t.check(valid && tree.isValidAVL() && count == 2, "Delete 28 records two ROTATE events");
		t.check(count == 2 && cases[0] == AVL::CASE_LL && pivots[0] == 34 &&
			cases[1] == AVL::CASE_RR && pivots[1] == 37 &&
			ops[0] == AVL::OP_DELETE && ops[1] == AVL::OP_DELETE,
			"Two rotations in order: LL at 34, then RR at 37, both c = 2");
	}

	{
		AVL tree;
		tree.setRecording(false);
		int keys[] = { 30, 20, 10, 5, 1, 40, 50 };
		bool valid = true;
		for (int i = 0; i < 7; i++)
		{
			tree.insert(keys[i]);
			valid = valid && tree.isValidAVL();
		}
		tree.remove(30);
		valid = valid && tree.isValidAVL();
		t.check(!tree.isRecording() && tree.getLog().size() == 0 && valid, "Recording off records nothing");
		tree.setRecording(true);
		t.check(tree.isRecording(), "Recording can be turned back on");
	}
}

int main()
{
	TestResults t;
	cout << "========== AVL TEST SUITE ==========\n";
	testRotations(t);
	testEmptyAndSingle(t);
	testQueries(t);
	testDeletion(t);
	testExtremes(t);
	testStress(t);
	testRotationEvents(t);
	cout << "\n========== RESULTS ==========\n";
	cout << "Passed: " << t.passed << "\nFailed: " << t.failed << endl;
	return t.failed == 0 ? 0 : 1;
}