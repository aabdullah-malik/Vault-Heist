#include "AVLLevelGenerator.h"

void AVLLevelGenerator::addOperation(LevelData& level, const char* type, int key)
{
	if (level.operationCount < 100)
	{
		LevelData::Operation& op = level.operations[level.operationCount++];
		op.type = type;
		op.key = key;
		op.caseName = "";
		op.expectedRotation = "";
	}
}

// Find how many nodes a kth-largest search visits
int AVLLevelGenerator::pathLength(TreeNode* node, int k)
{
	int visits = 0;
	while (node != NULL)
	{
		visits++;
		int rightSize = node->right == NULL ? 0 : node->right->getSize();
		if (k == rightSize + 1)
		{
			break;
		}
		if (k <= rightSize)
		{
			node = node->right;
		}
		else
		{
			k -= rightSize + 1;
			node = node->left;
		}
	}
	return visits;
}

bool AVLLevelGenerator::generate(LevelData& level)
{
	if (level.act != 3 || !level.generated)
	{
		return true;
	}

	if (level.nodeCount < 3 || level.nodeCount > 80 || level.scenarioCount < 1 || level.scenarioCount > 20 || level.minKey < 1 || level.maxKey <= level.minKey || level.maxKey - level.minKey < 100)
	{
		return false;
	}

	SeededRandom random((unsigned int)level.seed);
	level.valueCount = 0;
	level.operationCount = 0;
	level.expectedValue = 0;

	if (level.challenge == "AVL_BALANCE_FACTORS")
	{
		int count = level.nodeCount;
		if (count < 5)
		{
			return false;
		}

		// Generate distinct keys from the configured range.
		int keys[100];
		int span = level.maxKey - level.minKey + 1;
		for (int i = 0; i < count; i++)
		{
			int low = level.minKey + (int)((long long)i * span / count);
			int high = level.minKey + (int)((long long)(i + 1) * span / count) - 1;
			keys[i] = random.between(low, high);
		}

		bool found = false;
		int selected[3] = { 0, 0, 0 };

		// Try different insertion orders
		// The generator searches for one that supports all three required deletion cases
		for (int attempt = 0; attempt < 1000 && !found; attempt++)
		{
			for (int i = 0; i < count; i++)
			{
				level.initialValues[i] = keys[i];
			}
			random.shuffle(level.initialValues, count);

			AVL tree;
			tree.setRecording(false);
			for (int i = 0; i < count; i++)
			{
				tree.insert(level.initialValues[i]);
			}

			// First deletion: a leaf in the actual generated AVL tree.
			for (int i = 0; i < count && !found; i++)
			{
				TreeNode* node = tree.search(keys[i]);
				if (node == NULL || node->left != NULL || node->right != NULL)
				{
					continue;
				}

				AVL afterLeaf;
				afterLeaf.setRecording(false);
				for (int j = 0; j < count; j++)
				{
					afterLeaf.insert(level.initialValues[j]);
				}
				afterLeaf.remove(keys[i]);  // it rebuilds the AVL and deletes the selected leaf

				// Second deletion: a node with exactly one child AFTER the first deletion.
				for (int j = 0; j < count && !found; j++)
				{
					TreeNode* one = afterLeaf.search(keys[j]);
					if (one == NULL ||
						(one->left == NULL && one->right == NULL) ||
						(one->left != NULL && one->right != NULL))
					{
						continue;
					}

					AVL afterTwo;
					afterTwo.setRecording(false);
					for (int k = 0; k < count; k++)
					{
						afterTwo.insert(level.initialValues[k]);
					}
					afterTwo.remove(keys[i]);
					afterTwo.remove(keys[j]);

					// Third deletion: a node with two children AFTER both deletions.
					int candidates[100];
					int candidateCount = 0;
					for (int k = 0; k < count; k++)
					{
						TreeNode* two = afterTwo.search(keys[k]);
						if (two != NULL && two->left != NULL && two->right != NULL)
						{
							candidates[candidateCount++] = keys[k];
						}
					}
					if (candidateCount > 0)
					{
						selected[0] = keys[i];  // Leaf
						selected[1] = keys[j];  // One child after deleting leaf
						selected[2] = candidates[random.between(0, candidateCount - 1)];  // Two child
						found = true;
					}
				}
			}
		}
		if (!found)
		{
			return false;
		}

		level.valueCount = count;
		addOperation(level, "DELETE", selected[0]);
		addOperation(level, "DELETE", selected[1]);
		addOperation(level, "DELETE", selected[2]);
	}

	else if (level.challenge == "AVL_SINGLE_ROTATIONS" || level.challenge == "AVL_DOUBLE_ROTATIONS")
	{
		// LL and RR rotations for AVL_SINGLE_ROTATIONS
		// LR and RL rotations for AVL_DOUBLE_ROTATIONS
		// Each rotation orientation must occur at least twice
		int count = level.scenarioCount;
		if (count < 4)
		{
			return false;
		}

		int gap = random.between(5, 10);
		int center = random.between(level.minKey + 5 * gap, level.maxKey - 5 * gap);
		int leftPivot = center - 2 * gap;
		int rightPivot = center + 2 * gap;

		level.initialValues[level.valueCount++] = center;
		level.initialValues[level.valueCount++] = leftPivot;
		level.initialValues[level.valueCount++] = rightPivot;

		bool doubleCase = level.challenge == "AVL_DOUBLE_ROTATIONS";
		// Build distinct (extra, delta) pairs, then shuffle them using the seed.
		// For double rotations: pivot < last < child (mirrored on the left).
		// For single rotations: pivot < child < last (mirrored on the left).
		int extras[100];
		int deltas[100];
		int pairCount = 0;
		for (int extra = 2; extra <= gap; extra++)
		{
			int maxDelta = doubleCase ? extra - 1 : gap;
			for (int delta = 1; delta <= maxDelta; delta++)
			{
				extras[pairCount] = extra;
				deltas[pairCount++] = delta;
			}
		}
		for (int i = pairCount - 1; i > 0; i--)
		{
			int j = random.between(0, i);

			int temp = extras[i];
			extras[i] = extras[j];
			extras[j] = temp;

			temp = deltas[i];
			deltas[i] = deltas[j];
			deltas[j] = temp;
		}

		// Generate each rotation scenario
		int leftCount = 0;
		int rightCount = 0;
		for (int i = 0; i < count; i++)
		{
			if (i > 0)
			{
				addOperation(level, "RESET_TO_INITIAL", 0);
			}

			bool leftSide = i % 2 == 0;
			int index = leftSide ? leftCount : rightCount;
			if (index >= pairCount)
			{
				return false;
			}

			int childDistance = 2 * gap + extras[index];
			int lastDistance = doubleCase ? 2 * gap + deltas[index] : childDistance + deltas[index];
			int child = leftSide ? center - childDistance : center + childDistance;
			int last = leftSide ? center - lastDistance : center + lastDistance;

			AVL trial;
			trial.insert(center);
			trial.insert(leftPivot);
			trial.insert(rightPivot);
			if (!trial.insertWithoutBalance(child) || !trial.insertWithoutBalance(last))
			{
				return false;
			}
			TreeNode* root = trial.getRoot();
			TreeNode* pivot = leftSide ? root->left : root->right;
			if (pivot == NULL || pivot->getKey() != (leftSide ? leftPivot : rightPivot))
			{
				return false;
			}
			TreeNode* inner = leftSide ? pivot->left : pivot->right;
			if (inner == NULL || inner->getKey() != child)
			{
				return false;
			}
			TreeNode* expectedGrandchild = doubleCase ? (leftSide ? inner->right : inner->left) : (leftSide ? inner->left : inner->right);
			if (expectedGrandchild == NULL || expectedGrandchild->getKey() != last)
			{
				return false;
			}
			addOperation(level, "INSERT", child);
			addOperation(level, "INSERT", last);
			if (leftSide)
			{
				leftCount++;
			}
			else
			{
				rightCount++;
			}
		}
		if (leftCount < 2 || rightCount < 2)
		{
			return false;
		}
	}

	else if (level.challenge == "AVL_PREDICT_INSERT" || level.challenge == "AVL_ORDER_STATISTICS")
	{
		int count = level.nodeCount;
		int values[100];
		int gap = (level.maxKey - level.minKey) / (count + 1);

		if (gap < 1)
		{
			return false;
		}
		for (int i = 0; i < count; i++)
		{
			values[i] = level.minKey + gap * (i + 1);
		}
		random.shuffle(values, count);

		if (level.challenge == "AVL_PREDICT_INSERT")
		{
			int initialCount = count > 4 ? 3 : 1;
			for (int i = 0; i < initialCount; i++)
			{
				level.initialValues[level.valueCount++] = values[i];
			}
			for (int i = initialCount; i < count; i++)
			{
				addOperation(level, "INSERT", values[i]);
			}
		}
		else
		{
			AVL tree;
			for (int i = 0; i < count; i++)
			{
				level.initialValues[level.valueCount++] = values[i];
				tree.insert(values[i]);
			}
			if (!tree.isValidAVL() || !tree.validateMetadata())
			{
				return false;
			}
			int bestVisits = 0;
			int candidates[100];
			int candidateCount = 0;
			for (int k = 1; k <= count; k++)
			{
				int visits = pathLength(tree.getRoot(), k);
				if (visits > bestVisits)
				{
					bestVisits = visits;
					candidateCount = 0;
				}
				if (visits == bestVisits)
				{
					candidates[candidateCount++] = k;
				}
			}
			level.k = candidates[random.between(0, candidateCount - 1)];
			level.expectedValue = tree.kthLargest(level.k)->getKey();
		}
	}
	else
	{
		return false;
	}
	return level.valueCount > 0 && (level.challenge == "AVL_ORDER_STATISTICS" || level.operationCount > 0);
}

