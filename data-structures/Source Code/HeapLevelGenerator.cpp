#include "HeapLevelGenerator.h"
#include "SeededRandom.h"

static void swapHeapValues(int& a, int& b)
{
    int temp = a;
    a = b;
    b = temp;
}
static void buildReferenceHeap(int values[], int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
    {
        int p = i;
        while (2 * p + 1 < n)
        {
            int c = 2 * p + 1;
            if (c + 1 < n && values[c + 1] > values[c])
            {
                c++;
            }
            if (values[p] >= values[c])
            {
                break;
            }
            swapHeapValues(values[p], values[c]);
            p = c;
        }
    }
}
static bool validReferenceHeap(const int values[], int n)
{
    for (int i = 1; i < n; i++)
    {
        if (values[(i - 1) / 2] < values[i])
        {
            return false;
        }
    }
    return true;
}

bool HeapLevelGenerator::generate(LevelData& level)
{
    if (level.act != 4 || !level.generated)
    {
        return !level.generated;
    }
    int n = level.nodeCount;
    if (n < 3 || n > 100 || level.maxKey - level.minKey < 30)
    {
        return false;
    }
    SeededRandom random((unsigned int)level.seed);
    int low = level.minKey, high = level.maxKey;
    if (level.challenge == "HEAP_SORT_BOSS")
    {
        // Duplicate-heavy: pick 4 values, then fill every cell with one of those 4
        int picked[4];
        for (int k = 0; k < 4; k++)
        {
            picked[k] = random.between(low, high);
        }
        for (int i = 0; i < n; i++)
        {
            level.initialValues[i] = picked[random.between(0, 3)];
        }

        random.shuffle(level.initialValues, n);
    }
    else if (level.challenge == "HEAP_SORT_RACE")
    {
        int start = random.between(low + 2 * (n - 1), high);
        for (int i = 0; i < n; i++)
        {
            level.initialValues[i] = start - 2 * i;
        }
    }
    else if (level.challenge == "HEAP_REPAIR")
    {
        if (n < 4)
        {
            return false;
        }
        for (int i = 0; i < n; i++)
        {
            level.initialValues[i] = random.between(low + 15, high - 15);
        }
        buildReferenceHeap(level.initialValues, n);
        if (!validReferenceHeap(level.initialValues, n))
        {
            return false;
        }
        int smallest = level.initialValues[0];
        int largest = level.initialValues[0];
        for (int i = 1; i < n; i++)
        {
            if (level.initialValues[i] < smallest) smallest = level.initialValues[i];
            if (level.initialValues[i] > largest) largest = level.initialValues[i];
        }
        level.disturbanceCount = 2;
        level.disturbances[0].index = 0;
        level.disturbances[0].value = smallest - 5;
        level.disturbances[1].index = n - 1;
        level.disturbances[1].value = largest + 5;
        level.requiredOperationCount = 2;
        level.requiredOperations[0] = "SIFT_DOWN";
        level.requiredOperations[1] = "SIFT_UP";
    }
    else if (level.challenge == "HEAP_EXTRACT")
    {
        for (int i = 0; i < n; i++)
        {
            level.initialValues[i] = random.between(low, high);
        }
        buildReferenceHeap(level.initialValues, n);
        if (level.extractions < 1 || level.extractions > n)
        {
            return false;
        }
    }
    else if (level.challenge == "HEAP_BUILD")
    {
        bool needsBuild = false;
        for (int attempt = 0; attempt < 32 && !needsBuild; attempt++)
        {
            for (int i = 0; i < n; i++)
            {
                level.initialValues[i] = random.between(low, high);
            }
            needsBuild = !validReferenceHeap(level.initialValues, n);
        }
        if (!needsBuild)
        {
            return false;
        }
    }
    else
    {
        return false;
    }
    level.valueCount = n;
    return true;
}
