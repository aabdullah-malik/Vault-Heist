#include "NumberToString.h"

string intToString(int number)
{
    if (number == 0)
    {
        return "0";
    }

    long long value = number;
    bool negative = value < 0;

    if (negative)
    {
        value = -value;
    }

    string result = "";

    while (value > 0)
    {
        char digit = char('0' + value % 10);
        result = digit + result;
        value /= 10;
    }

    if (negative)
    {
        result = "-" + result;
    }

    return result;
}