#pragma once
#include "NumberToString.h"
#include <SFML/Graphics.hpp>
#include <fstream>
#include <string>
#include "AudioManager.h"

// Settings screen: fixed 1600x900 coordinates, like the campaign screens.
// Uses only basic C++ types and SFML 3 (no enums, array, or memory).
class SettingsScreen
{
private:
	sf::Texture backgroundTexture;
	sf::Sprite* background;
	sf::Font font;
	bool fontLoaded;
	AudioManager* audio;
	int musicVolume;
	int effectsVolume;
	bool muted;
	bool fullscreen;
	bool backRequested;
	bool showingControls;
	bool displayChangeRequested;
	int dragging; // 0 none, 1 music, 2 effects
	int selected; // 0 music, 1 effects, 2 mute, 3 fullscreen, 4 reset, 5 back, 6 show controls

	// Keeps a volume between 0 and 100
	static int clampPercent(int value)
	{
		if (value < 0)
		{
			return 0;
		}
		if (value > 100)
		{
			return 100;
		}
		return value;
	}

	// Writes "music effects muted fullscreen" to vault_settings.txt
	void save() const
	{
		std::ofstream file("vault_settings.txt");
		if (file)
		{
			file << musicVolume << ' ' << effectsVolume << ' ' << muted << ' ' << fullscreen << '\n';
		}
	}

	// Sends the current volumes and mute state to the audio manager, then saves
	void apply()
	{
		if (audio)
		{
			audio->setMusicVolume((float)musicVolume);
			audio->setEffectsVolume((float)effectsVolume);
			audio->setMuted(muted);
		}
		save();
	}

	// Restores the default audio settings (fullscreen is not changed)
	void resetDefaults()
	{
		musicVolume = 28;
		effectsVolume = 65;
		muted = false;
		apply();
	}

	// True if point (x, y) is inside the rectangle
	static bool inside(float x, float y, float left, float top, float width, float height)
	{
		return x >= left && x <= left + width && y >= top && y <= top + height;
	}

	// Sets a volume from the mouse x position on a slider (1 = music, 2 = effects)
	void slider(int which, float x)
	{
		int value = (int)((x - 635.0f) * 100.0f / 365.0f + 0.5f);
		value = clampPercent(value);

		if (which == 1)
		{
			musicVolume = value;
		}
		else
		{
			effectsVolume = value;
		}
		apply();
	}

	// Draws one line of text, optionally centred horizontally on x
	void label(sf::RenderWindow& window, const std::string& value, unsigned size, float x, float y, sf::Color color, bool centered = false)
	{
		if (!fontLoaded)
		{
			return;
		}

		sf::Text text(font, sf::String(value), size);
		text.setFillColor(color);

		if (centered)
		{
			sf::FloatRect bounds = text.getLocalBounds();
			text.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y });
		}

		text.setPosition({ x, y });
		window.draw(text);
	}

	// Draws a filled rectangle, with a 2px outline if an outline colour is given
	void rectangle(sf::RenderWindow& window, float x, float y, float w, float h, sf::Color fill, sf::Color outline = sf::Color::Transparent)
	{
		sf::RectangleShape r({ w, h });
		r.setPosition({ x, y });
		r.setFillColor(fill);
		r.setOutlineColor(outline);

		if (outline == sf::Color::Transparent)
		{
			r.setOutlineThickness(0.0f);
		}
		else
		{
			r.setOutlineThickness(2.0f);
		}
		window.draw(r);
	}

	// Draws a volume slider with its knob, percentage and selection marker
	void drawSlider(sf::RenderWindow& window, int index, int value, float y)
	{
		rectangle(window, 635, y, 365, 9, sf::Color(17, 34, 45, 240), sf::Color(153, 117, 57));
		rectangle(window, 635, y, 365.0f * value / 100.0f, 9, sf::Color(38, 207, 200));

		sf::CircleShape knob(12.0f);
		knob.setOrigin({ 12, 12 });
		knob.setPosition({ 635.0f + 365.0f * value / 100.0f, y + 4.5f });
		knob.setFillColor(sf::Color(239, 199, 103));
		window.draw(knob);

		label(window, intToString(value) + "%", 24, 1025, y - 15, sf::Color(255, 227, 168));

		if (selected == index)
		{
			rectangle(window, 532, y - 10, 5, 30, sf::Color(38, 207, 200));
		}
	}

