#include "LeaderboardScreen.h"
#include "NumberToString.h"

using namespace sf;
using namespace std;

// Loads the campaign font, background and parchment panel
LeaderboardScreen::LeaderboardScreen()
{
	bool fontLoaded = font.openFromFile("assets/fonts/corbel.ttf");
	if (!fontLoaded)
	{
		fontLoaded = font.openFromFile("assets/fonts/georgiab.ttf");
	}

	backgroundLoaded = backgroundTexture.loadFromFile("assets/images/backgrounds/act1.png");
	logLoaded = logTexture.loadFromFile("assets/images/ui/action_log_panel.png");

	leaderboardPath = "data/leaderboard.txt";
}

void LeaderboardScreen::setLeaderboardPath(const string& path)
{
	leaderboardPath = path;
}

// Reloads the board from the file (a missing file shows an empty board)
void LeaderboardScreen::open()
{
	board.load(leaderboardPath);
}

int LeaderboardScreen::getEntryCount() const
{
	return board.size();
}

// m:ss
string LeaderboardScreen::timeText(int seconds) const
{
	int secondsPart = seconds % 60;
	string padding = "";

	if (secondsPart < 10)
	{
		padding = "0";
	}
	return intToString(seconds / 60) + ":" + padding + intToString(secondsPart);
}

// 1st, 2nd, 3rd, 4th ... 10th
string LeaderboardScreen::rankText(int rank) const
{
	if (rank == 1)
	{
		return "1st";
	}
	if (rank == 2)
	{
		return "2nd";
	}
	if (rank == 3)
	{
		return "3rd";
	}
	return intToString(rank) + "th";
}

// Draws a texture stretched to a rectangle (same as GameplayScreen::drawImage)
void LeaderboardScreen::drawImage(RenderTarget& target, const Texture& texture, Vector2f position, Vector2f size) const
{
	Vector2u original = texture.getSize();

	if (original.x == 0 || original.y == 0)
	{
		return;
	}

	Sprite sprite(texture);
	sprite.setPosition(position);
	sprite.setScale({ size.x / original.x, size.y / original.y });
	target.draw(sprite);
}

// Plain text, top-left at position
void LeaderboardScreen::drawText(RenderTarget& target, const string& value, unsigned int size,
	Vector2f position, Color color, bool bold) const
{
	Text text(font, value, size);

	if (bold)
	{
		text.setStyle(Text::Bold);
	}

	text.setFillColor(color);
	text.setPosition(position);
	target.draw(text);
}

// Text centred on a point
void LeaderboardScreen::drawCenteredText(RenderTarget& target, const string& value, unsigned int size,
	Vector2f center, Color color, bool bold) const
{
	Text text(font, value, size);

	if (bold)
	{
		text.setStyle(Text::Bold);
	}

	text.setFillColor(color);

	FloatRect bounds = text.getLocalBounds();
	text.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
	text.setPosition(center);
	target.draw(text);
}

// Text whose right edge is at rightTop.x (numbers line up in their column)
void LeaderboardScreen::drawRightText(RenderTarget& target, const string& value, unsigned int size,
	Vector2f rightTop, Color color, bool bold) const
{
	Text text(font, value, size);

	if (bold)
	{
		text.setStyle(Text::Bold);
	}

	text.setFillColor(color);

	FloatRect bounds = text.getLocalBounds();
	text.setOrigin({ bounds.position.x + bounds.size.x, 0.0f });
	text.setPosition(rightTop);
	target.draw(text);
}

