#include "NumberInput.h"

using namespace sf;
using namespace std;

// Starts empty and not focused
NumberInput::NumberInput()
{
	area = FloatRect({ 0.0f, 0.0f }, { 0.0f, 0.0f });
	text = "";
	focused = false;
}

void NumberInput::setArea(float x, float y, float width, float height)
{
	area = FloatRect({ x, y }, { width, height });
}

// A click inside the box focuses it; a click anywhere else unfocuses it
void NumberInput::handleClick(Vector2f point)
{
	focused = area.contains(point);
	caretClock.restart();
}

bool NumberInput::isFocused() const
{
	return focused;
}

// Number of digit characters typed so far (the minus sign is not counted)
int NumberInput::countDigits() const
{
	int digits = (int)text.length();

	if (digits > 0 && text[0] == '-')
	{
		digits--;
	}

	return digits;
}

// While focused: accepts digits, a leading minus sign and backspace (unicode 8)
void NumberInput::handleTextEntered(char32_t unicode)
{
	if (!focused)
	{
		return;
	}

	// Typing shows the caret straight away
	caretClock.restart();

	if (unicode == 8)
	{
		if (!text.empty())
		{
			text.erase(text.length() - 1);
		}
		return;
	}

	if (unicode == '-')
	{
		if (text.empty())
		{
			text = "-";
		}
		return;
	}

	if (unicode >= '0' && unicode <= '9' && countDigits() < MAX_DIGITS)
	{
		text += (char)unicode;
	}
}

// Converts the text to an int by hand; returns false if no digits were typed
bool NumberInput::getValue(int& value) const
{
	int start = 0;
	bool negative = false;

	if (!text.empty() && text[0] == '-')
	{
		negative = true;
		start = 1;
	}

	if ((int)text.length() <= start)
	{
		return false;
	}

	int result = 0;

	for (int i = start; i < (int)text.length(); i++)
	{
		result = result * 10 + (text[i] - '0');
	}

	if (negative)
	{
		value = -result;
	}
	else
	{
		value = result;
	}

	return true;
}

string NumberInput::getText() const
{
	return text;
}

void NumberInput::clear()
{
	text = "";
}

// Campaign-style dark box; gold glow and a blinking caret while focused
void NumberInput::draw(RenderTarget& target, const Font& font) const
{
	if (focused)
	{
		RectangleShape glow({ area.size.x + 12.0f, area.size.y + 12.0f });
		glow.setPosition({ area.position.x - 6.0f, area.position.y - 6.0f });
		glow.setFillColor(Color(255, 190, 65, 35));
		glow.setOutlineThickness(3.0f);
		glow.setOutlineColor(Color(255, 208, 90, 130));
		target.draw(glow);
	}

	RectangleShape shadow(area.size);
	shadow.setPosition({ area.position.x + 4.0f, area.position.y + 6.0f });
	shadow.setFillColor(Color(7, 5, 18, 170));
	target.draw(shadow);

	RectangleShape box(area.size);
	box.setPosition(area.position);
	box.setFillColor(Color(33, 23, 52, 245));
	box.setOutlineThickness(3.0f);

	if (focused)
	{
		box.setOutlineColor(Color(255, 234, 135));
	}
	else
	{
		box.setOutlineColor(Color(241, 187, 87));
	}

	target.draw(box);

	string shown = text;
	Color color(255, 235, 196);

	if (text.empty() && !focused)
	{
		shown = "click here";
		color = Color(150, 135, 170);
	}

	Text label(font, shown, 20);
	label.setFillColor(color);

	FloatRect bounds = label.getLocalBounds();
	float textX = area.position.x + 10.0f;
	float centerY = area.position.y + area.size.y / 2.0f;

	label.setOrigin({ bounds.position.x, bounds.position.y + bounds.size.y / 2.0f });
	label.setPosition({ textX, centerY });
	target.draw(label);

	// Caret: visible for 0.5 s, hidden for 0.5 s
	int halfSeconds = (int)(caretClock.getElapsedTime().asSeconds() * 2.0f);

	if (focused && halfSeconds % 2 == 0)
	{
		float caretX = textX + 2.0f;

		if (!text.empty())
		{
			caretX = textX + bounds.size.x + 3.0f;
		}

		RectangleShape caret({ 2.0f, area.size.y - 16.0f });
		caret.setPosition({ caretX, area.position.y + 8.0f });
		caret.setFillColor(Color(255, 234, 135));
		target.draw(caret);
	}
}
