#pragma once
#include <SFML/Graphics.hpp>
#include <string>
using namespace std;
using namespace sf;

// A clickable button drawn exactly like the campaign's GameplayScreen::drawButton:
// two-layer bevel, gold outline, inner highlight, gold accents,
// glow plus a 3 px lift on hover and a 3 px drop while pressed.
class UIButton
{
private:
	FloatRect area;
	string label;
	bool hovered;
	bool pressed;   // mouse went down on this button and has not been released yet
	bool selected;  // a selected tab uses the gold "Hint" colours
	bool visible;   // hidden buttons are not drawn and cannot be clicked

	void drawLabel(RenderTarget& target, const Font& font, Vector2f center, Color color) const;

public:
	UIButton();

	void setup(const string& text, float x, float y, float width, float height);
	void setLabel(const string& text);
	const string& getLabel() const;

	void setVisible(bool on);
	bool isVisible() const;
	void setSelected(bool on);
	void setPressed(bool on);
	bool isPressed() const;

	void updateHover(Vector2f point);
	bool contains(Vector2f point) const;

	void draw(RenderTarget& target, const Font& font) const;
};
