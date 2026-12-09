#pragma once
#include "LevelData.h"
#include "SeededRandom.h"
#include "AVL.h"

class AVLLevelGenerator
{
private:
	static void addOperation(LevelData& level, const char* type, int key);
	static int pathLength(TreeNode* node, int k);
public:
	static bool generate(LevelData& level);
};
