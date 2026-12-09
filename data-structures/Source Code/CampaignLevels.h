#pragma once
#include "NumberToString.h"
#include <string>
using namespace std;

// Edit only these counts when adding levels of an existing challenge type.
class CampaignLevels
{
public:
    static int actCount() 
    {
        return 4; 
    }
    static int levelsInAct(int act)
    {
        const int counts[4] = { 5, 5, 5, 5 };
        return act >= 1 && act <= actCount() ? counts[act - 1] : 0;
    }
    static int totalLevels()
    {
        int total = 0;
        for (int act = 1; act <= actCount(); act++)
        {
            total += levelsInAct(act);
        }
        return total;
    }
    static int toIndex(int act, int level)
    {
        if (act < 1 || act > actCount() || level < 1 || level > levelsInAct(act))
        {
            return -1;
        }
        int index = level - 1;
        for (int a = 1; a < act; a++)
        {
            index += levelsInAct(a);
        }
        return index;
    }
    static bool fromIndex(int index, int& act, int& level)
    {
        if (index < 0 || index >= totalLevels())
        {
            return false;
        }
        for (act = 1; act <= actCount(); act++)
        {
            if (index < levelsInAct(act))
            {
                level = index + 1;
                return true;
            }
            index -= levelsInAct(act);
        }
        return false;
    }
    static string path(int index)
    {
        int act = 0, level = 0;
        if (!fromIndex(index, act, level))
        {
            return "";
        }
        return "levels/act" + intToString(act) + "/level_" + intToString(act) + "_" + intToString(level) + ".json";
    }
};
