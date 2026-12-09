#include "VaultHeist.h"

VaultHeist::VaultHeist(bool windowed)
{
    // Start with the window mode chosen when the game was launched.
    if (windowed)
    {
        window.create(VideoMode({ 1600u, 900u }), "Vault Heist", Style::Default, State::Windowed);
    }
    else
    {
        window.create(VideoMode::getDesktopMode(), "Vault Heist", State::Fullscreen);
    }
    window.setFramerateLimit(60);

    // Create the screens once and reuse them as the player navigates.
    mainMenu = new MainMenu();
    sandboxScreen = new SandboxScreen();
    endlessScreen = new EndlessScreen();
    leaderboardScreen = new LeaderboardScreen();
    gameplayScreen = new GameplayScreen();
    // Gameplay shares the same audio manager as the rest of the game.
    gameplayScreen->setAudioManager(&audio);
    settingsScreen = new SettingsScreen(&audio, !windowed);
    // Apply the saved display preference if it differs from the launch option.
    if (settingsScreen->wantsFullscreen() != !windowed)
    {
        if (settingsScreen->wantsFullscreen())
            window.create(VideoMode::getDesktopMode(), "Vault Heist", State::Fullscreen);
        else
            window.create(VideoMode({1600u,900u}), "Vault Heist", Style::Default, State::Windowed);
        window.setFramerateLimit(60);
    }
    // Load campaign progress so locked levels and earned stars appear correctly.
    levelSelection = new LevelSelectionScreen();
    campaignSave.load();
    levelSelection->setProgress(&campaignSave);
    currentLevelIndex = 0;
    completionRecorded = false;

    // Screen numbers:
    // 1 = Main Menu
    // 2 = Campaign
    // 3 = Endless Mode
    // 4 = Sandbox
    // 5 = Leaderboard
    // 6 = Settings
    // 7 = Level Selection

    currentScreen = 1;
    // -1 marks states that have not been seen yet.
    audioScreen = -1;
    audioAct = -1;
    lastEndlessRound = -1;
    lastEndlessState = -1;
    audio.playMusic("main-menu");
}

VaultHeist::~VaultHeist()
{
    // Release the screens created with new in the constructor.
    delete settingsScreen;
    delete mainMenu;
    delete gameplayScreen;
    delete levelSelection;
    delete sandboxScreen;
    delete endlessScreen;
    delete leaderboardScreen;
}

void VaultHeist::handleEvents()
{
    // Process every pending event, not just the first one.
    optional<Event> event = window.pollEvent();

    while (event.has_value())
    {
        if (event->is<Event::Closed>())
        {
            window.close();
            return;
        }

        // Escape closes the menu or takes the player back from other screens.
        if (const Event::KeyPressed* key = event->getIf<Event::KeyPressed>())
        {
            if (key->code == Keyboard::Key::Escape && !(currentScreen == 6 && settingsScreen->isShowingControls()))
            {
                if (currentScreen == 1)
                {
                    window.close();
                    return;
                }
                else if (currentScreen == 2)
                {
                    currentScreen = 7;
                }
                else
                {
                    currentScreen = 1;
                    mainMenu->reset();
                    window.setTitle("Vault Heist");
                }
            }
        }

        // Keep the state before input so we only play sounds for new changes.
        int oldMistakes = currentScreen == 2 ? gameplayScreen->getMistakes() : 0;
        bool wasComplete = currentScreen == 2 && gameplayScreen->isCompleted();
        bool wasFailed = currentScreen == 2 && gameplayScreen->isFailed();
        int oldEndlessState = currentScreen == 3 ? endlessScreen->getState() : -1;
        int oldEndlessAlarm = currentScreen == 3 ? endlessScreen->getAlarm() : 0;

        if (currentScreen == 6)
        {
            View settingsView(FloatRect({0.0f,0.0f},{1600.0f,900.0f}));
            window.setView(settingsView);
        }

        // Menu buttons share a click sound; gameplay handles its own sounds.
        if (const Event::MouseButtonPressed* mouse = event->getIf<Event::MouseButtonPressed>())
        {
            if (mouse->button == Mouse::Button::Left && currentScreen != 2)
                audio.play(AudioManager::BUTTON_CLICK);
        }

        // Send the event to whichever screen is currently active.
        if (currentScreen == 1)
        {
            mainMenu->handleEvent(*event, window);
        }

        else if (currentScreen == 2)
        {
            View gameView(FloatRect({ 0.0f, 0.0f }, { 1600.0f, 900.0f }));
            window.setView(gameView);

            gameplayScreen->handleEvent(*event, window);
        }
        else if (currentScreen == 7)
        {
            View gameView(FloatRect({ 0.0f, 0.0f }, { 1600.0f, 900.0f }));
            window.setView(gameView);
            levelSelection->handleEvent(*event, window);
        }
        else if (currentScreen == 3)
        {
            endlessScreen->handleEvent(*event, window);
        }
        else if (currentScreen == 4)
        {
            sandboxScreen->handleEvent(*event, window);
        }

        if (currentScreen == 6)
        {
            settingsScreen->handleEvent(*event, window);
        }

        // Compare the new result with the previous state to choose a sound.
        if (currentScreen == 2)
        {
            if (!wasComplete && gameplayScreen->isCompleted())
                audio.play(AudioManager::VICTORY);
            else if (!wasFailed && gameplayScreen->isFailed())
                audio.play(AudioManager::DEFEAT);
            else if (gameplayScreen->getMistakes() > oldMistakes)
                audio.play(AudioManager::ALARM);
        }
        else if (currentScreen == 3)
        {
            if (oldEndlessState == EndlessScreen::STATE_ROUND &&
            endlessScreen->getState() != EndlessScreen::STATE_ROUND)
            {
                audio.stopEndlessTimer();
                if (endlessScreen->getAlarm() > oldEndlessAlarm)
                    audio.play(AudioManager::ALARM);
                else
                    audio.play(AudioManager::CHEST_OPENING);
            }
        }

        // Move to the next event in the queue.
        event = window.pollEvent();
    }
}

