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
	bool showingGuide = false;
	int guidePage = 0;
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

	// Writes "music effects muted fullscreen" to escape_settings.txt
	void save() const
	{
		std::ofstream file("escape_settings.txt");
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
	// Loads the background and font, reads escape_settings.txt if it exists, and applies it
	SettingsScreen(AudioManager* manager, bool initialFullscreen) : background(NULL), fontLoaded(false), audio(manager),
		musicVolume(28), effectsVolume(65), muted(false), fullscreen(initialFullscreen),
		backRequested(false), showingControls(false), displayChangeRequested(false), dragging(0), selected(0)
	{
		if (backgroundTexture.loadFromFile("assets/images/backgrounds/settings.png"))
		{
			background = new sf::Sprite(backgroundTexture);
		}

		fontLoaded = font.openFromFile("assets/fonts/georgiab.ttf");

		std::ifstream file("escape_settings.txt");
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
		showingGuide = false;
		guidePage = 0;
	}

	void openControls()
	{
		open();
		showingControls = true;
	}

	// The main-menu guide uses the same background, but has its own content.
	void openGuide()
	{
		openControls();
		showingGuide = true;
	}

	void helpButton(sf::RenderWindow& window, const std::string& text, float x, float width)
	{
		sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
		bool hover = inside(mouse.x, mouse.y, x, 745, width, 57);
		rectangle(window, x, 745, width, 57, hover ? sf::Color(46, 116, 115, 235) : sf::Color(25, 68, 77, 235), sf::Color(195, 151, 71));
		label(window, text, 23, x + width / 2, 762, sf::Color(248, 222, 161), true);
	}

	void helpSection(sf::RenderWindow& window, float x, float y, const std::string& heading,
		const std::string& first, const std::string& second, const std::string& third, const std::string& fourth)
	{
		rectangle(window, x, y, 550, 220, sf::Color(17, 34, 45, 220), sf::Color(195, 151, 71));
		label(window, heading, 25, x + 20, y + 17, sf::Color(246, 210, 130));
		label(window, first, 19, x + 20, y + 66, sf::Color(233, 218, 183));
		label(window, second, 19, x + 20, y + 99, sf::Color(233, 218, 183));
		label(window, third, 19, x + 20, y + 132, sf::Color(233, 218, 183));
		label(window, fourth, 19, x + 20, y + 165, sf::Color(233, 218, 183));
	}

	void drawControls(sf::RenderWindow& window)
	{
		rectangle(window, 185, 70, 1230, 760, sf::Color(5, 22, 32, 221), sf::Color(195, 151, 71));
		label(window, showingGuide ? "HOW TO PLAY" : "GAME CONTROLS", 43, 800, 95, sf::Color(246, 210, 130), true);
		if (!showingGuide)
		{
			helpSection(window, 230, 190, "CAMPAIGN", "Left click - Select a chest, edge or answer", "Submit - Confirm an answer when shown", "Restart - Reset the current mission", "Back / Esc - Return to level selection");
			helpSection(window, 820, 190, "ALGORITHM CONTROLS", "Step - Advance one operation", "Run - Start automatic execution", "Pause - Stop automatic execution", "Click a chest or edge for manual play");
			helpSection(window, 230, 440, "MAIN MENU", "Up / Down - Select an option", "Enter - Activate the selected option", "Left click - Activate a menu option", "Click an unlocked mission to enter");
			helpSection(window, 820, 440, "SETTINGS", "Up / Down - Select a setting", "Left / Right - Adjust selected volume", "Enter / Space - Activate selected setting", "Drag sliders to adjust audio volume");
			helpButton(window, "BACK TO SETTINGS", 635, 330);
			return;
		}
		if (guidePage == 0)
		{
			helpSection(window, 230, 190, "01  YOUR OBJECTIVE", "Escape through the city network.", "Chests represent districts (vertices).", "Streets represent connections (edges).", "Arrows show one-way travel directions.");
			helpSection(window, 820, 190, "02  PLAY A MISSION", "Choose an unlocked mission in the campaign.", "Read the objective in the mission panel.", "Select chests, streets or answers as requested.", "Inspect the records panel after each choice.");
			helpSection(window, 230, 440, "03  HEAT AND PROGRESS", "Wrong choices increase heat.", "In route travel, edge costs also add heat.", "Reaching the heat limit ends the attempt.", "Clear missions to unlock the next mission.");
			helpSection(window, 820, 440, "04  STARS AND ASSISTANCE", "No mistakes: 3 stars; one mistake: 2.", "More mistakes: 1 star if you still succeed.", "Step caps stars at 2; Run caps stars at 1.", "Restart resets heat, progress and assistance.");
		}
		else if (guidePage == 1)
		{
			helpSection(window, 230, 190, "1.1  MAP THE CITY", "Inspect vertices, edges and neighbours.", "Use the list, matrix and edge-list tabs.", "Select the requested chests or answer.", "Press Submit to check your selection.");
			helpSection(window, 820, 190, "1.2  SCOUT THE DISTRICTS", "BFS: visit neighbours using a FIFO queue.", "DFS: explore deeply before backtracking.", "Count connected groups of vertices.", "Identify whether an undirected cycle exists.");
			helpSection(window, 230, 440, "2.1  FASTEST ESCAPE", "Pick the closest unsettled vertex.", "Inspect updated tentative distances.", "Then follow the shortest route to the exit.", "Travel costs add heat only during travel.");
			helpSection(window, 820, 440, "2.2  TOLL TRAP", "Select edges in numbered order each pass.", "Relax: update a distance if a route is shorter.", "After V-1 passes, check for a negative cycle.", "Negative weights never reduce your heat.");
		}
		else if (guidePage == 2)
		{
			helpSection(window, 230, 190, "3.1  BUILD THE TUNNEL", "Consider edges from lowest weight upward.", "Accept edges joining different components.", "Reject edges that would create a cycle.", "Build a minimum spanning tree (Kruskal).");
			helpSection(window, 820, 190, "3.2  POWER THE DISTRICT", "Start from the specified vertex (Prim).", "Choose the cheapest edge leaving the tree.", "Add its new vertex and repeat.", "Connect all vertices at minimum total cost.");
			helpSection(window, 230, 440, "4.1  SCHEDULE THE HEIST", "Choose vertices with zero remaining indegree.", "Remove their outgoing dependencies.", "Repeat to obtain a valid topological order.", "Report a cycle if no valid order exists.");
			helpSection(window, 820, 440, "4.2  CREW ASSIGNMENT", "Assign each vertex to one of two groups.", "Neighbours must belong to different groups.", "Click chests to cycle between teams.", "In round 2, select an odd cycle as proof.");
		}
		else
		{
			helpSection(window, 230, 190, "5.1  FIND THE WEAK POINT", "Find vertices whose removal splits a group.", "These are called articulation points.", "Find edges whose removal splits a group.", "These are called bridges.");
			helpSection(window, 820, 190, "5.2  ESCAPE CAPACITY", "Find a shortest residual path from S to T.", "Send flow up to its smallest residual capacity.", "Update forward and reverse residual edges.", "Verify maximum flow equals minimum cut.");
			helpSection(window, 230, 440, "GUIDED EXECUTION", "Step performs one algorithm operation.", "Run animates successive operations.", "Pause lets you inspect the current state.", "Use manual play to aim for three stars.");
			helpSection(window, 820, 440, "CAMPAIGN STATUS", "All five acts are playable.", "Complete missions to unlock the next.", "Use the result panel to review your outcome.", "Retry or choose the next unlocked mission.");
		}
		label(window, "PAGE " + intToString(guidePage + 1) + " / 4", 20, 800, 695, sf::Color(246, 210, 130), true);
		if (guidePage > 0)
		{
			helpButton(window, "PREVIOUS", 270, 250);
		}
		helpButton(window, "BACK TO MENU", 635, 330);
		if (guidePage < 3)
		{
			helpButton(window, "NEXT", 1080, 250);
		}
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
				else if (showingGuide && key->code == sf::Keyboard::Key::Left && guidePage > 0)
				{
					guidePage--;
				}
				else if (showingGuide && key->code == sf::Keyboard::Key::Right && guidePage < 3)
				{
					guidePage++;
				}
			}
			if (const sf::Event::MouseButtonPressed* mouse = event.getIf<sf::Event::MouseButtonPressed>())
			{
				sf::Vector2f point = window.mapPixelToCoords(mouse->position);
				if (mouse->button == sf::Mouse::Button::Left)
				{
					if (inside(point.x, point.y, 635, 745, 330, 57))
					{
						showingControls = false;
					}
					else if (showingGuide && guidePage > 0 && inside(point.x, point.y, 270, 745, 250, 57))
					{
						guidePage--;
					}
					else if (showingGuide && guidePage < 3 && inside(point.x, point.y, 1080, 745, 250, 57))
					{
						guidePage++;
					}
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