public:
	// Loads the background and font, reads vault_settings.txt if it exists, and applies it
	SettingsScreen(AudioManager* manager, bool initialFullscreen) : background(NULL), fontLoaded(false), audio(manager),
		musicVolume(28), effectsVolume(65), muted(false), fullscreen(initialFullscreen),
		backRequested(false), showingControls(false), displayChangeRequested(false), dragging(0), selected(0)
	{
		if (backgroundTexture.loadFromFile("assets/images/backgrounds/settings.png"))
		{
			background = new sf::Sprite(backgroundTexture);
		}

		fontLoaded = font.openFromFile("assets/fonts/georgiab.ttf");

		std::ifstream file("vault_settings.txt");
		if (file)
		{
			int m = 28;
			int e = 65;
			int mu = 0;
			int fs = 0;
			if (initialFullscreen)
			{
				fs = 1;
			}

			if (file >> m >> e >> mu >> fs)
			{
				musicVolume = clampPercent(m);
				effectsVolume = clampPercent(e);
				muted = mu != 0;
				fullscreen = fs != 0;
			}
		}
		apply();
	}

	// Frees the background sprite
	~SettingsScreen()
	{
		delete background;
	}

	// True while the controls page is shown
	bool isShowingControls() const
	{
		return showingControls;
	}

	// True if the player chose fullscreen
	bool wantsFullscreen() const
	{
		return fullscreen;
	}

	// Returns true once after the fullscreen setting changed
	bool takeDisplayChange()
	{
		bool result = displayChangeRequested;
		displayChangeRequested = false;
		return result;
	}

	// Returns true once after the player asked to go back
	bool takeBack()
	{
		bool result = backRequested;
		backRequested = false;
		return result;
	}

	// Called when the screen opens: clears requests and shows the settings page
	void open()
	{
		backRequested = false;
		dragging = 0;
		showingControls = false;
	}

	// Draws the full-screen list of game controls
	void drawControls(sf::RenderWindow& window)
	{
		rectangle(window, 185, 70, 1230, 760, sf::Color(5, 22, 32, 246), sf::Color(195, 151, 71));
		label(window, "GAME CONTROLS", 43, 800, 95, sf::Color(246, 210, 130), true);
		label(window, "GENERAL & CAMPAIGN", 25, 260, 170, sf::Color(40, 213, 203));
		label(window, "Left Mouse Click  -  Select chests, nodes, buttons", 20, 260, 215, sf::Color(233, 218, 183));
		label(window, "Esc  -  Back / leave current screen", 20, 260, 250, sf::Color(233, 218, 183));
		label(window, "Z  -  Undo last campaign input", 20, 260, 285, sf::Color(233, 218, 183));
		label(window, "F5  -  Start / exit campaign replay", 20, 260, 320, sf::Color(233, 218, 183));
		label(window, "Replay: Space  -  Pause / resume", 20, 260, 355, sf::Color(233, 218, 183));
		label(window, "Replay: Left / Right  -  Step through actions", 20, 260, 390, sf::Color(233, 218, 183));
		label(window, "CAMPAIGN LEVEL-SPECIFIC", 25, 260, 460, sf::Color(40, 213, 203));
		label(window, "1-4  -  Choose answer (where offered)", 20, 260, 505, sf::Color(233, 218, 183));
		label(window, "L / R  -  Choose left / right tree path", 20, 260, 540, sf::Color(233, 218, 183));
		label(window, "P / O  -  Preorder / postorder reconstruction", 20, 260, 575, sf::Color(233, 218, 183));
		label(window, "A  -  Auto option (supported level)", 20, 260, 610, sf::Color(233, 218, 183));
		label(window, "Space  -  Advance supported tree / heap steps", 20, 260, 645, sf::Color(233, 218, 183));
		label(window, "Enter  -  Confirm input (supported level)", 20, 260, 680, sf::Color(233, 218, 183));
		label(window, "ENDLESS & SANDBOX", 25, 865, 170, sf::Color(40, 213, 203));
		label(window, "Endless: 1-5  -  Choose answer", 20, 865, 215, sf::Color(233, 218, 183));
		label(window, "Endless: Enter  -  Start / submit name", 20, 865, 250, sf::Color(233, 218, 183));
		label(window, "Endless: Click  -  Choose answer", 20, 865, 285, sf::Color(233, 218, 183));
		label(window, "Sandbox: Click  -  Select operations", 20, 865, 355, sf::Color(233, 218, 183));
		label(window, "Sandbox: Enter  -  Insert focused value", 20, 865, 390, sf::Color(233, 218, 183));
		label(window, "Sandbox: Space  -  Next heap step", 20, 865, 425, sf::Color(233, 218, 183));
		label(window, "SETTINGS", 25, 865, 505, sf::Color(40, 213, 203));
		label(window, "Up / Down  -  Select setting", 20, 865, 550, sf::Color(233, 218, 183));
		label(window, "Left / Right  -  Change volume", 20, 865, 585, sf::Color(233, 218, 183));
		label(window, "Enter / Space  -  Activate setting", 20, 865, 620, sf::Color(233, 218, 183));
		rectangle(window, 635, 745, 330, 57, sf::Color(25, 80, 82, 240), sf::Color(195, 151, 71));
		label(window, "BACK TO SETTINGS", 24, 800, 760, sf::Color(248, 222, 161), true);
	}

	// Mouse and keyboard input for the settings page and the controls page
	void handleEvent(const sf::Event& event, sf::RenderWindow& window)
	{
		if (showingControls)
		{
			if (const sf::Event::KeyPressed* key = event.getIf<sf::Event::KeyPressed>())
			{
				if (key->code == sf::Keyboard::Key::Escape || key->code == sf::Keyboard::Key::Enter || key->code == sf::Keyboard::Key::Space)
				{
					showingControls = false;
				}
			}
			if (const sf::Event::MouseButtonPressed* mouse = event.getIf<sf::Event::MouseButtonPressed>())
			{
				sf::Vector2f point = window.mapPixelToCoords(mouse->position);
				if (mouse->button == sf::Mouse::Button::Left && inside(point.x, point.y, 635, 745, 330, 57))
				{
					showingControls = false;
				}
			}
			return;
		}

		if (const sf::Event::MouseButtonReleased* mouse = event.getIf<sf::Event::MouseButtonReleased>())
		{
			if (mouse->button == sf::Mouse::Button::Left)
			{
				dragging = 0;
			}
		}

		if (const sf::Event::MouseMoved* mouse = event.getIf<sf::Event::MouseMoved>())
		{
			sf::Vector2f point = window.mapPixelToCoords(mouse->position);
			if (dragging)
			{
				slider(dragging, point.x);
			}
			else if (inside(point.x, point.y, 520, 300, 560, 75))
			{
				selected = 0;
			}
			else if (inside(point.x, point.y, 520, 400, 560, 75))
			{
				selected = 1;
			}
			else if (inside(point.x, point.y, 520, 505, 560, 55))
			{
				selected = 2;
			}
			else if (inside(point.x, point.y, 520, 575, 560, 55))
			{
				selected = 3;
			}
			else if (inside(point.x, point.y, 520, 675, 270, 70))
			{
				selected = 4;
			}
			else if (inside(point.x, point.y, 820, 675, 270, 70))
			{
				selected = 5;
			}
			else if (inside(point.x, point.y, 620, 755, 360, 50))
			{
				selected = 6;
			}
		}

		if (const sf::Event::MouseButtonPressed* mouse = event.getIf<sf::Event::MouseButtonPressed>())
		{
			if (mouse->button != sf::Mouse::Button::Left)
			{
				return;
			}

			sf::Vector2f point = window.mapPixelToCoords(mouse->position);
			if (inside(point.x, point.y, 620, 315, 410, 42))
			{
				selected = 0;
				dragging = 1;
				slider(1, point.x);
			}
			else if (inside(point.x, point.y, 620, 415, 410, 42))
			{
				selected = 1;
				dragging = 2;
				slider(2, point.x);
			}
			else if (inside(point.x, point.y, 520, 505, 560, 55))
			{
				selected = 2;
				muted = !muted;
				apply();
			}
			else if (inside(point.x, point.y, 520, 575, 560, 55))
			{
				selected = 3;
				fullscreen = !fullscreen;
				displayChangeRequested = true;
				save();
			}
			else if (inside(point.x, point.y, 520, 675, 270, 70))
			{
				selected = 4;
				resetDefaults();
			}
			else if (inside(point.x, point.y, 820, 675, 270, 70))
			{
				selected = 5;
				backRequested = true;
			}
			else if (inside(point.x, point.y, 620, 755, 360, 50))
			{
				selected = 6;
				showingControls = true;
			}
		}

		if (const sf::Event::KeyPressed* key = event.getIf<sf::Event::KeyPressed>())
		{
			if (key->code == sf::Keyboard::Key::Escape)
			{
				backRequested = true;
				return;
			}
			if (key->code == sf::Keyboard::Key::Up)
			{
				selected = (selected + 6) % 7;
			}
			if (key->code == sf::Keyboard::Key::Down)
			{
				selected = (selected + 1) % 7;
			}
			if (key->code == sf::Keyboard::Key::Left || key->code == sf::Keyboard::Key::Right)
			{
				int step = -5;
				if (key->code == sf::Keyboard::Key::Right)
				{
					step = 5;
				}

				if (selected == 0)
				{
					musicVolume = clampPercent(musicVolume + step);
				}
				if (selected == 1)
				{
					effectsVolume = clampPercent(effectsVolume + step);
				}
				apply();
			}
			if (key->code == sf::Keyboard::Key::Enter || key->code == sf::Keyboard::Key::Space)
			{
				if (selected == 2)
				{
					muted = !muted;
					apply();
				}
				if (selected == 3)
				{
					fullscreen = !fullscreen;
					displayChangeRequested = true;
					save();
				}
				if (selected == 4)
				{
					resetDefaults();
				}
				if (selected == 5)
				{
					backRequested = true;
				}
				if (selected == 6)
				{
					showingControls = true;
				}
			}
		}
	}

	// Draws the background and either the settings panel or the controls page
	void draw(sf::RenderWindow& window)
	{
		if (background)
		{
			background->setPosition({ 0, 0 });
			sf::Vector2u size = backgroundTexture.getSize();
			background->setScale({ 1600.0f / size.x, 900.0f / size.y });
			window.draw(*background);
		}

		if (showingControls)
		{
			drawControls(window);
			return;
		}

		rectangle(window, 445, 140, 710, 700, sf::Color(5, 22, 32, 221), sf::Color(195, 151, 71));
		label(window, "VAULT SETTINGS", 49, 800, 165, sf::Color(246, 210, 130), true);
		label(window, "MUSIC VOLUME", 26, 540, 282, sf::Color(233, 218, 183));
		drawSlider(window, 0, musicVolume, 329);
		label(window, "SOUND EFFECTS", 26, 540, 382, sf::Color(233, 218, 183));
		drawSlider(window, 1, effectsVolume, 429);

		label(window, "MUTE ALL AUDIO", 25, 540, 512, sf::Color(233, 218, 183));
		if (muted)
		{
			label(window, "ON", 25, 992, 512, sf::Color(40, 213, 203));
		}
		else
		{
			label(window, "OFF", 25, 992, 512, sf::Color(246, 210, 130));
		}

		label(window, "FULLSCREEN", 25, 540, 582, sf::Color(233, 218, 183));
		if (fullscreen)
		{
			label(window, "ON", 25, 992, 582, sf::Color(40, 213, 203));
		}
		else
		{
			label(window, "OFF", 25, 992, 582, sf::Color(246, 210, 130));
		}

		sf::Color normalButton(25, 68, 77, 235);
		sf::Color selectedButton(46, 116, 115, 235);
		sf::Color buttonOutline(195, 151, 71);

		sf::Color resetFill = normalButton;
		if (selected == 4)
		{
			resetFill = selectedButton;
		}
		rectangle(window, 520, 675, 270, 65, resetFill, buttonOutline);

		sf::Color backFill = normalButton;
		if (selected == 5)
		{
			backFill = selectedButton;
		}
		rectangle(window, 820, 675, 270, 65, backFill, buttonOutline);

		label(window, "RESET AUDIO", 24, 655, 692, sf::Color(248, 222, 161), true);
		label(window, "BACK", 26, 955, 692, sf::Color(248, 222, 161), true);

		sf::Color controlsFill = normalButton;
		if (selected == 6)
		{
			controlsFill = selectedButton;
		}
		rectangle(window, 620, 755, 360, 50, controlsFill, buttonOutline);
		label(window, "SHOW CONTROLS", 24, 800, 767, sf::Color(248, 222, 161), true);
	}
};
