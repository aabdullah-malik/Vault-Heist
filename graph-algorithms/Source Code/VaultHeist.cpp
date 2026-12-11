#include "VaultHeist.h"
#include <optional>

VaultHeist::VaultHeist(bool windowed)
{
	gameplay = new GameplayScreen();
	gameplay->setAudioManager(&audio);
	resultSaved = false;
	activeLevel = 0;
	mainMenu = new MainMenu();
	levelSelection = new LevelSelectionScreen();
	settingsScreen = new SettingsScreen(&audio, !windowed);
	if (settingsScreen->wantsFullscreen())
	{
		window.create(VideoMode::getDesktopMode(), "Vault Heist", State::Fullscreen);
	}
	else
	{
		window.create(VideoMode({1600u, 900u}), "Vault Heist", Style::Default, State::Windowed);
	}
	window.setFramerateLimit(60);
	campaignSave.load();
	levelSelection->setProgress(&campaignSave);
	currentScreen = 1; // 1 menu, 6 settings, 7 level selection
	controlsFromMenu = false;
	audio.playMusic("main-menu");
}

VaultHeist::~VaultHeist()
{
	delete gameplay;
	delete settingsScreen;
	delete mainMenu;
	delete levelSelection;
}

void VaultHeist::openMenu()
{
	currentScreen = 1;
	mainMenu->reset();
	window.setTitle("Vault Heist");
}

void VaultHeist::handleEvents()
{
	std::optional<Event> event = window.pollEvent();
	while (event.has_value())
	{
		if (event->is<Event::Closed>())
		{
			window.close();
			return;
		}
		if (currentScreen == 1)
		{
			Vector2u size = window.getSize();
			window.setView(View(FloatRect({0, 0}, {float(size.x), float(size.y)})));
		}
		else
		{
			window.setView(View(FloatRect({0, 0}, {1600, 900})));
		}
		if (const Event::MouseButtonPressed* mouse = event->getIf<Event::MouseButtonPressed>())
		{
			if (mouse->button == Mouse::Button::Left && currentScreen != 2)
			{
				audio.play(AudioManager::BUTTON_CLICK);
			}
		}
		if (currentScreen == 1)
		{
			if (const Event::KeyPressed* key = event->getIf<Event::KeyPressed>())
			{
				if (key->code == Keyboard::Key::Escape)
				{
					window.close();
					return;
				}
			}
			mainMenu->handleEvent(*event, window);
		}
		else if (currentScreen == 7)
		{
			levelSelection->handleEvent(*event, window);
		}
		else if (currentScreen == 2)
		{
			gameplay->handleEvent(*event, window);
		}
		else if (currentScreen == 6)
		{
			settingsScreen->handleEvent(*event, window);
		}
		update();
		if (!window.isOpen())
		{
			return;
		}
		event = window.pollEvent();
	}
}

bool VaultHeist::openCampaignLevel(int index)
{
	if (!campaignSave.isUnlocked(index))
	{
		return false;
	}
	// Campaign index -> (act, level), then let GameplayScreen decide whether that level exists yet.
	int act = 0, level = 0;
	if (CampaignLevels::fromIndex(index, act, level) && gameplay->open(act, level))
	{
		currentScreen = 2;
		activeLevel = index;
		resultSaved = false;
		window.setTitle("Vault Heist - " + gameplay->getTitle());
		return true;
	}
	levelSelection->showMessage("Gameplay for this mission is not implemented yet.");
	return false;
}

void VaultHeist::update()
{
	// All three screens share one track. AudioManager does not restart it.
	audio.playMusic(currentScreen == 2 ? "act" + intToString(gameplay->getAct()) : "main-menu");
	if (currentScreen == 2)
	{
		gameplay->update(window.hasFocus());
		if (gameplay->getStars() < 0)
		{
			resultSaved = false;
		}
		if (gameplay->getStars() > 0 && !resultSaved)
		{
			campaignSave.completeLevel(activeLevel, gameplay->getStars());
			campaignSave.save();
			resultSaved = true;
		}
		if (gameplay->takeNext())
		{
			if (!openCampaignLevel(activeLevel + 1))
			{
				currentScreen = 7;
				levelSelection->setProgress(&campaignSave);
				window.setTitle("Vault Heist - Level Selection");
			}
		}
		else if (gameplay->takeBack())
		{
			currentScreen = 7;
			levelSelection->setProgress(&campaignSave);
			window.setTitle("Vault Heist - Level Selection");
		}
	}
	else if (currentScreen == 6)
	{
		if (settingsScreen->takeDisplayChange())
		{
			if (settingsScreen->wantsFullscreen())
			{
				window.create(VideoMode::getDesktopMode(), "Vault Heist - Settings", State::Fullscreen);
			}
			else
			{
				window.create(VideoMode({1600u, 900u}), "Vault Heist - Settings", Style::Default, State::Windowed);
			}
			window.setFramerateLimit(60);
		}
		if (settingsScreen->takeBack() || (controlsFromMenu && !settingsScreen->isShowingControls()))
		{
			openMenu();
		}
	}
	else if (currentScreen == 7)
	{
		int selection = levelSelection->takeRequest();
		if (selection == -2)
		{
			openMenu();
		}
		else if (selection >= 0)
		{
			openCampaignLevel(selection);
		}
	}
	else if (currentScreen == 1)
	{
		int option = mainMenu->getSelectedOption();
		if (option == 0)
		{
			return;
		}
		mainMenu->reset();
		if (option == 1)
		{
			currentScreen = 7;
			levelSelection->showMessage("");
			window.setTitle("Vault Heist - Level Selection");
		}
		else if (option == 2 || option == 3)
		{
			currentScreen = 6;
			controlsFromMenu = option == 2;
			if (controlsFromMenu)
			{
				settingsScreen->openGuide();
				window.setTitle("Vault Heist - How to Play");
			}
			else
			{
				settingsScreen->open();
				window.setTitle("Vault Heist - Settings");
			}
		}
		else if (option == 4)
		{
			window.close();
		}
	}
}

void VaultHeist::draw()
{
	window.clear(Color(25, 15, 45));
	if (currentScreen == 1)
	{
		Vector2u size = window.getSize();
		window.setView(View(FloatRect({0, 0}, {float(size.x), float(size.y)})));
		mainMenu->draw(window);
	}
	else
	{
		window.setView(View(FloatRect({0, 0}, {1600, 900})));
		if (currentScreen == 7)
		{
			levelSelection->draw(window);
		}
		else if (currentScreen == 2)
		{
			gameplay->draw(window);
		}
		else if (currentScreen == 6)
		{
			settingsScreen->draw(window);
		}
	}
	window.display();
}

void VaultHeist::run()
{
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
