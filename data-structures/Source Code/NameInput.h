#pragma once
#include <SFML/Graphics.hpp>
#include <string>

// A text box for a player name: letters, digits and spaces, at most 12 characters,
// and backspace. Looks like NumberInput (gold glow and blinking caret while focused).
// NumberInput is left unchanged so the Sandbox still only accepts numbers.
class NameInput
{
private:
	static const int MAX_LENGTH = 12;

	sf::FloatRect area;
	std::string text;
	bool focused;
	sf::Clock caretClock;  // the caret blinks every 0.5 s

public:
	NameInput();

	void setArea(float x, float y, float width, float height);
	void handleClick(sf::Vector2f point);
	void setFocused(bool on);
	bool isFocused() const;
	void handleTextEntered(char32_t unicode);
	const std::string& getText() const;
	void clear();

	void draw(sf::RenderTarget& target, const sf::Font& font) const;
};
