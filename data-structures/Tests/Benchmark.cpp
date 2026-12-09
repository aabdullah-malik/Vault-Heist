// Compile with BST.cpp AVL.cpp MaxHeap.cpp EventLog.cpp and this file.
#include <iostream>
#include <iomanip>
#include <ctime>
#include "BST.h"
#include "AVL.h"
#include "MaxHeap.h"
using namespace std;

class Benchmark
{
private:
	unsigned int seed;
	// Every timed result is added here and printed as "Checksum" at the end of run().
	// Because the value is printed, the optimiser cannot skip the timed work as unused.
	long long sink;

	// Linear congruential generator, so every run uses the same "random" data
	unsigned int randomNumber()
	{
		seed = seed * 1664525 + 1013904223;
		return seed;
	}

	// Fills a with n values: 0 ascending, 1 descending, 2 duplicate-heavy, 3 random permutation
	void fill(int* a, int n, int pattern)
	{
		for (int i = 0; i < n; ++i)
		{
			if (pattern == 0)
			{
				a[i] = i + 1;                       // ascending
			}
			else if (pattern == 1)
			{
				a[i] = n - i;                       // descending
			}
			else if (pattern == 2)
			{
				a[i] = int(randomNumber() % 20);    // duplicates
			}
			else
			{
				a[i] = i + 1;
			}
		}
		if (pattern == 3)
		{
			// random permutation, unique keys
			for (int i = n - 1; i > 0; --i)
			{
				int j = int(randomNumber() % (unsigned int)(i + 1));
				int t = a[i];
				a[i] = a[j];
				a[j] = t;
			}
		}
	}

	// Tree height with leaf = 1, empty = 0
	int height(TreeNode* node)
	{
		if (!node)
		{
			return 0;
		}
		int a = height(node->left);
		int b = height(node->right);
		return (a > b ? a : b) + 1;
	}

	// Searches like a BST and returns how many keys were compared
	int countedSearch(TreeNode* node, int key)
	{
		int comparisons = 0;
		while (node)
		{
			++comparisons;
			int value = node->getKey();
			if (key == value)
			{
				return comparisons;
			}
			if (key < value)
			{
				node = node->left;
			}
			else
			{
				node = node->right;
			}
		}
		return comparisons;
	}

	// k-th smallest key by an inorder scan with an explicit stack
	int kthBST(TreeNode* root, int k)
	{
		// Intentionally O(n) inorder scan (explicit BST baseline).
		TreeNode** stack = new TreeNode*[10001];
		int top = 0;
		int visited = 0;
		int answer = -1;
		TreeNode* node = root;
		while (node || top > 0)
		{
			while (node)
			{
				stack[top++] = node;
				node = node->left;
			}
			node = stack[--top];
			++visited;
			if (visited == k)
			{
				answer = node->getKey();
				break;
			}
			node = node->right;
		}
		delete[] stack;
		return answer;
	}

	// Counts physical rotations in an event log (LR and RL count as two)
	int rotationEvents(const EventLog& log)
	{
		int total = 0;
		for (int i = 0; i < log.size(); ++i)
		{
			if (log.get(i).type == GameEvent::ROTATE)
			{
				// LR/RL each perform two physical rotations.
				int kind = log.get(i).a;
				if (kind == AVL::CASE_LR || kind == AVL::CASE_RL)
				{
					total += 2;
				}
				else
				{
					total += 1;
				}
			}
		}
		return total;
	}

