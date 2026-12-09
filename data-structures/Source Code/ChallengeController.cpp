#include "ChallengeController.h"
#include <cmath>

ChallengeController::ChallengeController()
{
	traversalChoice = 0;
	reconstructionPostorder = false;
	// means preorder + inorder reconstruction is the default
	resetChallenge();
}

// Clear all progress and temporary state before a new challenge.
void ChallengeController::resetChallenge()
{
	sequenceSize = currentIndex = mistakes = alarm = nodeCount = 0;
	optimalSteps = 0;
	heapPlayerSteps = 0;
	scorePenalties = 0;
	playerSteps = 0;
	active = completed = false;
	mode = 0;
	currentBST = NULL;
	currentAVL = NULL;
	currentHeap = NULL;
	heapLevel = NULL;
	heapStage = 0;
	heapBuildIndex = -1;
	heapLastExtracted = -1;
	heapAwaitingRepair = false;
	avlOperationIndex = avlOperationCount = avlViolationsRemaining = 0;
	avlStageReady = false;
	avlLevel = NULL;
	avlCase = avlPivotId = avlFirstPivotId = avlRotationStep = 0;
	avlSelectedPivotId = -1;
	avlAwaitingCase = avlAwaitingRotation = false;
	avlRank = 0;
	avlRankNode = NULL;
	bstTarget = bstOperations = bstOperationIndex = 0;
	bstKeyCount = bstPathCount = bstPathIndex = bstHeight = 0;
	bstAwaitingHeight = false;
	bstAwaitingDirection = false;
	bstAwaitingCase = false;
	bstAwaitingSuccessor = false;
	bstDeleteCase = 0;
	bstSuccessorId = -1;
	deliveryCount = deliveryIndex = 0;
	expectedDiameter = lcaValue = pathLength = 0;
	for (int i = 0; i < 100; i++)
	{
		expectedSequence[i] = values[i] = 0;
		nodes[i] = NULL;
		done[i] = false;
	}
}
// Count a player action and increase the alarm.
void ChallengeController::recordStep()
{
	playerSteps++;
	alarm++;
}

// Find a node in our stored list using its ID.
int ChallengeController::findIndex(int id) const
{
	for (int i = 0; i < nodeCount; i++)
	{
		if (nodes[i]->id == id)
		{
			return i;
		}
	}
	return -1;
}
// Find subtree height recursively.
int ChallengeController::height(TreeNode* node) const
{
	if (node == NULL)
	{
		return 0;
	}
	int a = height(node->left), b = height(node->right);
	return 1 + (a > b ? a : b);
}
int ChallengeController::countNodes(TreeNode* node)
{
	if (node == NULL)
	{
		return 0;
	}
	return 1 + countNodes(node->left) + countNodes(node->right);
}

