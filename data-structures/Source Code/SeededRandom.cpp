#include "SeededRandom.h"

SeededRandom::SeededRandom(unsigned int seed)
{
    state = seed % 2147483646 + 1;
}

unsigned int SeededRandom::next()
{
    long long result = (long long)state * 16807;

    state = (unsigned int)(result % 2147483647);

    return state;
}

int SeededRandom::between(int minimum, int maximum)
{
    if (minimum >= maximum)
    {
        return minimum;
    }

    return minimum + (int)(next() % ((unsigned int)(maximum - minimum) + 1));
}

void SeededRandom::shuffle(int values[], int count)
{
    for (int i = count - 1; i > 0; i--)
    {
        int j = between(0, i);

        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }
}
