#include "LevelSelectionScreen.h"
#include "CampaignLevels.h"
#include "NumberToString.h"

// Initialize screen resources and selection state
LevelSelectionScreen::LevelSelectionScreen()
{
	// Load screen textures
	background.loadFromFile("assets/images/level_selection/campaign_background.png");
	button.loadFromFile("assets/images/level_selection/button.png");
	lockIcon.loadFromFile("assets/images/level_selection/lock.png");
	starIcon.loadFromFile("assets/images/level_selection/star.png");

	// Load the primary font or fallback font
	fontLoaded = font.openFromFile("assets/fonts/georgiab.ttf");

	if (!fontLoaded)
	{
		fontLoaded = font.openFromFile("assets/fonts/corbel.ttf");
	}

	// Initialize selection and navigation
	selectedAct = 0;
	selected = 0;
	hovered = -1;
	request = -1;
	progress = NULL;
}

// Connect the campaign save object
void LevelSelectionScreen::setProgress(CampaignSave* save)
{
	progress = save;
}

// Update the displayed feedback message
void LevelSelectionScreen::showMessage(const string& value)
{
	message = value;
}

// Draw a texture at the specified position and size
void LevelSelectionScreen::image(RenderWindow& window, const Texture& texture, Vector2f position, Vector2f size, Color tint)
{
	// Skip unloaded textures
	if (texture.getSize().x == 0 || texture.getSize().y == 0)
	{
		return;
	}

	Sprite sprite(texture);

	// Position, resize and tint the sprite
	sprite.setPosition(position);
	sprite.setScale({ size.x / texture.getSize().x, size.y / texture.getSize().y });
	sprite.setColor(tint);

	window.draw(sprite);
}

// Draw text fitted within the available width
void LevelSelectionScreen::fittedText(RenderWindow& window, const string& value, unsigned size, Vector2f position, Color color, float maxWidth, bool centered)
{
	// Skip rendering if no font is available
	if (!fontLoaded)
	{
		return;
	}

	Text label(font, value, size);

	// Apply text styling
	label.setFillColor(color);
	label.setOutlineColor(Color(22, 8, 35));
	label.setOutlineThickness(0.6f);

	FloatRect bounds = label.getLocalBounds();
	float scale = 1.0f;

	// Shrink text that exceeds the available width
	if (bounds.size.x > maxWidth && bounds.size.x > 0.0f)
	{
		scale = maxWidth / bounds.size.x;
	}

	label.setScale({ scale, scale });

	// Center the text around its position if required
	if (centered)
	{
		label.setOrigin({
			bounds.position.x + bounds.size.x / 2.0f,
			bounds.position.y + bounds.size.y / 2.0f
			});
	}

	label.setPosition(position);
	window.draw(label);
}

FloatRect LevelSelectionScreen::actBounds(int act) const
{
	return FloatRect({ 146.0f, 192.0f + 102.0f * act }, { 312.0f, 84.0f });
}

// Calculate the bounds of a level tile
FloatRect LevelSelectionScreen::tileBounds(int slot) const
{
	if (slot < 2)
	{
		return FloatRect({ 537.0f + 302.0f * slot, 275.0f }, { 287.0f, 126.0f });
	}

	int i = slot - 2;

	return FloatRect({ 510.0f + 243.0f * (i % 4), 461.0f + 145.0f * (i / 4) }, { 225.0f, 124.0f });
}

// Convert a display slot into a campaign level index
int LevelSelectionScreen::levelAtSlot(int slot) const
{
	// Top tiles contain the selected act's levels
	if (slot < 2)
	{
		return selectedAct * 2 + slot;
	}

	int index = slot - 2;

	// Skip levels already displayed in the top tiles
	if (index >= selectedAct * 2)
	{
		index += 2;
	}

	return index;
}

