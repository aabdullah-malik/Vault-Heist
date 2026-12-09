#pragma once
class CampaignSave
{
private:
    int highestUnlocked;
    int* stars;
    int activeSeed;
    int activeLevel;
public:
    CampaignSave();
    ~CampaignSave();
    bool load();
    bool save() const;
    bool isUnlocked(int index) const;
    int getStars(int index) const;
    int getClearedCount() const;
    int getTotalStars() const;
    void completeLevel(int index, int earnedStars);
    void setActiveSeed(int index, int seed);
    int getActiveSeed() const;
    int getActiveLevel() const;
};
