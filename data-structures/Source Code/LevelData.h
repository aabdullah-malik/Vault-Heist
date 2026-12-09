#pragma once

#include <string>
using namespace std;

struct LevelData
{
	// Level identification
	string id;
	string title;
	int act;

	// Data structure and challenge
	string structure;
	string challenge;

	// Level generation
	int seed;
	int difficulty;
	bool generated;
	int nodeCount, scenarioCount, minKey, maxKey;

	// Initial tree nodes or heap values
	int initialValues[100];
	bool isNull[100];
	int valueCount;

	// Mission information
	int target;
	int target2;
	int k;

	// Traversal 
	string traversalType;

	// Level settings
	int maxHints;

	// Additional mission configuration from campaign JSON
	int preorder[100], inorder[100], postorder[100];
	int preorderCount, inorderCount, postorderCount;
	int expectedDiameter, expectedValue;
	int rangeLow, rangeHigh;
	bool allowAuto;
	string order;
	int extractions;
	int expectedExtracted[100], expectedExtractedCount;
	struct Operation
	{
		string type;
		int key;
		string caseName;
		string expectedRotation;
	};
	Operation operations[100];
	int operationCount;
	struct Disturbance
	{
		int index;
		int value;
	};
	Disturbance disturbances[100];
	int disturbanceCount;
	string requiredOperations[100];
	int requiredOperationCount;
	
	// Constructor
	LevelData()
	{
		id = "";
		title = "";
		act = 0;

		structure = "";
		challenge = "";

		seed = 0;
		difficulty = 1;
		generated = false;
		nodeCount = 15;
		scenarioCount = 4;
		minKey = 10;
		maxKey = 900;

		valueCount = 0;

		target = 0;
		target2 = 0;
		k = 0;

		traversalType = "";

		maxHints = 2;

		preorderCount = inorderCount = postorderCount = 0;
		expectedDiameter = expectedValue = 0;
		rangeLow = rangeHigh = 0;
		allowAuto = false;
		order = "";
		extractions = expectedExtractedCount = 0;
		operationCount = disturbanceCount = requiredOperationCount = 0;

		for (int i = 0; i < 100; i++)
		{
			initialValues[i] = 0;
			preorder[i] = inorder[i] = postorder[i] = expectedExtracted[i] = 0;
			isNull[i] = false;
		}
	}
};