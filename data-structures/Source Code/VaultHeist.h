#pragma once

#include <SFML/Graphics.hpp>
#include "MainMenu.h"
#include "GameplayScreen.h"
#include "LevelSelectionScreen.h"
#include "CampaignSave.h"
#include "SandboxScreen.h"
#include "EndlessScreen.h"
#include "LeaderboardScreen.h"
#include "AudioManager.h"
#include "SettingsScreen.h"
#include "CampaignLevels.h"
#include "LevelLoader.h"

using namespace sf;

class VaultHeist
{
private:
    RenderWindow window;
    AudioManager audio;
    SettingsScreen* settingsScreen;
    int audioScreen;
    int audioAct;
    int lastEndlessRound;
    int lastEndlessState;
    MainMenu* mainMenu;
    GameplayScreen* gameplayScreen;
    LevelSelectionScreen* levelSelection;
    CampaignSave campaignSave;
	SandboxScreen* sandboxScreen;
	EndlessScreen* endlessScreen;
	LeaderboardScreen* leaderboardScreen;
	Clock frameClock;
    int currentLevelIndex;
    bool completionRecorded;
    bool openCampaignLevel(int index);

    int currentScreen;

    void handleEvents();
    void update();
    void draw();

public:
    VaultHeist(bool windowed = false);
    ~VaultHeist();

    void run();
};
