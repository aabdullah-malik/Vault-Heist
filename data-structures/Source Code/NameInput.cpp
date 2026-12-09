#include "NameInput.h"

using namespace sf;
using namespace std;

// Starts empty and not focused
NameInput::NameInput()
{
	area = FloatRect({ 0.0f, 0.0f }, { 0.0f, 0.0f });
	text = "";
	focused = false;
}

void NameInput::setArea(float x, float y, float width, float height)
{
	area = FloatRect({ x, y }, { width, height });
}

// A click inside the box focuses it; a click anywhere else unfocuses it
void NameInput::handleClick(Vector2f point)
{
	focused = area.contains(point);
	caretClock.restart();
}

// Used to focus the box automatically when it appears
void NameInput::setFocused(bool on)
{
	focused = on;
	caretClock.restart();
}

bool NameInput::isFocused() const
{
	return focused;
}

// While focused: letters, digits and spaces (up to 12) and backspace (unicode 8)
void NameInput::handleTextEntered(char32_t unicode)
{
	if (!focused)
	{
		return;
	}

	caretClock.restart();

	if (unicode == 8)
	{
		if (!text.empty())
		{
			text.erase(text.length() - 1);
		}
		return;
	}

	bool letter = (unicode >= 'a' && unicode <= 'z') || (unicode >= 'A' && unicode <= 'Z');
	bool digit = unicode >= '0' && unicode <= '9';

	if ((letter || digit || unicode == ' ') && (int)text.length() < MAX_LENGTH)
	{
		text += (char)unicode;
	}
}

const string& NameInput::getText() const
{
	return text;
}

void NameInput::clear()
{
	text = "";
}

// Campaign-style dark box; gold glow and a blinking caret while focused (same look as NumberInput)
void NameInput::draw(RenderTarget& target, const Font& font) const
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

	if (text.empty())
	{
		shown = "type your name";
		color = Color(150, 135, 170);
	}

	Text label(font, shown, 22);
	label.setFillColor(color);

	// Measure "Ag" so the text sits at the same height whatever letters it has
	Text measure(font, "Ag", 22);
	FloatRect lineBounds = measure.getLocalBounds();
	float textX = area.position.x + 12.0f;
	float centerY = area.position.y + area.size.y / 2.0f;

	label.setOrigin({ 0.0f, lineBounds.position.y + lineBounds.size.y / 2.0f });
	label.setPosition({ textX, centerY });
	target.draw(label);

	// Caret: visible for 0.5 s, hidden for 0.5 s
	int halfSeconds = (int)(caretClock.getElapsedTime().asSeconds() * 2.0f);

	if (focused && halfSeconds % 2 == 0)
	{
		float caretX = textX + 1.0f;

		if (!text.empty())
		{
			caretX = textX + label.getLocalBounds().position.x + label.getLocalBounds().size.x + 3.0f;
		}

		RectangleShape caret({ 2.0f, area.size.y - 16.0f });
		caret.setPosition({ caretX, area.position.y + 8.0f });
		caret.setFillColor(Color(255, 234, 135));
		target.draw(caret);
	}
}
