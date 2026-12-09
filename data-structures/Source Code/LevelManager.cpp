#include "LevelManager.h"
#include "AVLLevelGenerator.h"
#include "BinaryLevelGenerator.h"
#include "BSTLevelGenerator.h"
#include "HeapLevelGenerator.h"
#include <iostream>
using namespace std;

LevelManager::LevelManager()
{
	levelLoaded = false;
}

bool LevelManager::loadLevel(const string& filePath)
{
	LevelData temp;

	// Read the JSON file
	if (!loader.loadLevel(filePath, temp))
	{
		cout << "LevelManager: JSON load/validation failed: " << filePath << std::endl;
		return false;
	}

	if (temp.act == 3 && !AVLLevelGenerator::generate(temp))
	{
		cout << "LevelManager: Act 3 generation failed: " << filePath << std::endl;
		return false;
	}


	if (temp.act == 1 && !BinaryLevelGenerator::generate(temp))
	{
		cout << "Act 1 generation failed" << std::endl;
		return false;
	}
	if (temp.act == 2 && !BSTLevelGenerator::generate(temp))
	{
		cout << "Act 2 generation failed" << std::endl;
		return false;
	}
	if (temp.act == 4 && !HeapLevelGenerator::generate(temp))
	{
		cout << "LevelManager: seeded generation failed: " << filePath << std::endl;
		return false;
	}

	// Clear previous data structures
	binaryTree.buildFromLevelOrder(NULL, NULL, 0);
	bst.clear();
	avl.clear();
	heap.clear();

	// Initialize the required data structure
	if (temp.structure == "BINARY_TREE")
	{
		binaryTree.buildFromLevelOrder(temp.initialValues, temp.isNull, temp.valueCount);
	}
	else if (temp.structure == "BST")
	{
		for (int i = 0; i < temp.valueCount; i++)
		{
			bst.insert(temp.initialValues[i]);
		}

		if (!bst.isValidBST())
		{
			return false;
		}
	}
	else if (temp.structure == "AVL")
	{
		for (int i = 0; i < temp.valueCount; i++)
		{
			avl.insert(temp.initialValues[i]);
		}

		if (!avl.isValidAVL() || !avl.validateMetadata())
		{
			cout << "LevelManager: generated AVL failed validation: " << filePath << std::endl;
			return false;
		}
	}
	else if (temp.structure == "MAX_HEAP")
	{
		heap.loadArray(temp.initialValues, temp.valueCount);
	}
	else
	{
		return false;
	}

	// Derived level answers are generated from the loaded data structures
	// JSON contains the puzzle configuration, not its solution
	if (temp.challenge == "RECONSTRUCTION")
	{
		binaryTree.preorder(temp.preorder, temp.preorderCount);
		binaryTree.inorder(temp.inorder, temp.inorderCount);
		binaryTree.postorder(temp.postorder, temp.postorderCount);
		if (temp.preorderCount == 0 || temp.preorderCount != temp.inorderCount || 
			temp.postorderCount != temp.inorderCount)
		{
			return false;
		}
	}
	else if (temp.challenge == "HEIGHT_DIAMETER")
	{
		temp.expectedDiameter = binaryTree.diameter();
	}
	else if (temp.challenge == "LCA_PATH")
	{
		TreeNode* first = binaryTree.findValue(temp.target);
		TreeNode* second = binaryTree.findValue(temp.target2);
		if (first == NULL || second == NULL)
		{
			return false;
		}
		TreeNode* ancestor = binaryTree.lca(first->id, second->id);
		if (ancestor == NULL) return false;
	}
	else if (temp.challenge == "HEAP_EXTRACT")
	{
		// Use a separate heap: computing expected maxima must not mutate the heap that the player will interact with.
		MaxHeap reference;
		reference.setRecording(false);
		reference.buildMaxHeap(temp.initialValues, temp.valueCount);
		if (temp.extractions < 0 || temp.extractions > temp.valueCount ||  // specifies how many maximum values must be removed
			temp.extractions > 100)
		{
			return false;
		}
		temp.expectedExtractedCount = 0;
		for (int i = 0; i < temp.extractions; i++)
		{
			int maximum = 0;
			if (!reference.extractMax(maximum))
			{
				return false;
			}
			temp.expectedExtracted[temp.expectedExtractedCount++] = maximum;
		}
	}

	currentLevel = temp;
	levelLoaded = true;

	return true;
}

const LevelData& LevelManager::getLevel() const
{
	return currentLevel;
}

BinaryTree* LevelManager::getBinaryTree()
{
	if (!levelLoaded || currentLevel.structure != "BINARY_TREE")
	{
		return NULL;
	}

	return &binaryTree;
}

BST* LevelManager::getBST()
{
	if (!levelLoaded || currentLevel.structure != "BST")
	{
		return NULL;
	}

	return &bst;
}

AVL* LevelManager::getAVL()
{
	if (!levelLoaded || currentLevel.structure != "AVL")
	{
		return NULL;
	}

	return &avl;
}

bool LevelManager::isLevelLoaded() const
{
	return levelLoaded;
}
MaxHeap* LevelManager::getMaxHeap()
{
	if (!levelLoaded || currentLevel.structure != "MAX_HEAP")
	{
		return NULL;
	}
	return &heap;
}