bool VaultHeist::openCampaignLevel(int index)
{
    // Do not load levels that the player has not unlocked.
    if (!campaignSave.isUnlocked(index))
        return false;
    int act = 0, level = 0;
    if (!CampaignLevels::fromIndex(index, act, level))
        return false;
    // Find the level file and report an error if it cannot be loaded.
    string path = CampaignLevels::path(index);
    if (!gameplayScreen->loadLevel(path))
    {
        levelSelection->showMessage(gameplayScreen->getLoadError());
        return false;
    }
    currentLevelIndex = index;
    // Remember the seed used by Act 3 levels.
    if (act == 3)
    {
        LevelLoader seedLoader;
        LevelData seedLevel;
        if (seedLoader.loadLevel(path, seedLevel))
        {
            campaignSave.setActiveSeed(index, seedLevel.seed);
        }
    }
    completionRecorded = false;
    currentScreen = 2;
    window.setTitle("Vault Heist - Campaign");
    return true;
}
void VaultHeist::update()
{
    // Time since the previous frame, used for time-based updates.
    float frameSeconds = frameClock.restart().asSeconds();
    // Change background music only when the screen/act actually changes.
    int act = 0, levelNumber = 0;
    if (currentScreen == 2)
        CampaignLevels::fromIndex(currentLevelIndex, act, levelNumber);
    // Only switch music when the screen or campaign act changes.
    if (currentScreen != audioScreen || act != audioAct)
    {
        if (currentScreen == 1 || currentScreen == 4 || currentScreen == 5 || currentScreen == 6)
            audio.playMusic("main-menu");
        else if (currentScreen == 2)
            audio.playMusic("act" + intToString(act));
        else if (currentScreen == 3)
            audio.playMusic("act4");
        else
            audio.playMusic("level-selection");
        if (currentScreen != 3)
            audio.stopEndlessTimer();
        audioScreen = currentScreen;
        audioAct = act;
    }
    // Settings can change the window mode or return to the menu.
    if (currentScreen == 6)
    {
        if (settingsScreen->takeDisplayChange())
        {
            if (settingsScreen->wantsFullscreen())
                window.create(VideoMode::getDesktopMode(), "Vault Heist - Settings", State::Fullscreen);
            else
                window.create(VideoMode({1600u,900u}), "Vault Heist - Settings", Style::Default, State::Windowed);
            window.setFramerateLimit(60);
        }
        if (settingsScreen->takeBack())
        {
            currentScreen = 1;
            mainMenu->reset();
            window.setTitle("Vault Heist");
        }
        return;
    }
    // Keep the endless-mode timer in sync with the current round.
    if (currentScreen == 3)
    {
        // Start the supplied 8-second cue at each new question, and stop it as
        // soon as the player answers or the countdown expires.
        int round = endlessScreen->getRound();
        int state = endlessScreen->getState();
        if (state == EndlessScreen::STATE_ROUND &&
            (lastEndlessState != EndlessScreen::STATE_ROUND || round != lastEndlessRound))
        {
            audio.startEndlessTimer();
        }
        else if (state != EndlessScreen::STATE_ROUND &&
            lastEndlessState == EndlessScreen::STATE_ROUND)
        {
            audio.stopEndlessTimer();
        }
        lastEndlessRound = round;
        lastEndlessState = state;
        endlessScreen->update(frameSeconds);
        if (endlessScreen->getState() != EndlessScreen::STATE_ROUND)
        {
            audio.stopEndlessTimer();
            lastEndlessState = endlessScreen->getState();
        }
        if (endlessScreen->getState() == EndlessScreen::STATE_GAME_OVER &&
            state != EndlessScreen::STATE_GAME_OVER)
        {
            audio.play(AudioManager::DEFEAT);
        }
        if (endlessScreen->isMenuRequested())
        {
            endlessScreen->clearMenuRequest();
            currentScreen = 1;
            mainMenu->reset();
            window.setTitle("Vault Heist");
        }
        if (endlessScreen->isLeaderboardRequested())
        {
            endlessScreen->clearLeaderboardRequest();
            currentScreen = 5;
            leaderboardScreen->open();
            window.setTitle("Vault Heist - Leaderboard");
        }
        return;
    }
    if (currentScreen == 4)
    {
        sandboxScreen->update();
        return;
    }
    // A selection of -2 means back; a nonnegative value is a level index.
    if (currentScreen == 7)
    {
        int selection = levelSelection->takeRequest();
        if (selection == -2)
        {
            currentScreen = 1;
            mainMenu->reset();
            window.setTitle("Vault Heist");
        }
        else if (selection >= 0)
            openCampaignLevel(selection);
        return;
    }
    if (currentScreen == 2)
    {
        // Record completion once, before processing the Next Level button.
        if (!gameplayScreen->isCompleted())
            completionRecorded = false;
        if (!completionRecorded && gameplayScreen->isCompleted())
        {
            // GameplayScreen applies the campaign thresholds, hint cap and score rules.
            int earned = gameplayScreen->getEarnedStars();
            if (earned > 0)
            {
                campaignSave.completeLevel(currentLevelIndex, earned);
            }
            completionRecorded = true;
        }
        int action = gameplayScreen->getRequestedAction();
        if (action != 0)
            gameplayScreen->clearRequestedAction();
        if (action == 2)
            currentScreen = 7;
        else if (action == 1)
        {
            if (currentLevelIndex == 19)
                currentScreen = 7;
            else if (!openCampaignLevel(currentLevelIndex + 1))
                currentScreen = 7;
        }
        return;
    }
    if (currentScreen != 1)
        return;
    // Turn the chosen menu option into the appropriate screen.
    int option = mainMenu->getSelectedOption();
    if (option == 0)
        return;
    if (option == 6) {
        window.close();
        return;
    }
    if (option == 1)
    {
        currentScreen = 7;
        window.setTitle("Vault Heist - Level Selection");
        return;
    }
    currentScreen = option + 1;
    if (option == 2)
    {
        window.setTitle("Vault Heist - Endless Mode");
        endlessScreen->reset();
    }
    else if (option == 3)
        window.setTitle("Vault Heist - Sandbox");
    else if (option == 4)
    {
        window.setTitle("Vault Heist - Leaderboard");
        leaderboardScreen->open();
    }
    else if (option == 5) { window.setTitle("Vault Heist - Settings"); settingsScreen->open(); }
}

