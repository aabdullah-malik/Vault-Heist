
#include "CampaignSave.h"
#include "CampaignLevels.h"
#include <fstream>

using namespace std;

CampaignSave::CampaignSave()
{
	highestUnlocked = 0;
	activeSeed = 0;
	activeLevel = -1;
	stars = new int[CampaignLevels::totalLevels()]();
}

CampaignSave::~CampaignSave()
{
	delete[] stars;
}

bool CampaignSave::load()
{
	ifstream file("campaign_save.txt");

	if (!file.is_open())
	{
		return false;
	}

	int actCount = CampaignLevels::actCount();
	int totalLevels = CampaignLevels::totalLevels();

	int oldActs = 0;

	if (!(file >> oldActs))
	{
		return false;
	}

	if (oldActs <= 0 || oldActs > actCount)
	{
		return false;
	}

	int* oldCounts = new int[actCount]();
	int oldTotal = 0;
	bool valid = true;

	// Read the number of levels in each act.
	for (int a = 0; a < actCount; a++)
	{
		if (!(file >> oldCounts[a]) || oldCounts[a] < 0 || oldCounts[a] > 10000)
		{
			valid = false;
			break;
		}

		oldTotal += oldCounts[a];
	}

	if (!valid || oldTotal == 0)
	{
		delete[] oldCounts;
		return false;
	}

	int unlocked = 0;

	if (!(file >> unlocked) || unlocked < 0 || unlocked >= oldTotal)
	{
		delete[] oldCounts;
		return false;
	}

	int* oldStars = new int[oldTotal]();
	int* loaded = new int[totalLevels]();

	// Read the stars earned on each saved level
	for (int i = 0; i < oldTotal; i++)
	{
		if (!(file >> oldStars[i]) || oldStars[i] < 0 || oldStars[i] > 3)
		{
			valid = false;
			break;
		}
	}

	int savedLevel = -1;
	int savedSeed = 0;

	if (valid && !(file >> savedLevel >> savedSeed))
	{
		valid = false;
	}

	int newHighestUnlocked = highestUnlocked;
	int newActiveLevel = activeLevel;
	int newActiveSeed = activeSeed;

	if (valid)
	{
		int oldOffset = 0;

		// Map saved stars to the current level indices.
		for (int a = 1; a <= actCount; a++)
		{
			for (int l = 1; l <= oldCounts[a - 1]; l++)
			{
				int target = CampaignLevels::toIndex(a, l);

				if (target >= 0)
				{
					loaded[target] = oldStars[oldOffset + l - 1];
				}
			}

			oldOffset += oldCounts[a - 1];
		}

		// Find the act and level of the highest unlocked level.
		int oldAct = 1;
		int oldLevel = 1;
		int remaining = unlocked;

		for (int a = 0; a < actCount; a++)
		{
			if (remaining < oldCounts[a])
			{
				oldAct = a + 1;
				oldLevel = remaining + 1;
				break;
			}

			remaining -= oldCounts[a];
		}

		int frontier = CampaignLevels::toIndex(oldAct, oldLevel);

		if (frontier >= 0)
		{
			newHighestUnlocked = frontier;
		}
		else
		{
			newHighestUnlocked = totalLevels - 1;
		}

		// Restore the active level and its random seed.
		if (savedLevel >= 0 && savedLevel < oldTotal)
		{
			remaining = savedLevel;

			for (int a = 0; a < actCount; a++)
			{
				if (remaining < oldCounts[a])
				{
					newActiveLevel = CampaignLevels::toIndex(a + 1, remaining + 1);

					if (newActiveLevel >= 0)
					{
						newActiveSeed = savedSeed;
					}
					else
					{
						newActiveSeed = 0;
					}

					break;
				}

				remaining -= oldCounts[a];
			}
		}

		// Apply the loaded progress.
		for (int i = 0; i < totalLevels; i++)
		{
			stars[i] = loaded[i];
		}

		highestUnlocked = newHighestUnlocked;
		activeLevel = newActiveLevel;
		activeSeed = newActiveSeed;
	}

	delete[] oldCounts;
	delete[] oldStars;
	delete[] loaded;

	return valid;
}

bool CampaignSave::save() const
{
	ofstream file("campaign_save.txt");

	if (!file.is_open())
	{
		return false;
	}

	file << CampaignLevels::actCount() << '\n';

	for (int a = 1; a <= CampaignLevels::actCount(); a++)
	{
		file << CampaignLevels::levelsInAct(a) << ' ';
	}

	file << '\n' << highestUnlocked << '\n';

	for (int i = 0; i < CampaignLevels::totalLevels(); i++)
	{
		file << stars[i] << ' ';
	}

	file << '\n' << activeLevel << ' ' << activeSeed << '\n';

	return file.good();
}

bool CampaignSave::isUnlocked(int index) const
{
	return index >= 0 &&
		index < CampaignLevels::totalLevels() &&
		index <= highestUnlocked;
}

int CampaignSave::getStars(int index) const
{
	if (index < 0 || index >= CampaignLevels::totalLevels())
	{
		return 0;
	}

	return stars[index];
}

// Counts the number of completed levels
int CampaignSave::getClearedCount() const
{
	int count = 0;

	for (int i = 0; i < CampaignLevels::totalLevels(); i++)
	{
		if (stars[i] > 0)
		{
			count++;
		}
	}

	return count;
}

int CampaignSave::getTotalStars() const
{
	int count = 0;

	for (int i = 0; i < CampaignLevels::totalLevels(); i++)
	{
		count += stars[i];
	}

	return count;
}

void CampaignSave::setActiveSeed(int index, int seed)
{
	if (index < 0 || index >= CampaignLevels::totalLevels())
	{
		return;
	}

	activeLevel = index;
	activeSeed = seed;

	save();
}

int CampaignSave::getActiveSeed() const
{
	return activeSeed;
}

int CampaignSave::getActiveLevel() const
{
	return activeLevel;
}

void CampaignSave::completeLevel(int index, int earnedStars)
{
	if (!isUnlocked(index))
	{
		return;
	}

	if (earnedStars < 1)
	{
		earnedStars = 1;
	}

	if (earnedStars > 3)
	{
		earnedStars = 3;
	}

	if (earnedStars > stars[index])  // Keep the best star rating
	{
		stars[index] = earnedStars;
	}

	if (index < CampaignLevels::totalLevels() - 1 && highestUnlocked < index + 1)
	{
		highestUnlocked = index + 1;
	}

	save();
}