// Store tree nodes so clicks can be matched to their IDs.
void ChallengeController::collect(TreeNode* node)
{
	if (node == NULL || nodeCount >= 100)
	{
		return;
	}
	nodes[nodeCount] = node;
	values[nodeCount] = node->value;
	nodeCount++;
	collect(node->left);
	collect(node->right);
}
// Some tasks require both children to be completed first.
bool ChallengeController::childrenDone(TreeNode* node) const
{
	if (node->left != NULL)
	{
		int i = findIndex(node->left->id);
		if (i < 0 || !done[i])
		{
			return false;
		}
	}
	if (node->right != NULL)
	{
		int i = findIndex(node->right->id);
		if (i < 0 || !done[i])
		{
			return false;
		}
	}
	return true;
}
// Set up the correct challenge using the loaded level data.
bool ChallengeController::startChallenge(LevelManager& manager)
{
	resetChallenge();
	if (!manager.isLevelLoaded())
	{
		return false;
	}
	const LevelData& level = manager.getLevel();
	// Set up the heap challenge and its starting stage.
	if (level.structure == "MAX_HEAP")
	{
		currentHeap = manager.getMaxHeap();
		if (currentHeap == NULL || level.valueCount < 2 || level.valueCount > 100)
		{
			return false;
		}
		heapLevel = &level;
		if (level.challenge == "HEAP_BUILD")
		{
			mode = 16;
		}
		else if (level.challenge == "HEAP_REPAIR")
		{
			mode = 17;
		}
		else if (level.challenge == "HEAP_EXTRACT")
		{
			mode = 18;
		}
		else if (level.challenge == "HEAP_SORT_RACE")
		{
			mode = 19;
		}
		else if (level.challenge == "HEAP_SORT_BOSS")
		{
			mode = 20;
		}
		else
		{
			return false;
		}

		if (mode == 17)
		{
			if (level.disturbanceCount < 1)
			{
				return false;
			}
			currentHeap->buildMaxHeap();
			sequenceSize = level.disturbanceCount;
			loadHeapDisturbance();
		}
		else if (mode == 18)
		{
			currentHeap->buildMaxHeap();
			sequenceSize = level.extractions;
			if (sequenceSize < 1 || sequenceSize >= level.valueCount)
			{
				return false;
			}
		}
		else
		{
			sequenceSize = mode == 16 ? 1 : level.valueCount;
		}
		if (mode == 16 || mode == 19)
		{
			heapBuildIndex = level.valueCount / 2 - 1;
			advanceHeapBuild();
		}
		// // Skip the build stage if the heap is already valid and proceed to extraction.
		if (mode == 19 && heapBuildIndex < 0)
		{
			heapStage = 1;
			currentIndex = 1;
		}
		optimalSteps = calculateOptimalSteps(level);
		active = true;
		return true;
	}
	// Rotation, prediction, and rank challenges share this setup.
	if (level.structure == "AVL" && level.challenge != "AVL_BALANCE_FACTORS")
	{
		currentAVL = manager.getAVL();
		if (currentAVL == NULL)
		{
			return false;
		}
		avlLevel = &level;
		collectAVL();
		if (level.challenge == "AVL_SINGLE_ROTATIONS")
		{
			mode = 12;
		}
		else if (level.challenge == "AVL_DOUBLE_ROTATIONS")
		{
			mode = 13;
		}
		else if (level.challenge == "AVL_PREDICT_INSERT")
		{
			mode = 14;
		}
		else if (level.challenge == "AVL_ORDER_STATISTICS")
		{
			mode = 15;
		}
		else
		{
			return false;
		}

		if (mode == 15)
		{
			if (!currentAVL->isValidAVL() || !currentAVL->validateMetadata() || level.k < 1 || level.k > currentAVL->countNodes())
			{
				return false;
			}
			avlRank = level.k;
			avlRankNode = currentAVL->getRoot();
			sequenceSize = 0;
			TreeNode* rankCursor = currentAVL->getRoot();
			int rank = level.k;
			while (rankCursor != NULL)
			{
				sequenceSize++;
				int rightSize = rankCursor->right == NULL ? 0 : rankCursor->right->getSize();
				if (rank == rightSize + 1)
				{
					break;
				}
				if (rank <= rightSize)
				{
					rankCursor = rankCursor->right;
				}
				else
				{
					rank -= rightSize + 1;
					rankCursor = rankCursor->left;
				}
			}
			if (currentAVL->kthLargest(level.k) == NULL ||
				currentAVL->kthLargest(level.k)->getKey() != level.expectedValue)
			{
				return false;
			}
		}
		else
		{
			if (level.operationCount < 1 || level.operationCount > 100)
			{
				return false;
			}
			avlOperationCount = level.operationCount;
			sequenceSize = level.operationCount;
			avlCase = predictAVLCase(level.operations[0].key);
			avlAwaitingCase = mode == 14;
		}
		optimalSteps = calculateOptimalSteps(level);
		active = true;
		return true;
	}
	// Balance-factor levels apply deletions one at a time.
	if (level.structure == "AVL" && level.challenge == "AVL_BALANCE_FACTORS")
	{
		currentAVL = manager.getAVL();
		if (currentAVL == NULL || level.operationCount < 1 || level.operationCount > 100)
		{
			return false;
		}
		mode = 11;
		avlOperationCount = level.operationCount;
		for (int i = 0; i < avlOperationCount; i++)
		{
			if (level.operations[i].type != "DELETE")
			{
				return false;
			}
			avlOperationKeys[i] = level.operations[i].key;
		}
		sequenceSize = avlOperationCount + 1;
		collectAVL();
		optimalSteps = calculateOptimalSteps(level);
		active = true;
		return true;
	}
	// Choose the BST task and prepare its expected answers.
	if (level.structure == "BST")
	{
		currentBST = manager.getBST();
		if (currentBST == NULL)
		{
			return false;
		}
		collectBST();
		if (level.challenge == "BST_SEARCH" || level.challenge == "BST_DEGENERATION")
		{
			mode = level.challenge == "BST_SEARCH" ? 6 : 10;
			bstTarget = level.target;
			if (mode == 10)
			{
				// Reveal the sorted deliveries gradually, rather than starting fully degenerated.
				deliveryCount = level.valueCount;
				for (int i = 0; i < deliveryCount; i++)
				{
					deliveryValues[i] = level.initialValues[i];
				}
				if (deliveryCount < 2)
				{
					return false;
				}
				currentBST->clear();
				currentBST->insert(deliveryValues[0]);
				deliveryIndex = 1;
				collectBST();
				sequenceSize = deliveryCount + 1;
			}
			else
			{
				if (!currentBST->contains(bstTarget) || !buildBSTPath(bstTarget, false))
				{
					return false;
				}
				sequenceSize = bstPathCount;
			}
		}
		else if (level.challenge == "BST_INSERT")
		{
			mode = 7;
			bstTarget = level.target;
			if (currentBST->contains(bstTarget) || !buildBSTPath(bstTarget, true))
			{
				return false;
			}
			sequenceSize = bstPathCount + 1;
		}
		else if (level.challenge == "BST_DELETE")
		{
			mode = 8;
			bstOperations = level.operationCount;
			if (bstOperations < 1)
			{
				return false;
			}
			sequenceSize = bstOperations;
			bstTarget = level.operations[0].key;
		}
		else if (level.challenge == "BST_RANGE")
		{
			mode = 9;
			// Collect only the keys inside the range, skipping branches outside it.
			currentBST->rangeQuery(level.rangeLow, level.rangeHigh, bstKeys, bstKeyCount);
			sequenceSize = bstKeyCount;
		}
		else
		{
			return false;
		}
		if (sequenceSize < 1 || sequenceSize > 100)
		{
			return false;
		}
		optimalSteps = calculateOptimalSteps(level);
		active = true;
		return true;
	}
	if (level.structure != "BINARY_TREE")
	{
		return false;
	}
	BinaryTree* tree = manager.getBinaryTree();
	if (tree == NULL)
	{
		return false;
	}
	// Build the node order the player must follow.
	if (level.challenge == "TRAVERSAL")
	{
		mode = 1;
		if (traversalChoice == 1 || (traversalChoice == 0 && level.traversalType == "PREORDER"))
		{
			tree->preorder(expectedSequence, sequenceSize);
		}
		else if (traversalChoice == 2 || (traversalChoice == 0 && level.traversalType == "INORDER"))
		{
			tree->inorder(expectedSequence, sequenceSize);
		}
		else if (traversalChoice == 3 || (traversalChoice == 0 && level.traversalType == "POSTORDER"))
		{
			tree->postorder(expectedSequence, sequenceSize);
		}
		else if (traversalChoice == 4 || (traversalChoice == 0 && level.traversalType == "LEVEL_ORDER"))
		{
			tree->levelOrder(expectedSequence, sequenceSize);
		}
		else
		{
			return false;
		}
	}
	// Rebuild the tree from the given traversal arrays.
	else if (level.challenge == "RECONSTRUCTION")
	{
		int count = reconstructionPostorder ? level.postorderCount : level.preorderCount;
		if (count == 0 || count != level.inorderCount || count > 100)
		{
			return false;
		}
		int order[100], in[100];
		for (int i = 0; i < count; i++)
		{
			order[i] = reconstructionPostorder ? level.postorder[i] : level.preorder[i];
			in[i] = level.inorder[i];
		}
		if (reconstructionPostorder)
		{
			tree->buildFromPostorderInorder(order, in, count);
		}
		else
		{
			tree->buildFromPreorderInorder(order, in, count);
		}
		mode = 2;
		collect(tree->getRoot());
		sequenceSize = nodeCount;
		if (sequenceSize != count)
		{
			return false;
		}
	}
	// Players calculate node heights before the diameter.
	else if (level.challenge == "HEIGHT_DIAMETER")
	{
		mode = 3;
		collect(tree->getRoot());
		sequenceSize = nodeCount + 1;
		expectedDiameter = tree->diameter();
	}
	// Prepare the common ancestor and the path between targets.
	else if (level.challenge == "LCA_PATH")
	{
		mode = 4;
		collect(tree->getRoot());
		int id1 = -1, id2 = -1;
		for (int i = 0; i < nodeCount; i++)
		{
			if (values[i] == level.target)
			{
				id1 = nodes[i]->id;
			}
			if (values[i] == level.target2)
			{
				id2 = nodes[i]->id;
			}
		}
		if (id1 < 0 || id2 < 0)
		{
			return false;
		}
		TreeNode* ancestor = tree->lca(id1, id2);
		if (ancestor == NULL)
		{
			return false;
		}
		lcaValue = ancestor->value;
		pathLength = tree->pathLength(id1, id2);
		// Click the two targets, then the LCA, then trace the complete path.
		int parents[100];
		for (int i = 0; i < nodeCount; i++)
		{
			parents[i] = -1;
		}
		for (int i = 0; i < nodeCount; i++)
		{
			for (int j = 0; j < nodeCount; j++)
			{
				if (nodes[j]->left == nodes[i] || nodes[j]->right == nodes[i])
				{
					parents[i] = j;
				}
			}
		}
		int a = findIndex(id1), b = findIndex(id2), c = findIndex(ancestor->id);
		if (a < 0 || b < 0 || c < 0)
		{
			return false;
		}
		sequenceSize = 0;
		expectedSequence[sequenceSize++] = id1;
		expectedSequence[sequenceSize++] = id2;
		expectedSequence[sequenceSize++] = ancestor->id;
		int cursor = a;
		while (cursor != c && cursor >= 0)
		{
			expectedSequence[sequenceSize++] = nodes[cursor]->id;
			cursor = parents[cursor];
		}
		expectedSequence[sequenceSize++] = ancestor->id;
		int reverse[100], n = 0;
		cursor = b;
		while (cursor != c && cursor >= 0)
		{
			reverse[n++] = nodes[cursor]->id;
			cursor = parents[cursor];
		}
		for (int i = n - 1; i >= 0; i--)
		{
			expectedSequence[sequenceSize++] = reverse[i];
		}
		if (sequenceSize > 100)
		{
			return false;
		}
	}
	// Inversion works from the leaves upward.
	else if (level.challenge == "INVERT_TREE")
	{
		mode = 5;
		collect(tree->getRoot());

		sequenceSize = 0;

		for (int i = 0; i < nodeCount; i++)
		{
			if (nodes[i]->left == NULL && nodes[i]->right == NULL)
			{
				done[i] = true;
			}
			else
			{
				sequenceSize++;
			}
		}
	}
	else
	{
		return false;
	}
	if (sequenceSize < 1 || sequenceSize > 100)
	{
		return false;
	}
	optimalSteps = calculateOptimalSteps(level);
	active = true;
	return true;
}
// Refresh node references after the AVL tree changes.
void ChallengeController::collectAVL()
{
	nodeCount = 0;
	for (int i = 0; i < 100; i++)
	{
		nodes[i] = NULL;
		done[i] = false;
	}
	collect(currentAVL->getRoot());
}