void VaultHeist::draw()
{
    // Begin each frame with a clean view and background.
    window.setView(window.getDefaultView());
    window.clear(Color(25, 15, 45));

    // Draw only the active screen.
    if (currentScreen == 1)
    {
        mainMenu->draw(window);
    }
    else if (currentScreen == 7)
    {
        View gameView(FloatRect({ 0.0f, 0.0f }, { 1600.0f, 900.0f }));
        window.setView(gameView);
        levelSelection->draw(window);
    }
    else if (currentScreen == 2)
    {
        View gameView(FloatRect({0.0f, 0.0f}, {1600.0f, 900.0f}));
        window.setView(gameView);
        gameplayScreen->draw(window);
    }
    else if (currentScreen == 3 || currentScreen == 4 || currentScreen == 5)
    {
        View gameView(FloatRect({ 0.0f, 0.0f }, { 1600.0f, 900.0f }));
        window.setView(gameView);
        if (currentScreen == 3)
            endlessScreen->draw(window);
        else if (currentScreen == 4)
            sandboxScreen->draw(window);
        else
            leaderboardScreen->draw(window);
    }
    else if (currentScreen == 6)
    {
        View settingsView(FloatRect({0.0f, 0.0f}, {1600.0f, 900.0f}));
        window.setView(settingsView);
        settingsScreen->draw(window);
    }
    else
    {
        // Temporary screen background
        RectangleShape panel({ 700.0f, 400.0f });

        panel.setOrigin({ 350.0f, 200.0f });

        Vector2u size = window.getSize();

        panel.setPosition({ size.x / 2.0f,size.y / 2.0f });

        panel.setFillColor(Color(45, 28, 65));
        panel.setOutlineColor(Color(230, 180, 70));
        panel.setOutlineThickness(4.0f);

        window.draw(panel);
    }

    // Show the frame after all drawing is finished.
    window.display();
}

void VaultHeist::run()
{
    // Keep handling input, updating state, and drawing until the window closes.
    while (window.isOpen())
    {
        handleEvents();

        if (!window.isOpen())
        {
            break;
        }

        update();

        if (!window.isOpen())
        {
            break;
        }

        draw();
    }
}