// Select a level and request gameplay if unlocked
void LevelSelectionScreen::activate(int index)
{
	selected = index;
	selectedAct = index / 2;

	// Allow only unlocked levels to start
	if (progress != NULL && progress->isUnlocked(index))
	{
		request = index;
		message = "";
	}
	else
	{
		message = "Complete the previous mission to unlock this level.";
	}
}

// Identify the level currently under the mouse
void LevelSelectionScreen::updateHover(Vector2f point)
{
	hovered = -1;

	for (int i = 0; i < 10; i++)
	{
		if (tileBounds(i).contains(point))
		{
			hovered = levelAtSlot(i);
			break;
		}
	}
}

// Handle mouse and keyboard input
void LevelSelectionScreen::handleEvent(const Event& event, RenderWindow& window)
{
	// Update hover when the mouse moves
	if (const Event::MouseMoved* mouse = event.getIf<Event::MouseMoved>())
	{
		updateHover(window.mapPixelToCoords(mouse->position));
	}

	// Handle mouse clicks
	if (const Event::MouseButtonPressed* mouse = event.getIf<Event::MouseButtonPressed>())
	{
		// Accept only left mouse clicks
		if (mouse->button != Mouse::Button::Left)
		{
			return;
		}

		Vector2f point = window.mapPixelToCoords(mouse->position);

		// Check the back button
		if (FloatRect({ 75.4f, 797.9f }, { 201.8f, 51.2f }).contains(point))
		{
			request = -2;
			return;
		}

		// Check act selection buttons
		for (int act = 0; act < 5; act++)
		{
			if (actBounds(act).contains(point))
			{
				selectedAct = act;
				selected = act * 2;
				hovered = -1;
				message = "";
				return;
			}
		}

		// Activate the clicked level
		updateHover(point);

		if (hovered >= 0)
		{
			activate(hovered);
		}
	}

	// Handle keyboard navigation
	if (const Event::KeyPressed* key = event.getIf<Event::KeyPressed>())
	{
		// Return to the main menu
		if (key->code == Keyboard::Key::Escape)
		{
			request = -2;
		}
		// Activate the selected level
		else if (key->code == Keyboard::Key::Enter)
		{
			activate(selected);
		}
		// Switch between acts with wraparound
		else if (key->code == Keyboard::Key::Up || key->code == Keyboard::Key::Down)
		{
			selectedAct = (selectedAct + (key->code == Keyboard::Key::Up ? 4 : 1)) % 5;
			selected = selectedAct * 2;
			message = "";
		}
		// Switch between the selected act's two levels
		else if (key->code == Keyboard::Key::Left || key->code == Keyboard::Key::Right)
		{
			selected = selectedAct * 2 + (1 - selected % 2);
			message = "";
		}
	}
}

// Return and clear the pending navigation request
int LevelSelectionScreen::takeRequest()
{
	int result = request;
	request = -1;

	return result;
}

// Draw a highlight inside the existing button border
void LevelSelectionScreen::highlight(RenderWindow& window, FloatRect bounds, Color color)
{
	ConvexShape shape(8);

	float w = bounds.size.x;
	float h = bounds.size.y;
	float c = 20.0f;

	// Match the clipped corners of the artwork
	shape.setPoint(0, { c, 0 });
	shape.setPoint(1, { w - c, 0 });
	shape.setPoint(2, { w, c });
	shape.setPoint(3, { w, h - c });
	shape.setPoint(4, { w - c, h });
	shape.setPoint(5, { c, h });
	shape.setPoint(6, { 0, h - c });
	shape.setPoint(7, { 0, c });

	shape.setPosition(bounds.position);

	// Draw the outline inward
	shape.setFillColor(Color(color.r, color.g, color.b, 20));
	shape.setOutlineColor(color);
	shape.setOutlineThickness(-2.0f);

	window.draw(shape);
}

