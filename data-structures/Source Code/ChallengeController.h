#pragma once
#include "LevelManager.h"

class ChallengeController
{
private:
	// Challenge progress and scoring
	int expectedSequence[100];
	int sequenceSize, currentIndex, mistakes, alarm;
	int optimalSteps;
	int heapPlayerSteps;
	int scorePenalties; // Point deductions separate from the alarm meter.
	int playerSteps;
	void recordStep();
	int calculateOptimalSteps(const LevelData& level) const;
	bool active, completed;

	// Challenge modes and traversal settings
	int mode; // 1 traversal, 2 reconstruction, 3 heights, 4 LCA/path, 5 inversion
	int traversalChoice;
	bool reconstructionPostorder;

	// Tree nodes and expected results
	TreeNode* nodes[100];
	bool done[100];
	int values[100];
	int nodeCount;
	int expectedDiameter;
	int lcaValue, pathLength;

	// Data structure references
	BST* currentBST;
	AVL* currentAVL;
	MaxHeap* currentHeap;

	// Heap challenge state
	const LevelData* heapLevel;
	int heapStage;
	int heapBuildIndex;
	bool heapSubtreeValid(int index) const;
	void advanceHeapBuild();
	bool heapSortedRegionValid() const;
	int heapLastExtracted;
	bool heapAwaitingRepair;
	void loadHeapDisturbance();
	void finishHeapStage();

	// AVL operations and rotations
	int avlOperationIndex;
	int avlOperationCount;
	int avlOperationKeys[100];
	bool avlStageReady;
	const LevelData* avlLevel;
	int avlCase; // 0 NONE, 1 LL, 2 RR, 3 LR, 4 RL
	int avlPivotId;
	int avlFirstPivotId;
	int avlRotationStep;
	int avlSelectedPivotId;
	bool avlAwaitingCase;
	bool avlAwaitingRotation;
	int avlRank;
	TreeNode* avlRankNode;
	int findAVLCase(TreeNode* node, TreeNode*& pivot) const;
	int predictAVLCase(int value);
	int advanceAVLOperation();
	int completeAVLStep();
	int avlViolationsRemaining;
	void collectAVL();
	void refreshAVLViolations();

	// BST operations and deletion state
	int bstTarget;
	int bstOperations;
	int bstOperationIndex;
	int bstKeys[100];
	int bstKeyCount;
	int bstPath[100];
	int bstPathCount;
	int bstPathIndex;
	int bstHeight;
	bool bstAwaitingHeight;
	bool bstAwaitingDirection;
	bool bstAwaitingCase;
	bool bstAwaitingSuccessor;
	int bstDeleteCase;
	int bstSuccessorId;
	int deliveryValues[100];
	int deliveryCount;
	int deliveryIndex;
	bool buildBSTPath(int key, bool includeMissing);
	void collectBST();

	// Tree utility functions
	int countNodes(TreeNode* node);
	void collect(TreeNode* node);
	int height(TreeNode* node) const;
	int findIndex(int id) const;
	bool childrenDone(TreeNode* node) const;

public:
	// Constructor and challenge management
	ChallengeController();
	bool startChallenge(LevelManager& manager);
	void resetChallenge();

	// Player actions
	int selectNode(int nodeId);
	int submitValue(int nodeId, int value);

	// Challenge status and scoring
	bool isCompleted() const;
	bool isActive() const;
	int getMode() const;
	int getProgress() const;
	int getTotalSteps() const;
	int getOptimalSteps() const;
	int getPlayerSteps() const;
	int getMistakes() const;
	int getAlarm() const;
	int getScorePenalties() const;
	int getAlarmLimit() const;

	// Heap challenge actions
	int selectHeapSwap(int first, int second);
	int extractHeap();
	int getHeapStage() const;
	int getHeapLastExtracted() const;
	int getHeapHintParent() const;
	int getHeapHintChild() const;

	// Node hints and progress
	int getNextExpectedNodeId() const;
	int getHintValue() const;
	bool isNodeDone(int nodeId) const;

	// BST operations
	void advanceBSTDelete(const LevelData& level);
	int getBSTOperationKey() const;
	int getBSTOperationIndex() const;
	int getBSTOperationCount() const;
	bool isBSTAwaitingHeight() const;
	bool isBSTAwaitingDirection() const;
	int confirmBSTInsert(bool insertLeft);
	bool isBSTAwaitingCase() const;
	bool isBSTAwaitingSuccessor() const;
	int getBSTDeleteCase() const;
	int getBSTSuccessorId() const;
	int confirmBSTDeleteCase(int chosenCase);
	int confirmBSTSuccessor(int nodeId);
	bool isBSTDelivering() const;
	int deliverNextBSTKey();
	int getBSTSearchRemaining() const;
	int pruneBSTBranch(int nodeId, int prunedIds[], int& count, int low, int high);

	// AVL operations and rotations
	bool isAVLStageReady() const;
	int getAVLOperationIndex() const;
	int getAVLOperationCount() const;
	int advanceAVLStage();
	int getAVLCase() const;
	int getAVLPivotId() const;
	int getAVLSelectedPivotId() const;
	int getAVLCurrentKey() const;
	int getAVLRotationStep() const;
	bool isAVLAwaitingCase() const;
	bool isAVLAwaitingRotation() const;
	int confirmAVLCase(int chosenCase);
	int confirmAVLRotation(bool left);
	int advanceAVLInsert();

	// Traversal and reconstruction settings
	void setTraversalChoice(int choice);
	void setReconstructionPostorder(bool usePostorder);
	int getTraversalChoice() const;
	bool usesReconstructionPostorder() const;
};