// Count nodes whose balance factor is outside -1 to 1.
void ChallengeController::refreshAVLViolations()
{
	avlViolationsRemaining = 0;
	for (int i = 0; i < nodeCount; i++)
	{
		int leftHeight = height(nodes[i]->left);
		int rightHeight = height(nodes[i]->right);
		int bf = leftHeight - rightHeight;
		if (bf < -1 || bf > 1)
		{
			avlViolationsRemaining++;
		}
	}
}

bool ChallengeController::isAVLStageReady() const
{
	return mode == 11 && avlStageReady;
}

int ChallengeController::getAVLOperationIndex() const
{
	return avlOperationIndex;
}

int ChallengeController::getAVLOperationCount() const
{
	return avlOperationCount;
}

// Apply the next deletion, then let the player find imbalances.
int ChallengeController::advanceAVLStage()
{
	if (mode != 11 || !active || completed || (avlStageReady && avlViolationsRemaining > 0) || avlOperationIndex >= avlOperationCount)
	{
		return 0;
	}
	int key = avlOperationKeys[avlOperationIndex];
	if (!currentAVL->deleteWithoutBalance(key))
	{
		return 0;
	}
	avlStageReady = false;
	avlOperationIndex++;
	currentIndex++;
	collectAVL();
	refreshAVLViolations();
	avlStageReady = true;
	if (avlOperationIndex == avlOperationCount && avlViolationsRemaining == 0)
	{
		completed = true;
		active = false;
		currentIndex++;
		return 3;
	}
	return 1;
}

// Find the deepest unbalanced node (the first repair pivot after insertion).
int ChallengeController::findAVLCase(TreeNode* node, TreeNode*& pivot) const
{
	if (node == NULL)
	{
		return 0;
	}
	TreeNode* leftPivot = NULL;
	int leftCase = findAVLCase(node->left, leftPivot);
	if (leftCase != 0)
	{
		pivot = leftPivot;
		return leftCase;
	}
	TreeNode* rightPivot = NULL;
	int rightCase = findAVLCase(node->right, rightPivot);
	if (rightCase != 0)
	{
		pivot = rightPivot;
		return rightCase;
	}
	int bf = height(node->left) - height(node->right);
	if (bf > 1)
	{
		pivot = node;
		return height(node->left->left) >= height(node->left->right) ? 1 : 3;
	}
	if (bf < -1)
	{
		pivot = node;
		return height(node->right->right) >= height(node->right->left) ? 2 : 4;
	}
	return 0;
}

// Try an insertion temporarily to see which rotation it needs.
int ChallengeController::predictAVLCase(int value)
{
	if (currentAVL->contains(value))
	{
		return -1;
	}
	currentAVL->insertWithoutBalance(value);
	TreeNode* pivot = NULL;
	int result = findAVLCase(currentAVL->getRoot(), pivot);
	currentAVL->deleteWithoutBalance(value);
	return result;
}

// Finish an AVL operation and prepare the next one.
int ChallengeController::completeAVLStep()
{
	avlOperationIndex++;
	currentIndex++;
	avlAwaitingRotation = false;
	avlAwaitingCase = false;
	avlSelectedPivotId = -1;
	avlRotationStep = 0;
	collectAVL();
	if (!currentAVL->isValidAVL() || !currentAVL->validateMetadata())
	{
		return 0;
	}
	if (avlOperationIndex == avlOperationCount)
	{
		completed = true;
		active = false;
		return 3;
	}
	avlCase = avlLevel->operations[avlOperationIndex].type == "RESET_TO_INITIAL" ? 0 : predictAVLCase(avlLevel->operations[avlOperationIndex].key);
	avlAwaitingCase = mode == 14;
	return 1;
}