// Render the complete level selection screen
void LevelSelectionScreen::draw(RenderWindow& window)
{
	// Mission and act titles
	const char* names[10] = {
		"Map the City",
		"Scout the Districts",
		"Fastest Escape",
		"Toll Trap",
		"Build the Tunnel",
		"Power the District",
		"Schedule the Heist",
		"Crew Assignment",
		"Find the Weak Point",
		"Escape Capacity"
	};

	const char* acts[5] = {
		"Exploring the City",
		"The Escape Route",
		"Connecting the City",
		"The Master Plan",
		"The Final Escape"
	};

	// Draw the campaign background
	image(window, background, { 0, 0 }, { 1600, 900 });

	// Retrieve the current mouse position
	Vector2f mouse = window.mapPixelToCoords(Mouse::getPosition(window));

	// Draw act selection and hover effects
	for (int act = 0; act < 5; act++)
	{
		FloatRect bounds = actBounds(act);
		bool actHovered = window.hasFocus() && bounds.contains(mouse);

		if (act == selectedAct)
		{
			// Preserve the turquoise selection outline
			highlight(window, bounds, Color(55, 235, 185));
		}
		else if (actHovered)
		{
			// Warm golden hover matching the Back button
			highlight(window, bounds, Color(255, 210, 150));
		}
	}

	fittedText(window, string("Act ") + intToString(selectedAct + 1) + ": " + acts[selectedAct], 25, { 825, 218 }, Color(65, 34, 22), 570, true);

	// Draw all ten level tiles
	for (int slot = 0; slot < 10; slot++)
	{
		int index = levelAtSlot(slot);
		FloatRect r = tileBounds(slot);

		// Calculate the tile's horizontal center
		float x = r.position.x + r.size.x / 2.0f;
		float y = r.position.y;

		// Retrieve the level's unlock status
		bool unlocked = progress != NULL && progress->isUnlocked(index);

		// Highlight selected and hovered levels
		if (index == selected || index == hovered)
		{
			highlight(window, r, unlocked ? Color(55, 235, 185) : Color(160, 140, 165));
		}

		// Dim the text of locked levels
		Color ink = unlocked ? Color(255, 235, 190) : Color(185, 170, 190);

		// Draw level number and mission title
		fittedText(window, intToString(index / 2 + 1) + "." + intToString(index % 2 + 1), 28, { x, y + 27 }, ink, r.size.x - 20, true);
		fittedText(window, names[index], 19, { x, y + 59 }, ink, r.size.x - 24, true);

		// Display a lock or the earned star rating
		if (!unlocked)
		{
			image(window, lockIcon, { x - 15, y + 80 }, { 30, 30 });
		}
		else
		{
			for (int i = 0; i < 3; i++)
			{
				image(window, starIcon, { x - 45 + 31.0f * i, y + 80 }, { 28, 28 }, i < progress->getStars(index) ? Color::White : Color(95, 80, 100));
			}
		}
	}

	// Detect hover over the back button
	bool backHovered = window.hasFocus() && FloatRect({ 75.4f, 797.9f }, { 201.8f, 51.2f }).contains(window.mapPixelToCoords(Mouse::getPosition(window)));

	// Draw the back button and its label
	image(window, button, { 65, 790 }, { 220, 65 }, backHovered ? Color(255, 210, 150) : Color::White);
	fittedText(window, "BACK", 24, { 176.3f, 823.5f }, backHovered ? Color(255, 248, 220) : Color(255, 225, 150), 180, true);

	// Retrieve campaign completion statistics
	int cleared = progress == NULL ? 0 : progress->getClearedCount();
	int stars = progress == NULL ? 0 : progress->getTotalStars();

	// Display campaign progress and feedback
	fittedText(window, intToString(cleared) + " / 10 Missions Cleared     |     " + intToString(stars) + " / 30 Stars", 23, { 850, 815 }, Color(255, 225, 150), 850, true);
	fittedText(window, message, 19, { 850, 765 }, Color(255, 180, 150), 950, true);
}