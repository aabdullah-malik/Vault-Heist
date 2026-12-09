#pragma once

#include "LevelLoader.h"
#include "BinaryTree.h"
#include "BST.h"
#include "AVL.h"
#include "MaxHeap.h"

#include <string>
using namespace std;

class LevelManager
{
private:
	LevelLoader loader;
	LevelData currentLevel;

	BinaryTree binaryTree;
	BST bst;
	AVL avl;
	MaxHeap heap;

	bool levelLoaded;

public:
	LevelManager();

	bool loadLevel(const string& filePath);

	const LevelData& getLevel() const;

	BinaryTree* getBinaryTree();
	BST* getBST();
	AVL* getAVL();
	MaxHeap* getMaxHeap();

	bool isLevelLoaded() const;
};