// Apply an insertion or reset for the current AVL scenario.
int ChallengeController::advanceAVLOperation()
{
	if (!active || completed || avlAwaitingRotation || avlAwaitingCase || avlOperationIndex >= avlOperationCount)
	{
		return 0;
	}
	const LevelData::Operation& operation = avlLevel->operations[avlOperationIndex];
	if (operation.type == "RESET_TO_INITIAL")
	{
		currentAVL->clear();
		for (int i = 0; i < avlLevel->valueCount; i++)
		{
			currentAVL->insert(avlLevel->initialValues[i]);
		}
		return completeAVLStep();
	}
	if (operation.type != "INSERT" || currentAVL->contains(operation.key))
	{
		return 0;
	}
	avlCase = predictAVLCase(operation.key);
	if (mode == 14)
	{
		return 0;
	}
	if (!currentAVL->insertWithoutBalance(operation.key))
	{
		return 0;
	}
	collectAVL();
	if (avlCase == 0)
	{
		return completeAVLStep();
	}
	TreeNode* pivot = NULL;
	int actualCase = findAVLCase(currentAVL->getRoot(), pivot);
	if (pivot == NULL || actualCase != avlCase)
	{
		return 0;
	}
	avlFirstPivotId = pivot->id;
	avlPivotId = (avlCase == 3) ? pivot->left->id : ((avlCase == 4) ? pivot->right->id : pivot->id);
	avlAwaitingCase = mode == 13;
	avlAwaitingRotation = mode == 12;
	avlRotationStep = 0;
	return 1;
}

int ChallengeController::advanceAVLInsert()
{
	if (mode != 12 && mode != 13)
	{
		return 0;
	}
	return advanceAVLOperation();
}

// Check the rotation case chosen by the player.
int ChallengeController::confirmAVLCase(int chosenCase)
{
	if (!active || (mode != 13 && mode != 14) || !avlAwaitingCase)
	{
		return 0;
	}
	if (chosenCase != avlCase)
	{
		mistakes++;
		alarm += 2;
		scorePenalties += 50;
		return 2;
	}
	avlAwaitingCase = false;
	recordStep();
	if (mode == 14)
	{
		int key = avlLevel->operations[avlOperationIndex].key;
		currentAVL->insert(key);
		if (!currentAVL->isValidAVL() || !currentAVL->validateMetadata())
		{
			return 0;
		}
		return completeAVLStep();
	}
	avlAwaitingRotation = true;
	return 1;
}

// Perform the chosen rotation only if its direction is correct.
int ChallengeController::confirmAVLRotation(bool left)
{
	if (!active || !avlAwaitingRotation || avlSelectedPivotId != avlPivotId)
	{
		return 0;
	}
	bool expectedLeft = (avlCase == 2 || (avlCase == 3 && avlRotationStep == 0) || (avlCase == 4 && avlRotationStep == 1));
	if (left != expectedLeft)
	{
		mistakes++;
		alarm += 2;
		scorePenalties += 50;
		return 2;
	}
	if (!currentAVL->rotateAt(avlPivotId, left) || !currentAVL->validateMetadata())
	{
		return 0;
	}
	avlSelectedPivotId = -1;
	recordStep();
	avlRotationStep++;
	collectAVL();
	if ((avlCase == 3 || avlCase == 4) && avlRotationStep == 1)
	{
		avlPivotId = avlFirstPivotId;
		return 1;
	}
	return completeAVLStep();
}

int ChallengeController::getAVLCase() const
{
	return avlCase;
}
int ChallengeController::getAVLPivotId() const
{
	return avlPivotId;
}
int ChallengeController::getAVLSelectedPivotId() const
{
	return avlSelectedPivotId;
}
int ChallengeController::getAVLCurrentKey() const
{
	if (avlLevel == NULL || avlOperationIndex >= avlOperationCount)
	{
		return -1;
	}
	return avlLevel->operations[avlOperationIndex].key;
}
int ChallengeController::getAVLRotationStep() const
{
	return avlRotationStep;
}
bool ChallengeController::isAVLAwaitingCase() const
{
	return avlAwaitingCase;
}
bool ChallengeController::isAVLAwaitingRotation() const
{
	return avlAwaitingRotation;
}

// Refresh stored BST nodes after insertion or deletion.
void ChallengeController::collectBST()
{
	nodeCount = 0;
	for (int i = 0; i < 100; i++)
	{
		nodes[i] = NULL;
		done[i] = false;
	}
	collect(currentBST->getRoot());
}

// Record the search route to a key or its insertion position.
bool ChallengeController::buildBSTPath(int key, bool includeMissing)
{
	bstPathCount = bstPathIndex = 0;
	TreeNode* node = currentBST->getRoot();
	while (node != NULL && bstPathCount < 100)
	{
		bstPath[bstPathCount++] = node->id;
		if (key == node->value)
		{
			return !includeMissing;
		}
		node = key < node->value ? node->left : node->right;
	}
	return includeMissing && bstPathCount > 0;
}

