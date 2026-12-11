#include "UIButton.h"

using namespace sf;
using namespace std;

// Starts hidden with no size until setup() is called
UIButton::UIButton()
{
	area = FloatRect({ 0.0f, 0.0f }, { 0.0f, 0.0f });
	label = "";
	hovered = false;
	pressed = false;
	selected = false;
	visible = false;
}

// Places the button on screen and gives it a label
void UIButton::setup(const string& text, float x, float y, float width, float height)
{
	label = text;
	area = FloatRect({ x, y }, { width, height });
	hovered = false;
	pressed = false;
	visible = true;
}

void UIButton::setLabel(const string& text)
{
	label = text;
}

const string& UIButton::getLabel() const
{
	return label;
}

// Hiding a button also clears its hover and pressed state
void UIButton::setVisible(bool on)
{
	visible = on;

	if (!on)
	{
		hovered = false;
		pressed = false;
	}
}

bool UIButton::isVisible() const
{
	return visible;
}

void UIButton::setSelected(bool on)
{
	selected = on;
}

void UIButton::setPressed(bool on)
{
	pressed = on;
}

bool UIButton::isPressed() const
{
	return pressed;
}

void UIButton::updateHover(Vector2f point)
{
	hovered = contains(point);
}

// True when the point (in 1600x900 game coordinates) is inside a visible button
bool UIButton::contains(Vector2f point) const
{
	return visible && area.contains(point);
}

// Bold centred label (size 24 like the campaign), shrunk only if it would not fit
void UIButton::drawLabel(RenderTarget& target, const Font& font, Vector2f center, Color color) const
{
	unsigned int size = 24;
	Text text(font, label, size);
	text.setStyle(Text::Bold);

	// Leave room for the gold accent dots in the corners
	float maxWidth = area.size.x - 36.0f;
	FloatRect bounds = text.getLocalBounds();

	if (bounds.size.x > maxWidth && bounds.size.x > 0.0f)
	{
		size = (unsigned int)(size * maxWidth / bounds.size.x);

		if (size < 12)
		{
			size = 12;
		}

		text.setCharacterSize(size);
		bounds = text.getLocalBounds();
	}

	text.setFillColor(color);
	text.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
	text.setPosition(center);
	target.draw(text);
}

// Same layers and colours as GameplayScreen::drawButton
void UIButton::draw(RenderTarget& target, const Font& font) const
{
	if (!visible)
	{
		return;
	}

	bool gold = selected;  // selected tab = the campaign's "Hint" style
	float offset = 0.0f;

	if (pressed)
	{
		offset = 3.0f;
	}
	else if (hovered)
	{
		offset = -3.0f;
	}

	Vector2f position = { area.position.x, area.position.y + offset };

	// Golden glow when hovered
	if (hovered)
	{
		RectangleShape glow({ area.size.x + 12.0f, area.size.y + 12.0f });
		glow.setPosition({ position.x - 6.0f, position.y - 6.0f });
		glow.setFillColor(Color(255, 190, 65, 35));
		glow.setOutlineThickness(3.0f);
		glow.setOutlineColor(Color(255, 208, 90, 130));
		target.draw(glow);
	}

	// Shadow
	RectangleShape shadow(area.size);

	if (pressed)
	{
		shadow.setPosition({ position.x + 4.0f, position.y + 2.0f });
	}
	else
	{
		shadow.setPosition({ position.x + 4.0f, position.y + 7.0f });
	}

	shadow.setFillColor(Color(8, 5, 18, 180));
	target.draw(shadow);

	// Main button
	RectangleShape outer(area.size);
	outer.setPosition(position);

	if (hovered && gold)
	{
		outer.setFillColor(Color(185, 115, 30));
	}
	else if (hovered)
	{
		outer.setFillColor(Color(95, 58, 125));
	}
	else if (gold)
	{
		outer.setFillColor(Color(105, 61, 22));
	}
	else
	{
		outer.setFillColor(Color(43, 30, 66));
	}

	outer.setOutlineThickness(3.0f);

	if (hovered)
	{
		outer.setOutlineColor(Color(255, 234, 135));
	}
	else
	{
		outer.setOutlineColor(Color(240, 184, 80));
	}

	target.draw(outer);

	// Inner button surface
	RectangleShape inner({ area.size.x - 12.0f, area.size.y - 12.0f });
	inner.setPosition({ position.x + 6.0f, position.y + 6.0f });

	if (hovered && gold)
	{
		inner.setFillColor(Color(225, 151, 45));
	}
	else if (hovered)
	{
		inner.setFillColor(Color(115, 75, 145));
	}
	else if (gold)
	{
		inner.setFillColor(Color(151, 91, 27));
	}
	else
	{
		inner.setFillColor(Color(65, 43, 88));
	}

	inner.setOutlineThickness(1.0f);
	inner.setOutlineColor(Color(255, 217, 135, 150));
	target.draw(inner);

	// Decorative gold accents in two corners
	CircleShape accent(3.0f);
	accent.setFillColor(Color(255, 215, 118));
	accent.setPosition({ position.x + 12.0f, position.y + 12.0f });
	target.draw(accent);

	accent.setPosition({ position.x + area.size.x - 18.0f, position.y + area.size.y - 18.0f });
	target.draw(accent);

	Color textColor(255, 229, 171);

	if (hovered)
	{
		textColor = Color::White;
	}

	drawLabel(target, font, { position.x + area.size.x / 2.0f, position.y + area.size.y / 2.0f }, textColor);
}
