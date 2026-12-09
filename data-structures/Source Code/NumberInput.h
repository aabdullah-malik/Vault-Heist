#pragma once
#include <SFML/Graphics.hpp>
#include <string>

// A small text box that only accepts an integer:
// digits, a minus sign at the start, and backspace.
// It must be clicked (focused) before it takes any typing.
class NumberInput
{
private:
	static const int MAX_DIGITS = 4;  // keeps values between -9999 and 9999

	sf::FloatRect area;
	std::string text;
	bool focused;
	sf::Clock caretClock;  // the caret blinks every 0.5 s

	int countDigits() const;

public:
	NumberInput();

	void setArea(float x, float y, float width, float height);
	void handleClick(sf::Vector2f point);
	bool isFocused() const;
	void handleTextEntered(char32_t unicode);
	bool getValue(int& value) const;
	std::string getText() const;
	void clear();

	void draw(sf::RenderTarget& target, const sf::Font& font) const;
};
