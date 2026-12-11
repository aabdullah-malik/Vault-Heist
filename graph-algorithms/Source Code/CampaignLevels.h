#pragma once

// only these counts are edited when adding levels of an existing challenge type
class CampaignLevels
{
public:
	static int actCount() 
	{
		return 5; 
	}
	static int levelsInAct(int act)
	{
		const int counts[5] = { 2, 2, 2, 2, 2 };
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
	// Converts an act and level number into a single array index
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
	// Converts a single array index back into an act and level number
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
};