// Handle a node click according to the active challenge.
int ChallengeController::selectNode(int nodeId)
{
	if (!active || completed)
	{
		return 0;
	}
	if (mode == 11)
	{
		if (!avlStageReady || avlViolationsRemaining == 0)
		{
			return 0;
		}
		int index = findIndex(nodeId);
		if (index < 0 || done[index])
		{
			return 0;
		}
		int bf = height(nodes[index]->left) - height(nodes[index]->right);
		if (bf >= -1 && bf <= 1)
		{
			mistakes++;
			alarm++;
			return 2;
		}
		done[index] = true;
		recordStep();
		avlViolationsRemaining--;
		if (avlViolationsRemaining == 0 && avlOperationIndex == avlOperationCount)
		{
			completed = true;
			active = false;
			currentIndex++;
			return 3;
		}
		return 1;
	}
	if (mode == 12 || mode == 13)
	{
		if (!avlAwaitingRotation)
		{
			return 0;
		}
		if (nodeId != avlPivotId)
		{
			mistakes++;
			alarm++;
			return 2;
		}
		avlSelectedPivotId = nodeId;
		recordStep();
		return 1;
	}
	if (mode == 15)
	{
		if (avlRankNode == NULL)
		{
			return 0;
		}
		if (nodeId != avlRankNode->id || !currentAVL->validateMetadata())
		{
			mistakes++;
			alarm++;
			return 2;
		}
		recordStep();
		currentIndex++;
		int rightSize = avlRankNode->right == NULL ? 0 : avlRankNode->right->getSize();
		if (avlRank == rightSize + 1)
		{
			if (avlRankNode->getKey() != avlLevel->expectedValue)
			{
				mistakes++;
				return 2;
			}
			completed = true;
			active = false;
			return 3;
		}
		if (avlRank <= rightSize)
		{
			avlRankNode = avlRankNode->right;
		}
		else
		{
			avlRank -= rightSize + 1;
			avlRankNode = avlRankNode->left;
		}
		return 1;
	}
	if (mode >= 6 && mode <= 10)
	{
		int index = findIndex(nodeId);
		if (index < 0)
		{
			return 0;
		}
		bool correct = false;
		if (mode == 10 && deliveryIndex < deliveryCount)
		{
			return 0;
		}
		if (mode == 6 || mode == 7 || mode == 10)
		{
			if (bstPathIndex < bstPathCount && nodeId == bstPath[bstPathIndex])
			{
				correct = true;
				bstPathIndex++;
				currentIndex++;
				recordStep();
				if (mode == 7 && bstPathIndex == bstPathCount)
				{
					bstAwaitingDirection = true;
				}
				if (mode == 10 && bstPathIndex == bstPathCount)
				{
					bstAwaitingHeight = true;
				}
			}
		}
		else if (mode == 8)
		{
			correct = nodes[index]->value == bstTarget;
			if (correct && !bstAwaitingCase && !bstAwaitingSuccessor)
			{
				TreeNode* node = nodes[index];
				bstDeleteCase = (node->left != NULL && node->right != NULL) ? 3 :
					(node->left != NULL || node->right != NULL ? 2 : 1);
				bstAwaitingCase = true;
				recordStep();
				return 1;
			}
			if (bstAwaitingCase || bstAwaitingSuccessor)
			{
				return 0;
			}
		}
		else if (mode == 9 && currentIndex < bstKeyCount)
		{
			correct = nodes[index]->value == bstKeys[currentIndex];
			if (correct)
			{
				currentIndex++;
				recordStep();
			}
		}
		if (!correct)
		{
			mistakes++;
			alarm++;
			return 2;
		}
		if (currentIndex == sequenceSize)
		{
			completed = true;
			active = false;
			return 3;
		}
		return 1;
	}
	if (mode == 1 || mode == 4)
	{
		if (nodeId == expectedSequence[currentIndex])
		{
			recordStep();
			currentIndex++;
			if (currentIndex == sequenceSize)
			{
				completed = true;
				active = false;
				return 3;
			}
			return 1;
		}
	}
	else if (mode == 5)
	{
		int i = findIndex(nodeId);
		if (i < 0 || done[i])
		{
			return 0;
		}
		if (childrenDone(nodes[i]))
		{
			TreeNode* temp = nodes[i]->left;
			nodes[i]->left = nodes[i]->right;
			nodes[i]->right = temp;
			done[i] = true;
			recordStep();
			currentIndex++;
			if (currentIndex == sequenceSize)
			{
				completed = true;
				active = false;
				return 3;
			}
			return 1;
		}
	}
	else
	{
		return 0;
	}
	mistakes++;
	alarm++;
	return 2;
}
// Check answers entered for reconstruction, heights, or diameter.
int ChallengeController::submitValue(int nodeId, int value)
{
	if (!active || completed)
	{
		return 0;
	}
	bool correct = false;
	int i = findIndex(nodeId);
	if ((mode == 2 || mode == 3) && i >= 0 && done[i])
	{
		return 0;
	}
	if (mode == 2 && i >= 0 && !done[i])
	{
		// Reconstruction is root-first: a slot can only be filled after its parent.
		bool parentReady = (nodes[i] == nodes[0]);
		for (int j = 0; j < nodeCount; j++)
		{
			if (nodes[j]->left == nodes[i] || nodes[j]->right == nodes[i])
			{
				parentReady = done[j];
			}
		}
		correct = parentReady && values[i] == value;
	}
	else if (mode == 3)
	{
		if (currentIndex == nodeCount && nodeId == -1)
		{
			correct = (value == expectedDiameter);
		}
		else if (i >= 0 && !done[i])
		{
			correct = childrenDone(nodes[i]) && (value == height(nodes[i]));
		}
	}

	else if (mode == 10 && nodeId == -1 && bstAwaitingHeight)
	{
		correct = value == bstHeight;
	}
	else
	{
		return 0;
	}
	if (!correct)
	{
		mistakes++;
		alarm++;
		return 2;
	}
	if (i >= 0 && (mode == 2 || mode == 3))
	{
		done[i] = true;
	}
	recordStep();
	currentIndex++;
	if (currentIndex == sequenceSize)
	{
		completed = true;
		active = false;
		return 3;
	}
	return 1;
}
bool ChallengeController::isCompleted() const
{
	return completed;
}
bool ChallengeController::isActive() const
{
	return active;
}
int ChallengeController::getMode() const
{
	return mode;
}
int ChallengeController::getProgress() const
{
	return currentIndex;
}
int ChallengeController::getTotalSteps() const
{
	return sequenceSize;
}
int ChallengeController::getOptimalSteps() const
{
	return optimalSteps;
}
int ChallengeController::getPlayerSteps() const
{
	return playerSteps;
}
int ChallengeController::getMistakes() const
{
	return mistakes;
}
int ChallengeController::getAlarm() const
{
	return alarm;
}
bool ChallengeController::isNodeDone(int id) const
{
	int i = findIndex(id);
	return i >= 0 && done[i];
}
int ChallengeController::getScorePenalties() const
{
	return scorePenalties;
}

// Find the next node to highlight when giving a hint.
int ChallengeController::getNextExpectedNodeId() const
{
	if (!active)
	{
		return -1;
	}
	if (mode == 6 || mode == 7 || mode == 10)
	{
		return bstPathIndex < bstPathCount ? bstPath[bstPathIndex] : -1;
	}
	if (mode == 8)
	{
		for (int i = 0; i < nodeCount; i++)
		{
			if (nodes[i]->value == bstTarget) return nodes[i]->id;
			{
				return -1;
			}
		}
	}
	if (mode == 9)
	{
		for (int i = 0; i < nodeCount; i++)
		{
			if (nodes[i]->value == bstKeys[currentIndex])
			{
				return nodes[i]->id;
			}
		}
		return -1;
	}
	if (mode == 1 || mode == 4)
	{
		return expectedSequence[currentIndex];
	}
	if (mode == 2)
	{
		for (int i = 0; i < nodeCount; i++)
		{
			if (done[i])
			{
				continue;
			}
			bool ready = i == 0;
			for (int j = 0; j < nodeCount; j++)
			{
				if (nodes[j]->left == nodes[i] || nodes[j]->right == nodes[i])
				{
					ready = done[j];
				}
			}
			if (ready)
			{
				return nodes[i]->id;
			}
		}
	}
	if (mode == 3 || mode == 5)
	{
		for (int i = 0; i < nodeCount; i++)
		{
			if (!done[i] && childrenDone(nodes[i]))
			{
				return nodes[i]->id;
			}
		}
	}
	return -1;
}
// Return the value needed for the current hint.
int ChallengeController::getHintValue() const
{
	if (mode == 10 && bstAwaitingHeight)
	{
		return bstHeight;
	}
	if (mode == 8)
	{
		if (bstAwaitingSuccessor)
		{
			int index = findIndex(bstSuccessorId);
			return index >= 0 ? nodes[index]->value : -1;
		}
		return bstTarget;
	}
	if (mode == 9)
	{
		return bstKeys[currentIndex];
	}
	if (mode == 6 || mode == 7 || mode == 10)
	{
		int i = findIndex(getNextExpectedNodeId());
		return i < 0 ? -1 : values[i];
	}
	if (mode == 4)
	{
		int index = findIndex(getNextExpectedNodeId());
		return index >= 0 ? nodes[index]->value : -1;
	}
	if (mode == 3 && currentIndex == nodeCount)
	{
		return expectedDiameter;
	}
	int i = findIndex(getNextExpectedNodeId());
	if (i < 0)
	{
		return -1;
	}
	return mode == 3 ? height(nodes[i]) : values[i];
}

