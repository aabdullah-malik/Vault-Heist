#include "CampaignSave.h"
#include "CampaignLevels.h"
#include <fstream>

using namespace std;

// Initialize campaign progress
CampaignSave::CampaignSave()
{
	highestUnlocked = 0;

	// Allocate stars and initialize them to zero
	stars = new int[CampaignLevels::totalLevels()]();
}

// Release dynamically allocated memory
CampaignSave::~CampaignSave()
{
	delete[] stars;
}

// Load saved campaign progress
bool CampaignSave::load()
{
	ifstream file("escape_campaign_save.txt");

	// Check whether the save file exists
	if (!file.is_open())
	{
		return false;
	}

	int totalLevels = CampaignLevels::totalLevels();
	int unlocked;

	// Read and validate the highest unlocked level
	if (!(file >> unlocked) || unlocked < 0 || unlocked >= totalLevels)
	{
		return false;
	}

	// Temporarily store loaded stars
	int* loaded = new int[totalLevels]();

	// Read and validate each star rating
	for (int i = 0; i < totalLevels; i++)
	{
		if (!(file >> loaded[i]) || loaded[i] < 0 || loaded[i] > 3)
		{
			delete[] loaded;
			return false;
		}
	}

	// Apply the validated progress
	highestUnlocked = unlocked;

	for (int i = 0; i < totalLevels; i++)
	{
		stars[i] = loaded[i];
	}

	// Release temporary storage
	delete[] loaded;

	return true;
}

// Save current campaign progress
bool CampaignSave::save() const
{
	ofstream file("escape_campaign_save.txt");

	// Check whether the file opened successfully
	if (!file.is_open())
	{
		return false;
	}

	// Save the highest unlocked level
	file << highestUnlocked << '\n';

	// Save the best star rating of each level
	for (int i = 0; i < CampaignLevels::totalLevels(); i++)
	{
		file << stars[i] << ' ';
	}

	file << '\n';

	// Check for writing errors
	return file.good();
}

// Check whether a valid level is unlocked
bool CampaignSave::isUnlocked(int index) const
{
	return index >= 0 && index < CampaignLevels::totalLevels() && index <= highestUnlocked;
}

// Return the best star rating of a level
int CampaignSave::getStars(int index) const
{
	// Reject invalid level indices
	if (index < 0 || index >= CampaignLevels::totalLevels())
	{
		return 0;
	}

	return stars[index];
}

// Count successfully completed levels
int CampaignSave::getClearedCount() const
{
	int count = 0;

	for (int i = 0; i < CampaignLevels::totalLevels(); i++)
	{
		// At least one star indicates completion
		if (stars[i] > 0)
		{
			count++;
		}
	}

	return count;
}

// Calculate total stars earned
int CampaignSave::getTotalStars() const
{
	int count = 0;

	for (int i = 0; i < CampaignLevels::totalLevels(); i++)
	{
		count += stars[i];
	}

	return count;
}

// Update progress after successful level completion
void CampaignSave::completeLevel(int index, int earnedStars)
{
	// Prevent completion of locked or invalid levels
	if (!isUnlocked(index))
	{
		return;
	}

	// Validate the earned star rating
	if (earnedStars < 1 || earnedStars > 3)
	{
		return;
	}

	// Keep the best star rating
	if (earnedStars > stars[index])
	{
		stars[index] = earnedStars;
	}

	// Unlock the next level without exceeding the campaign
	if (index < CampaignLevels::totalLevels() - 1 && highestUnlocked < index + 1)
	{
		highestUnlocked = index + 1;
	}

	// Store the updated progress
	save();
}