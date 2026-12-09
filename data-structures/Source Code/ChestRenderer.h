#pragma once
#include <SFML/Graphics.hpp>
using namespace sf;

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
	void draw(RenderWindow& window, int value, Vector2f position, int state, bool hovered = false);
	bool contains(Vector2f chestPosition, Vector2f mousePosition) const;
	void setSize(float width, float height);
};
