#pragma once
#include <SFML/Graphics.hpp>
#include <string>
using namespace sf;
using namespace std;

class ChestRenderer
{
private:
	// these store three chest images
	Texture closedTexture;
	Texture openTexture;
	Texture glowingTexture;

	Font font;

	// indicate whether the respective files were loaded successfully
	bool fontLoaded;
	bool closedLoaded;
	bool openLoaded;
	bool glowingLoaded;

	// store the width and height at which the chests should be displayed
	float chestWidth;
	float chestHeight;
public:
	ChestRenderer();
	void draw(RenderWindow& window, const string& value, Vector2f position, int state, bool hovered = false);
	// Small text tag under a chest (e.g. "Team 1", "#2", "in: 1"): a label that does not rely on colour.
	void drawCaption(RenderWindow& window, const string& text, Vector2f chestPosition, bool above = false);
	// The same kind of tag, centred on any point (used for labels on edges).
	void drawTagAt(RenderWindow& window, const string& text, Vector2f center, unsigned int size = 18);
	bool contains(Vector2f chestPosition, Vector2f mousePosition) const;
	void setSize(float width, float height);
};