	void sortedLargeCase(int n)
	{
		AVL avl;
		avl.setRecording(false);
		for (int i = 1; i <= n; ++i)
		{
			avl.insert(i);
		}
		cout << "HEIGHT," << n << ",sorted,BST," << n
			<< ",method=theoretical_chain\n";
		cout << "HEIGHT," << n << ",sorted,AVL," << avl.height() << "\n";
		const int queries = 10000;
		long long bstComparisons = 0;
		long long avlComparisons = 0;
		int* keys = new int[queries];
		for (int i = 0; i < queries; ++i)
		{
			keys[i] = 1 + int(randomNumber() % (unsigned int)n);
			bstComparisons += keys[i]; // depth of key in sorted BST chain
		}
		cout << "SEARCH," << n << ",sorted,BST,avg_comparisons="
			<< double(bstComparisons) / queries
			<< ",total_ms=NOT_MEASURED,method=theoretical_chain\n";
		clock_t start = clock();
		for (int i = 0; i < queries; ++i)
		{
			avlComparisons += countedSearch(avl.getRoot(), keys[i]);
		}
		double ms = 1000.0 * double(clock() - start) / CLOCKS_PER_SEC;
		sink += avlComparisons;
		cout << "SEARCH," << n << ",sorted,AVL,avg_comparisons="
			<< double(avlComparisons) / queries << ",total_ms=" << ms << "\n";
		int* ranks = new int[1000];
		for (int i = 0; i < 1000; ++i)
		{
			ranks[i] = 1 + int(randomNumber() % (unsigned int)n);
		}
		start = clock();
		for (int i = 0; i < 1000; ++i)
		{
			TreeNode* node = avl.kthLargest(ranks[i]);
			if (node)
			{
				sink += node->getKey();
			}
		}
		cout << "KTH," << n << ",sorted,AVL,1000_queries_ms="
			<< 1000.0 * double(clock() - start) / CLOCKS_PER_SEC << "\n";
		cout << "KTH," << n
			<< ",sorted,BST_inorder,1000_queries_ms=NOT_MEASURED,method=theoretical_chain\n";
		delete[] ranks;
		delete[] keys;
	}

	// Height, average search comparisons and k-th largest timing for BST vs AVL
	void heightAndSearch(int n, int pattern)
	{
		if (n == 10000 && pattern == 0)
		{
			sortedLargeCase(n);
			return;
		}
		int* data = new int[n];
		fill(data, n, pattern);
		BST bst;
		AVL avl;
		avl.setRecording(false);
		for (int i = 0; i < n; ++i)
		{
			bst.insert(data[i]);
			avl.insert(data[i]);
		}
		cout << "HEIGHT," << n << ',' << (pattern == 0 ? "sorted" : "random")
			<< ",BST," << height(bst.getRoot()) << "\n";
		cout << "HEIGHT," << n << ',' << (pattern == 0 ? "sorted" : "random")
			<< ",AVL," << avl.height() << "\n";
		const int queries = 10000;
		int* keys = new int[queries];
		for (int i = 0; i < queries; ++i)
		{
			keys[i] = data[randomNumber() % (unsigned int)n];
		}
		for (int which = 0; which < 2; ++which)
		{
			TreeNode* root = avl.getRoot();
			if (which == 0)
			{
				root = bst.getRoot();
			}
			long long comparisons = 0;
			clock_t start = clock();
			for (int i = 0; i < queries; ++i)
			{
				comparisons += countedSearch(root, keys[i]);
			}
			double ms = 1000.0 * double(clock() - start) / CLOCKS_PER_SEC;
			sink += comparisons;
			cout << "SEARCH," << n << ',' << (pattern == 0 ? "sorted" : "random")
				<< ',' << (which == 0 ? "BST" : "AVL") << ",avg_comparisons="
				<< double(comparisons) / queries << ",total_ms=" << ms << "\n";
		}
		// Compare kth-largest on AVL with kth-largest by full BST inorder scan.
		// BST inorder yields kth-smallest, so query index is n-k+1.
		int* ranks = new int[1000];
		for (int i = 0; i < 1000; ++i)
		{
			ranks[i] = 1 + int(randomNumber() % (unsigned int)n);
		}
		clock_t start = clock();
		for (int i = 0; i < 1000; ++i)
		{
			TreeNode* node = avl.kthLargest(ranks[i]);
			if (node)
			{
				sink += node->getKey();
			}
		}
		cout << "KTH," << n << ',' << (pattern == 0 ? "sorted" : "random")
			<< ",AVL,1000_queries_ms=" << 1000.0 * double(clock() - start) / CLOCKS_PER_SEC << "\n";
		start = clock();
		for (int i = 0; i < 1000; ++i)
		{
			sink += kthBST(bst.getRoot(), n - ranks[i] + 1);
		}
		cout << "KTH," << n << ',' << (pattern == 0 ? "sorted" : "random")
			<< ",BST_inorder,1000_queries_ms=" << 1000.0 * double(clock() - start) / CLOCKS_PER_SEC << "\n";
		delete[] ranks;
		delete[] keys;
		delete[] data;
	}

