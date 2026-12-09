#include "BinaryLevelGenerator.h"
#include "SeededRandom.h"

bool BinaryLevelGenerator::generate(LevelData& level)
{
    if (level.act != 1 || !level.generated)
    {
        return !level.generated;
    }

    int n = level.nodeCount;
    if (n < 6 || n > 15 || level.minKey >= level.maxKey || level.maxKey - level.minKey + 1 < n)
    {
        return false;
    }

    SeededRandom random((unsigned int)level.seed);
    int values[100];

    // Generate unique keys
    for (int i = 0; i < n; i++)
    {
        int key;
        bool unique;
        do
        {
            key = random.between(level.minKey, level.maxKey);
            unique = true;
            for (int j = 0; j < i; j++)
            {
                if (values[j] == key)
                {
                    unique = false;
                    break;
                }
            }
        } while (!unique);
        values[i] = key;
    }

    // Choose uniformly among all parents with an available child slot
    // A depth cap prevents excessively tall trees without favoring shallow nodes
    
    int left[100], right[100], depth[100];
    for (int i = 0; i < n; i++)
    {
        left[i] = right[i] = -1;
    }

    depth[0] = 1;
    for (int i = 1; i < n; i++)  // node 0 is already the root
    {
        int candidates[100], candidateCount = 0;
        for (int j = 0; j < i; j++)
        {
            // A node is a valid parent if:
            // 1. Its depth is less than 5.
            // 2. It has at least one empty child position.

            if (depth[j] < 5 && (left[j] == -1 || right[j] == -1))
            {
                candidates[candidateCount++] = j;
            }
        }
        if (candidateCount == 0)
        {
            return false;
        }

        int parent = candidates[random.between(0, candidateCount - 1)];

        bool chooseLeft = false;

        if (left[parent] == -1 && right[parent] == -1)
        {
            // Both sides are empty, choose randomly
            chooseLeft = (random.between(0, 1) == 0);
        }
        else if (left[parent] == -1)
        {
            // Only left side is empty
            chooseLeft = true;
        }
        // Otherwise, only right side is empty

        if (chooseLeft)
        {
            left[parent] = i;
        }
        else
        {
            right[parent] = i;
        }
        depth[i] = depth[parent] + 1;
    }

    // Serialize as compact level order, matching BinaryTree::buildFromLevelOrder
    int queue[100], front = 0, back = 1, output = 1;
    queue[0] = 0;
    
    level.initialValues[0] = values[0];
    level.isNull[0] = false;
    
    while (front < back)
    {
        int parent = queue[front++];
        int children[2] = {left[parent], right[parent]};
        for (int side = 0; side < 2; side++)
        {
            if (output >= 100)
            {
                return false;
            }
            int child = children[side];
            level.isNull[output] = child < 0;
            if (child < 0)
            {
                level.initialValues[output] = 0;
            }
            else
            {
                level.initialValues[output] = values[child];
            }
            output++;
            if (child >= 0)
            {
                queue[back++] = child;
            }
        }
    }

    level.valueCount = output;
    if (level.challenge == "LCA_PATH")
    {
        // Targets are chosen from generated keys
        level.target = values[n - 2];
        level.target2 = values[n - 1];
    }
    return true;
}