int ChallengeController::getBSTOperationKey() const
{
	return bstTarget;
}
int ChallengeController::getBSTOperationIndex() const
{
	return bstOperationIndex;
}
int ChallengeController::getBSTOperationCount() const
{
	return bstOperations;
}
bool ChallengeController::isBSTAwaitingHeight() const
{
	return bstAwaitingHeight;
}
void ChallengeController::advanceBSTDelete(const LevelData& level)
{
	if (mode == 8 && bstOperationIndex < bstOperations)
	{
		bstTarget = level.operations[bstOperationIndex].key;
	}
}

bool ChallengeController::isBSTAwaitingDirection() const
{
	return mode == 7 && bstAwaitingDirection;
}

// Check the insertion direction before changing the BST.
int ChallengeController::confirmBSTInsert(bool insertLeft)
{
	if (mode != 7 || !bstAwaitingDirection || bstPathCount == 0)
	{
		return 0;
	}
	int index = findIndex(bstPath[bstPathCount - 1]);
	if (index < 0)
	{
		return 0;
	}
	bool shouldBeLeft = bstTarget < nodes[index]->value;
	if (insertLeft != shouldBeLeft)
	{
		mistakes++;
		alarm++;
		return 2;
	}
	currentBST->insert(bstTarget);
	recordStep();
	collectBST();
	bstAwaitingDirection = false;
	currentIndex++;
	if (currentIndex == sequenceSize)
	{
		completed = true;
		active = false;
		return 3;
	}
	return 1;
}

bool ChallengeController::isBSTAwaitingCase() const
{
	return mode == 8 && bstAwaitingCase;
}
bool ChallengeController::isBSTAwaitingSuccessor() const
{
	return mode == 8 && bstAwaitingSuccessor;
}
int ChallengeController::getBSTDeleteCase() const
{
	return bstDeleteCase;
}
int ChallengeController::getBSTSuccessorId() const
{
	return bstSuccessorId;
}
// Check the deletion case and request a successor if needed.
int ChallengeController::confirmBSTDeleteCase(int chosenCase)
{
	if (mode != 8 || !bstAwaitingCase)
	{
		return 0;
	}
	if (chosenCase != bstDeleteCase)
	{
		mistakes++;
		alarm++;
		return 2;
	}
	bstAwaitingCase = false;
	recordStep();
	if (bstDeleteCase == 3)
	{
		TreeNode* node = currentBST->search(bstTarget);
		TreeNode* successor = node->right;
		while (successor->left != NULL)
		{
			successor = successor->left;
		}
		bstSuccessorId = successor->id;
		bstAwaitingSuccessor = true;
		return 1;
	}
	currentBST->remove(bstTarget);
	collectBST();
	bstOperationIndex++;
	currentIndex++;
	if (currentIndex == sequenceSize)
	{
		completed = true;
		active = false;
		return 3;
	}
	return 1;
}
// Verify the inorder successor before deleting the target.
int ChallengeController::confirmBSTSuccessor(int nodeId)
{
	if (mode != 8 || !bstAwaitingSuccessor)
	{
		return 0;
	}
	if (nodeId != bstSuccessorId)
	{
		mistakes++;
		alarm++;
		return 2;
	}
	bstAwaitingSuccessor = false;
	recordStep();
	currentBST->remove(bstTarget);
	collectBST();
	bstOperationIndex++;
	currentIndex++;
	if (currentIndex == sequenceSize)
	{
		completed = true;
		active = false;
		return 3;
	}
	return 1;
}

bool ChallengeController::isBSTDelivering() const
{
	return mode == 10 && deliveryIndex < deliveryCount;
}
// Add the next delivery to demonstrate BST degeneration.
int ChallengeController::deliverNextBSTKey()
{
	if (!isBSTDelivering())
	{
		return 0;
	}
	int value = deliveryValues[deliveryIndex++];
	if (currentBST->contains(value))
	{
		mistakes++;
		alarm++;
		return 2;
	}
	currentBST->insert(value);
	recordStep();
	collectBST();
	if (deliveryIndex == deliveryCount)
	{
		if (!buildBSTPath(bstTarget, false))
		{
			return 0;
		}
		bstHeight = height(currentBST->getRoot()) - 1;
		sequenceSize = bstPathCount + 1;
		currentIndex = 0;
	}
	return 1;
}
int ChallengeController::getBSTSearchRemaining() const
{
	if (mode != 10 || isBSTDelivering())
	{
		return -1;
	}
	return bstPathCount - bstPathIndex;
}

int ChallengeController::getAlarmLimit() const
{
	// Alarm capacity follows ceil(1.5 * optimal steps) + 2.
	int steps = optimalSteps > 0 ? optimalSteps : 1;
	return std::ceil(1.5 * steps) + 2;
}

