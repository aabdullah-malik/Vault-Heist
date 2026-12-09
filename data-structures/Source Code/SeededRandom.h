#pragma once

class SeededRandom
{
private:
    unsigned int state;
public:
    SeededRandom(unsigned int seed);
    unsigned int next();
    int between(int minimum, int maximum);
    void shuffle(int values[], int count);
};
