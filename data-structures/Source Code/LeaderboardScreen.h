#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Leaderboard.h"

// Shows the Endless Mode top 10 on one large parchment panel, in the campaign look.
// It reloads the file every time it is opened. Esc (handled by VaultHeist) goes back to the menu.
class LeaderboardScreen
{
private:
	sf::Font font;
	sf::Texture backgroundTexture;
	sf::Texture logTexture;   // the parchment panel the campaign uses for its action log
	bool backgroundLoaded;
	bool logLoaded;

	Leaderboard board;
	std::string leaderboardPath;

	std::string timeText(int seconds) const;
	std::string rankText(int rank) const;

	void drawImage(sf::RenderTarget& target, const sf::Texture& texture, sf::Vector2f position, sf::Vector2f size) const;
	void drawText(sf::RenderTarget& target, const std::string& value, unsigned int size,
		sf::Vector2f position, sf::Color color, bool bold) const;
	void drawCenteredText(sf::RenderTarget& target, const std::string& value, unsigned int size,
		sf::Vector2f center, sf::Color color, bool bold) const;
	void drawRightText(sf::RenderTarget& target, const std::string& value, unsigned int size,
		sf::Vector2f rightTop, sf::Color color, bool bold) const;

public:
	LeaderboardScreen();

	// File to read (default data/leaderboard.txt)
	void setLeaderboardPath(const std::string& path);

	// Called every time the screen is opened: reloads the file
	void open();

	int getEntryCount() const;
	void draw(sf::RenderTarget& target);
};