// Estimate the reference number of actions for this level.
int ChallengeController::calculateOptimalSteps(const LevelData& level) const
{
	// Tree objectives already have a model-computed sequence/path length.
	if (mode < 16)
	{
		int steps = sequenceSize;
		if (mode == 8)
		{
			steps = 0;
			for (int i = 0; i < level.operationCount; i++)
			{
				// Select target, identify deletion case, and select successor for two-child deletion.
				steps += 2;
				if (level.operations[i].caseName == "TWO_CHILDREN")
				{
					steps++;
				}
			}
		}
		else if (mode == 10)
		{
			// The level first delivers keys, then requires a search and a height answer.
			steps = (deliveryCount - 1) + deliveryCount + 1;
		}
		else if (mode == 12 || mode == 13)
		{
			// The generated rotation scenarios each contain two insertions.
			// The first is automatic; the second requires player repair.
			int scenarios = 0;
			for (int i = 0; i < level.operationCount; i++)
			{
				if (level.operations[i].type == "RESET_TO_INITIAL")
				{
					scenarios++;
				}
			}
			scenarios++;
			// First scenario has no reset.
			// Single: pivot selection + rotation. Double: case + two pivot/rotation pairs.
			steps = scenarios * (mode == 12 ? 2 : 5);
		}
		else if (mode == 11)
		{
			// Deletions are automated; the player must identify violations.
			steps = sequenceSize;
		}
		return steps > 0 ? steps : 1;
	}

	// Run a separate, non-mutating heap solution over a local array.
	// Counts the legal largest-child sift-down swaps and root extractions.
	int n = level.valueCount;
	if (n < 2 || n > 100)
	{
		return 1;
	}
	int a[100];
	for (int i = 0; i < n; i++)
	{
		a[i] = level.initialValues[i];
	}
	int steps = 0;
	if (mode == 17 || mode == 18)
	{
		// These levels start with an automatically constructed heap.
		for (int i = n / 2 - 1; i >= 0; i--)
		{
			int p = i;
			while (2 * p + 1 < n)
			{
				int c = 2 * p + 1;
				if (c + 1 < n && a[c + 1] > a[c])
				{
					c++;
				}
				if (a[p] >= a[c])
				{
					break;
				}
				int t = a[p];
				a[p] = a[c];
				a[c] = t;
				p = c;
			}
		}
	}
	if (mode == 17)
	{
		// Disturbance repairs: model each disturbance and restore heap order.
		for (int d = 0; d < level.disturbanceCount; d++)
		{
			int p = level.disturbances[d].index;
			if (p < 0 || p >= n)
			{
				continue;
			}
			a[p] = level.disturbances[d].value;
			while (p > 0 && a[(p - 1) / 2] < a[p])
			{
				int q = (p - 1) / 2;
				int t = a[p];
				a[p] = a[q];
				a[q] = t;
				p = q;
				steps++;
			}
			while (2 * p + 1 < n)
			{
				int c = 2 * p + 1;
				if (c + 1 < n && a[c + 1] > a[c])
				{
					c++;
				}
				if (a[p] >= a[c])
				{
					break;
				}
				int t = a[p];
				a[p] = a[c];
				a[c] = t;
				p = c;
				steps++;
			}
		}
		return steps > 0 ? steps : 1;
	}
	if (mode == 16 || mode == 19 || mode == 20)
	{
		for (int i = n / 2 - 1; i >= 0; i--)
		{
			int p = i;
			while (2 * p + 1 < n)
			{
				int c = 2 * p + 1;
				if (c + 1 < n && a[c + 1] > a[c])
				{
					c++;
				}
				if (a[p] >= a[c])
				{
					break;
				}
				int t = a[p];
				a[p] = a[c];
				a[c] = t;
				p = c;
				steps++;
			}
		}
	}
	if (mode == 16)
	{
		return steps > 0 ? steps : 1;
	}
	int extractions = mode == 18 ? level.extractions : n - 1;
	for (int remaining = n; remaining > 1 && extractions > 0; remaining--, extractions--)
	{
		int t = a[0];
		a[0] = a[remaining - 1];
		a[remaining - 1] = t;
		steps++;
		int p = 0;
		while (2 * p + 1 < remaining - 1)
		{
			int c = 2 * p + 1;
			if (c + 1 < remaining - 1 && a[c + 1] > a[c])
			{
				c++;
			}
			if (a[p] >= a[c])
			{
				break;
			}
			t = a[p];
			a[p] = a[c];
			a[c] = t;
			p = c;
			steps++;
		}
	}
	return steps > 0 ? steps : 1;
}

void ChallengeController::setTraversalChoice(int choice)
{
	traversalChoice = choice;
}
void ChallengeController::setReconstructionPostorder(bool value)
{
	reconstructionPostorder = value;
}
int ChallengeController::getTraversalChoice() const
{
	return traversalChoice;
}
bool ChallengeController::usesReconstructionPostorder() const
{
	return reconstructionPostorder;
}

// Skip BST branches that cannot contain values in the range.
int ChallengeController::pruneBSTBranch(int nodeId, int prunedIds[], int& count, int low, int high)
{
	count = 0;
	if (mode != 9)
	{
		return 0;
	}
	int index = findIndex(nodeId);
	if (index < 0 || done[index])
	{
		return 0;
	}
	TreeNode* node = nodes[index];
	if (node->value >= low && node->value <= high)
	{
		return 0;
	}
	// BST property: for a value below lo, its entire LEFT branch can be skipped;
	// for a value above hi, its entire RIGHT branch can be skipped.
	TreeNode* skip = node->value < low ? node->left : node->right;
	TreeNode* stack[100];
	int top = 0;
	stack[top++] = node;
	if (skip != NULL)
	{
		stack[top++] = skip;
	}
	while (top > 0)
	{
		TreeNode* current = stack[--top];
		int i = findIndex(current->id);
		if (i < 0 || done[i])
		{
			continue;
		}
		done[i] = true;
		prunedIds[count++] = current->id;
		if (current != node)
		{
			if (current->left != NULL && top < 98)
			{
				stack[top++] = current->left;
			}
			if (current->right != NULL && top < 98)
			{
				stack[top++] = current->right;
			}
		}
	}
	if (count > 0)
	{
		recordStep();
	}
	return count;
}

// Bottom-up construction visits the last internal node first. A node is
// finished once it dominates both children; then construction moves upward.
bool ChallengeController::heapSubtreeValid(int index) const
{
	if (currentHeap == NULL || index < 0)
	{
		return false;
	}
	int count = currentHeap->getHeapSize();
	int left = MaxHeap::leftChild(index);
	int right = MaxHeap::rightChild(index);
	return (left >= count || (currentHeap->get(index) >= currentHeap->get(left) && heapSubtreeValid(left))) &&
		(right >= count || (currentHeap->get(index) >= currentHeap->get(right) && heapSubtreeValid(right)));
}

// Move upward past heap subtrees that are already valid.
void ChallengeController::advanceHeapBuild()
{
	while (heapBuildIndex >= 0 && heapSubtreeValid(heapBuildIndex))
	{
		heapBuildIndex--;
	}
}

// Every extracted maximum must be in its final ascending-order suffix.
bool ChallengeController::heapSortedRegionValid() const
{
	if (currentHeap == NULL)
	{
		return false;
	}
	int activeCount = currentHeap->getHeapSize();
	int count = currentHeap->getSize();
	for (int i = activeCount + 1; i < count; i++)
	{
		if (currentHeap->get(i - 1) > currentHeap->get(i))
		{
			return false;
		}
	}
	if (activeCount < count)
	{
		for (int i = 0; i < activeCount; i++)
		{
			if (currentHeap->get(i) > currentHeap->get(activeCount))
			{
				return false;
			}
		}
	}
	return true;
}