	// Average and worst rotations per AVL insert and delete (untimed, recording on)
	void rotations(int n, int pattern)
	{
		int* data = new int[n];
		fill(data, n, pattern);
		AVL avl;
		// Recording is needed only for this separate, UNTIMED rotation-count pass.
		avl.setRecording(true);
		long long insertRot = 0;
		long long deleteRot = 0;
		int maxDelete = 0;
		for (int i = 0; i < n; ++i)
		{
			avl.clearLog();
			avl.insert(data[i]);
			insertRot += rotationEvents(avl.getLog());
		}
		for (int i = 0; i < n; ++i)
		{
			avl.clearLog();
			avl.remove(data[i]);
			int r = rotationEvents(avl.getLog());
			deleteRot += r;
			if (r > maxDelete)
			{
				maxDelete = r;
			}
		}
		cout << "ROTATIONS," << n << ',' << (pattern == 0 ? "sorted" : "random")
			<< ",avg_insert=" << double(insertRot) / n
			<< ",avg_delete=" << double(deleteRot) / n
			<< ",max_delete=" << maxDelete << "\n";
		delete[] data;
	}

	// Build-heap and heap sort: time, comparisons, swaps and a validity flag
	void heapTests(int n, int pattern)
	{
		int* data = new int[n];
		fill(data, n, pattern);
		MaxHeap heap;
		heap.setRecording(false);
		clock_t start = clock();
		heap.buildMaxHeap(data, n);
		double buildMs = 1000.0 * double(clock() - start) / CLOCKS_PER_SEC;
		cout << "HEAP_BUILD," << n << ',' << pattern
			<< ",ms=" << buildMs << ",comparisons=" << heap.getComparisons()
			<< ",swaps=" << heap.getSwaps() << ",valid=" << heap.isMaxHeap() << "\n";
		heap.loadArray(data, n);
		heap.resetStats();
		start = clock();
		heap.heapSort();
		double sortMs = 1000.0 * double(clock() - start) / CLOCKS_PER_SEC;
		cout << "HEAP_SORT," << n << ',' << pattern
			<< ",ms=" << sortMs << ",comparisons=" << heap.getComparisons()
			<< ",swaps=" << heap.getSwaps() << ",sorted=" << heap.isSorted() << "\n";
		delete[] data;
	}

	// Insertion sort on the same data, as an O(n^2) comparison for heap sort
	void insertionSortComparison(int n, int pattern)
	{
		int* a = new int[n];
		fill(a, n, pattern);
		long long comparisons = 0;
		long long moves = 0;
		clock_t start = clock();
		for (int i = 1; i < n; ++i)
		{
			int key = a[i];
			int j = i - 1;
			while (j >= 0)
			{
				++comparisons;
				if (a[j] <= key)
				{
					break;
				}
				a[j + 1] = a[j];
				++moves;
				--j;
			}
			a[j + 1] = key;
		}
		double ms = 1000.0 * double(clock() - start) / CLOCKS_PER_SEC;
		sink += a[n / 2];
		cout << "INSERTION_SORT," << n << ',' << pattern << ",ms=" << ms
			<< ",comparisons=" << comparisons << ",shifts=" << moves
			<< ",auxiliary_space=O(1)" << "\n";
		delete[] a;
	}

public:
	// Fixed seed so every run prints the same counts
	Benchmark() : seed(123456789), sink(0)
	{
	}

	// Runs every experiment for n = 100, 1000 and 10000
	void run()
	{
		cout << fixed << setprecision(4);
		cout << "Patterns: 0=ascending, 1=descending, 2=duplicate-heavy, 3=random-permutation\n";
		cout << "Timings: CPU milliseconds via clock(); short timings may be near zero.\n";
		cout << "Event recording OFF for all timed experiments; ON only for untimed rotations.\n";
		cout << "10,000 sorted BST: exact theoretical height/comparisons; timings NOT_MEASURED to preserve recursive BST.cpp.\n";
		int sizes[3] = { 100, 1000, 10000 };
		for (int i = 0; i < 3; ++i)
		{
			int n = sizes[i];
			heightAndSearch(n, 0);
			heightAndSearch(n, 3);
			rotations(n, 0);
			rotations(n, 3);
			for (int p = 0; p < 4; ++p)
			{
				heapTests(n, p);
				insertionSortComparison(n, p);
			}
		}
		cout << "Checksum: " << sink << "\n";
		cout << "Benchmark completed. Check sorted/valid flags above.\n";
	}
};

int main()
{
	Benchmark benchmark;
	benchmark.run();
	return 0;
}
