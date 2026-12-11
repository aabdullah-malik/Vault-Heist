#pragma once

class CampaignSave
{
private:
	// Index of the last unlocked level
	int highestUnlocked;

	// Best star rating of each level
	int* stars;

public:
	// Allocate and release save data
	CampaignSave();
	~CampaignSave();

	// File operations
	bool load();
	bool save() const;

	// Campaign progress information
	bool isUnlocked(int index) const;
	int getStars(int index) const;
	int getClearedCount() const;
	int getTotalStars() const;

	// Update progress after level completion
	void completeLevel(int index, int earnedStars);
};