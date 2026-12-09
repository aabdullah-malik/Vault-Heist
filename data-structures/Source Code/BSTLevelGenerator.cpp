#include "BSTLevelGenerator.h"
#include "SeededRandom.h"
#include "BST.h"

bool BSTLevelGenerator::generate(LevelData& level)
{
    if (level.act != 2 || !level.generated)
    {
        return !level.generated;
    }

    int n = level.nodeCount;
    if (n < 3 || n > 100 || level.maxKey - level.minKey + 1 < n)
    {
        return false;
    }

    SeededRandom random((unsigned int)level.seed);
    int keys[100];
    
    // Sorted, distinct generated keys; seed controls the gaps and permutation.
    int span = level.maxKey - level.minKey + 1;
    for (int i = 0; i < n; i++)
    {
        int low = level.minKey + (int)((long long)i * span / n);
        int high = level.minKey + (int)((long long)(i + 1) * span / n) - 1;
        keys[i] = random.between(low, high);
    }
    
    if (level.challenge == "BST_DELETE")
    {
        // deletion cases require at least five nodes
        if (n < 5)
        {
            return false;
        }

        bool found = false;
        int selected[3] = {0, 0, 0};

        // This loop tries to find a BST that supports all three deletion cases
        for (int attempt = 0; attempt < 1000 && !found; attempt++)
        {
            for (int i = 0; i < n; i++)
            {
                level.initialValues[i] = keys[i];
            }
            random.shuffle(level.initialValues, n);

            BST tree;
            for (int i = 0; i < n; i++)
            {
                tree.insert(level.initialValues[i]);
            }

            // Find all leaf nodes
            int leafCandidates[100];
            int leafCount = 0;
            for (int i = 0; i < n; i++)
            {
                TreeNode* node = tree.search(keys[i]);
                if (node != NULL && node->left == NULL && node->right == NULL)
                {
                    leafCandidates[leafCount++] = keys[i];
                }
            }

            // Test each possible leaf deletion
            for (int i = 0; i < leafCount && !found; i++)
            {
                // Rebuild for each candidate so every test is independent
                BST trial;
                for (int j = 0; j < n; j++)
                {
                    trial.insert(level.initialValues[j]);
                }
                int leaf = leafCandidates[i];
                trial.remove(leaf);


                // Find nodes with exactly one child
                int oneCandidates[100];
                int oneCount = 0;
                for (int j = 0; j < n; j++)
                {
                    TreeNode* node = trial.search(keys[j]);
                    if (node != NULL)
                    {
                        if ((node->left == NULL && node->right != NULL) ||
                            (node->left != NULL && node->right == NULL))
                        {
                            oneCandidates[oneCount] = keys[j];
                            oneCount++;
                        }
                    }
                }


                // Test each one-child candidate
                for (int j = 0; j < oneCount && !found; j++)
                {
                    BST finalTrial;
                    for (int k = 0; k < n; k++)
                    {
                        finalTrial.insert(level.initialValues[k]);
                    }
                    finalTrial.remove(leaf);
                    finalTrial.remove(oneCandidates[j]);


                    // Find nodes with two children
                    int twoCandidates[100];
                    int twoCount = 0;
                    for (int k = 0; k < n; k++)
                    {
                        TreeNode* node = finalTrial.search(keys[k]);
                        if (node != NULL && node->left != NULL && node->right != NULL)
                        {
                            twoCandidates[twoCount++] = keys[k];
                        }
                    }
                    if (twoCount > 0)
                    {
                        selected[0] = leaf;
                        selected[1] = oneCandidates[j];
                        selected[2] = twoCandidates[random.between(0, twoCount - 1)];
                        found = true;
                    }
                }
            }
        }

        if (!found)
        {
            return false;
        }

        level.operationCount = 3;
        level.operations[0].type = "DELETE";
        level.operations[0].key = selected[0];
        level.operations[0].caseName = "LEAF";
        level.operations[1].type = "DELETE";
        level.operations[1].key = selected[1];
        level.operations[1].caseName = "ONE_CHILD";
        level.operations[2].type = "DELETE";
        level.operations[2].key = selected[2];
        level.operations[2].caseName = "TWO_CHILDREN";
    }
    else
    {
        for (int i = 0; i < n; i++)
        {
            level.initialValues[i] = keys[i];
        }

        if (level.challenge != "BST_DEGENERATION")
        {
            random.shuffle(level.initialValues, n);
        }
        else
        {
            // The target is the largest key
            level.target = keys[n - 1];
        }

        if (level.challenge == "BST_SEARCH")
        {
            level.target = keys[random.between(0, n - 1)];
        }
        else if (level.challenge == "BST_INSERT")
        {
            // Choose an unused value outside the initial key set
            if (keys[n - 1] < level.maxKey)
            {
                level.target = keys[n - 1] + 1;
            }
            else if (keys[0] > level.minKey)
            {
                level.target = keys[0] - 1;
            }
            else
            {
                return false;
            }
        }
        else if (level.challenge == "BST_RANGE")
        {
            level.rangeLow = keys[n / 4];
            level.rangeHigh = keys[(3 * n) / 4];
        }
    }
    level.valueCount = n;
    return true;
}