// Act 4: the player repairs the heap by swapping parent and child chests.
void ChallengeController::loadHeapDisturbance()
{
	if (currentHeap == NULL || heapLevel == NULL || heapStage >= heapLevel->disturbanceCount)
	{
		return;
	}
	int data[100];
	int count = currentHeap->getSize();
	for (int i = 0; i < count; i++)
	{
		data[i] = currentHeap->get(i);
	}
	int index = heapLevel->disturbances[heapStage].index;
	if (index >= 0 && index < count)
	{
		data[index] = heapLevel->disturbances[heapStage].value;
	}
	currentHeap->loadArray(data, count);
	heapAwaitingRepair = true;
}

// Check whether the current heap stage or level is finished.
void ChallengeController::finishHeapStage()
{
	if (!active || currentHeap == NULL)
	{
		return;
	}
	if (mode == 16)
	{
		if (heapBuildIndex < 0 && currentHeap->isMaxHeap())
		{
			currentIndex = sequenceSize;
			completed = true;
			active = false;
		}
		return;
	}
	if (mode == 17)
	{
		if (!currentHeap->isMaxHeap())
		{
			return;
		}
		heapStage++;
		currentIndex = heapStage;
		if (heapStage >= heapLevel->disturbanceCount)
		{
			completed = true;
			active = false;
		}
		else
		{
			loadHeapDisturbance();
		}
		return;
	}
	if (mode == 18)
	{
		if (heapAwaitingRepair && currentHeap->isMaxHeap() && heapSortedRegionValid())
		{
			heapAwaitingRepair = false;
			currentIndex = heapStage;
			if (heapStage >= heapLevel->extractions)
			{
				completed = true;
				active = false;
			}
		}
		return;
	}
	if (mode == 19 || mode == 20)
	{
		if (heapBuildIndex >= 0 || !currentHeap->isMaxHeap() || !heapSortedRegionValid())
		{
			return;
		}
		if (heapAwaitingRepair)
		{
			heapAwaitingRepair = false;
		}
		if (heapStage == 0)
		{
			heapStage = 1;
			currentIndex = 1;
		}
		if (currentHeap->getHeapSize() <= 1 && currentHeap->isSorted())
		{
			currentIndex = sequenceSize;
			completed = true;
			active = false;
		}
	}
}

// Validate and record a player-made heap swap.
int ChallengeController::selectHeapSwap(int first, int second)
{
	if (!active || currentHeap == NULL || mode < 16 || mode > 20)
	{
		return 0;
	}
	if ((mode == 16 || (mode == 19 && heapStage == 0)) &&
		(first != heapBuildIndex && second != heapBuildIndex &&
			(first <= 0 || MaxHeap::parent(first) != heapBuildIndex) &&
			(second <= 0 || MaxHeap::parent(second) != heapBuildIndex)))
	{
		mistakes++;
		alarm++;
		return 2;
	}
	if (!currentHeap->playerSwap(first, second))
	{
		mistakes++;
		alarm++;
		return 2;
	}
	heapPlayerSteps++;
	recordStep();
	if (mode == 16 || (mode == 19 && heapStage == 0))
	{
		advanceHeapBuild();
	}
	finishHeapStage();
	return completed ? 3 : 1;
}

// Move the current maximum into the sorted part of the heap.
int ChallengeController::extractHeap()
{
	if (!active || currentHeap == NULL || (mode != 18 && mode != 19 && mode != 20))
	{
		return 0;
	}
	if (heapAwaitingRepair || !currentHeap->isMaxHeap() || !heapSortedRegionValid() || (mode >= 19 && heapStage == 0))
	{
		mistakes++;
		alarm++;
		return 2;
	}
	if (mode == 18 && heapStage >= heapLevel->extractions)
	{
		return 0;
	}
	if (currentHeap->getHeapSize() <= 1)
	{
		return 0;
	}
	heapLastExtracted = currentHeap->get(0);
	if (mode == 18 && heapStage < heapLevel->expectedExtractedCount &&
		heapLastExtracted != heapLevel->expectedExtracted[heapStage])
	{
		mistakes++;
		alarm++;
		return 2;
	}
	if (!currentHeap->playerExtract())
	{
		mistakes++;
		alarm++;
		return 2;
	}
	heapPlayerSteps++;
	recordStep();
	heapStage++;
	heapAwaitingRepair = true;
	if (mode >= 19)
	{
		currentIndex = heapStage;
	}
	finishHeapStage();
	return completed ? 3 : 1;
}

int ChallengeController::getHeapStage() const
{
	return heapStage;
}
int ChallengeController::getHeapLastExtracted() const
{
	return heapLastExtracted;
}
// Find a parent involved in the next useful heap swap.
int ChallengeController::getHeapHintParent() const
{
	if (currentHeap == NULL)
	{
		return -1;
	}
	if (heapBuildIndex >= 0)
	{
		int left = MaxHeap::leftChild(heapBuildIndex);
		int right = MaxHeap::rightChild(heapBuildIndex);
		int best = left;
		if (right < currentHeap->getHeapSize() && currentHeap->get(right) > currentHeap->get(left))
		{
			best = right;
		}
		if (best < currentHeap->getHeapSize() && currentHeap->get(best) > currentHeap->get(heapBuildIndex))
		{
			return heapBuildIndex;
		}
	}
	for (int i = 1; i < currentHeap->getHeapSize(); i++)
	{
		int parent = MaxHeap::parent(i);
		int sibling = (i % 2 == 1) ? i + 1 : i - 1;
		if (currentHeap->get(i) > currentHeap->get(parent) &&
			(sibling >= currentHeap->getHeapSize() || currentHeap->get(i) >= currentHeap->get(sibling)))
		{
			return parent;
		}
	}
	return -1;
}
// Find the child to swap with the hinted parent.
int ChallengeController::getHeapHintChild() const
{
	if (currentHeap == NULL)
	{
		return -1;
	}
	if (heapBuildIndex >= 0)
	{
		int left = MaxHeap::leftChild(heapBuildIndex);
		int right = MaxHeap::rightChild(heapBuildIndex);
		if (left >= currentHeap->getHeapSize())
		{
			return -1;
		}
		int best = left;
		if (right < currentHeap->getHeapSize() && currentHeap->get(right) > currentHeap->get(left))
		{
			best = right;
		}
		if (currentHeap->get(best) > currentHeap->get(heapBuildIndex))
		{
			return best;
		}
	}
	for (int i = 1; i < currentHeap->getHeapSize(); i++)
	{
		int parent = MaxHeap::parent(i);
		int sibling = (i % 2 == 1) ? i + 1 : i - 1;
		if (currentHeap->get(i) > currentHeap->get(parent) &&
			(sibling >= currentHeap->getHeapSize() || currentHeap->get(i) >= currentHeap->get(sibling)))
		{
			return i;
		}
	}
	return -1;
}