// Background, title, and the parchment table: rank, name, score, time, rounds
void LeaderboardScreen::draw(RenderTarget& target)
{
	if (backgroundLoaded)
	{
		drawImage(target, backgroundTexture, { 0.0f, 0.0f }, { 1600.0f, 900.0f });
	}
	else
	{
		RectangleShape background({ 1600.0f, 900.0f });
		background.setFillColor(Color(30, 21, 53));
		target.draw(background);
	}

	// Campaign-style title plaques. The leaderboard title sits at the top right.
	RectangleShape gameTitleBox({ 360.0f, 76.0f });
	gameTitleBox.setPosition({ 18.0f, 14.0f });
	// A subtle gold highlight appears when the cursor moves over this plaque.
	bool gameTitleBoxHovered = false;
	if (const RenderWindow* titleWindow = dynamic_cast<const RenderWindow*>(&target))
	{
		Vector2f titleMouse = titleWindow->mapPixelToCoords(Mouse::getPosition(*titleWindow));
		gameTitleBoxHovered = gameTitleBox.getGlobalBounds().contains(titleMouse);
	}
	gameTitleBox.setFillColor(gameTitleBoxHovered ? Color(83, 39, 103, 245) : Color(55, 16, 70, 235));
	gameTitleBox.setOutlineColor(gameTitleBoxHovered ? Color(255, 225, 130) : Color(227, 153, 57));
	gameTitleBox.setOutlineThickness(gameTitleBoxHovered ? 4.0f : 3.0f);
	target.draw(gameTitleBox);

	RectangleShape modeTitleBox({ 570.0f, 76.0f });
	modeTitleBox.setPosition({ 1008.0f, 14.0f });
	// A subtle gold highlight appears when the cursor moves over this plaque.
	bool modeTitleBoxHovered = false;
	if (const RenderWindow* titleWindow = dynamic_cast<const RenderWindow*>(&target))
	{
		Vector2f titleMouse = titleWindow->mapPixelToCoords(Mouse::getPosition(*titleWindow));
		modeTitleBoxHovered = modeTitleBox.getGlobalBounds().contains(titleMouse);
	}
	modeTitleBox.setFillColor(modeTitleBoxHovered ? Color(83, 39, 103, 245) : Color(55, 16, 70, 235));
	modeTitleBox.setOutlineColor(modeTitleBoxHovered ? Color(255, 225, 130) : Color(227, 153, 57));
	modeTitleBox.setOutlineThickness(modeTitleBoxHovered ? 4.0f : 3.0f);
	target.draw(modeTitleBox);

	drawCenteredText(target, "VAULT HEIST", 35, { 198.0f, 42.0f }, Color(255, 213, 120), true);
	drawCenteredText(target, "Esc = menu", 15, { 198.0f, 72.0f }, Color(220, 200, 235), false);
	drawCenteredText(target, "LEADERBOARD", 32, { 1293.0f, 52.0f }, Color(255, 226, 165), true);

	// One large parchment panel (the campaign action-log image, stretched)
	if (logLoaded)
	{
		drawImage(target, logTexture, { 330.0f, 110.0f }, { 940.0f, 760.0f });
	}

	drawCenteredText(target, "TOP 10 THIEVES", 30, { 830.0f, 263.0f }, Color(255, 226, 171), true);

	Color ink(65, 39, 31);
	Color headInk(120, 72, 40);
	// Columns stay inside the parchment's inner border (about x 455 - 1145).
	// ROUNDS ends at 1108 so its heading clears the top-right corner decoration (bug B1-05).
	float rankX = 470.0f;
	float nameX = 585.0f;
	float scoreRight = 925.0f;
	float timeRight = 1010.0f;
	float roundsRight = 1108.0f;
	float headerY = 326.0f;
	float lineX = 458.0f;
	float lineWidth = 684.0f;

	if (board.size() == 0)
	{
		drawCenteredText(target, "No scores yet - play Endless mode", 28, { 800.0f, 540.0f }, ink, true);
		return;
	}

	drawText(target, "RANK", 18, { rankX + 30.0f, headerY }, headInk, true);
	drawText(target, "NAME", 18, { nameX, headerY }, headInk, true);
	drawRightText(target, "SCORE", 18, { scoreRight, headerY }, headInk, true);
	drawRightText(target, "TIME", 18, { timeRight, headerY }, headInk, true);
	drawRightText(target, "ROUNDS", 18, { roundsRight, headerY }, headInk, true);

	RectangleShape headerLine({ lineWidth, 2.0f });
	headerLine.setPosition({ lineX, headerY + 30.0f });
	headerLine.setFillColor(Color(151, 111, 74, 160));
	target.draw(headerLine);

	// Gold, silver and bronze markers for the top 3 (the "1st/2nd/3rd" text says the same)
	Color medals[3] = { Color(232, 178, 48), Color(176, 180, 190), Color(184, 115, 51) };
	float rowHeight = 40.0f;

	for (int i = 0; i < board.size(); i++)
	{
		const LeaderboardEntry& entry = board.get(i);
		float y = headerY + 42.0f + i * rowHeight;

		if (i > 0)
		{
			RectangleShape divider({ lineWidth, 1.0f });
			divider.setPosition({ lineX, y - 6.0f });
			divider.setFillColor(Color(151, 111, 74, 90));
			target.draw(divider);
		}

		if (i < 3)
		{
			CircleShape medal(10.0f);
			medal.setPosition({ rankX, y + 5.0f });
			medal.setFillColor(medals[i]);
			medal.setOutlineThickness(2.0f);
			medal.setOutlineColor(Color(90, 55, 25));
			target.draw(medal);
		}

		unsigned int size = 22;
		bool bold = i < 3;

		drawText(target, rankText(i + 1), size, { rankX + 30.0f, y }, ink, bold);
		drawText(target, entry.name, size, { nameX, y }, ink, bold);
		drawRightText(target, intToString(entry.score), size, { scoreRight, y }, ink, bold);
		drawRightText(target, timeText(entry.seconds), size, { timeRight, y }, ink, false);
		drawRightText(target, intToString(entry.rounds), size, { roundsRight, y }, ink, false);
	}
}
