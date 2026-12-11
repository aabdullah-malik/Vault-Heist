#include "ChestRenderer.h"
#include <string>

ChestRenderer::ChestRenderer()
{
	closedLoaded = closedTexture.loadFromFile("assets/images/chests/chest_closed.png");
	openLoaded = openTexture.loadFromFile("assets/images/chests/chest_open.png");
	glowingLoaded = glowingTexture.loadFromFile("assets/images/chests/chest_glowing.png");

	fontLoaded = font.openFromFile("assets/fonts/georgiab.ttf");

	if (!fontLoaded)
	{
		fontLoaded = font.openFromFile("assets/fonts/corbel.ttf");
	}

	chestWidth = 150.0f;
	chestHeight = 118.0f;
}


void ChestRenderer::draw(RenderWindow& window, const string& value, Vector2f position, int state, bool hovered)
{
	const Texture* texture = &closedTexture;
	bool available = closedLoaded;

	if (state == 1 && openLoaded)
	{
		texture = &openTexture;
		available = true;
	}
	else if ((state == 3 || (hovered && state == 0)) && glowingLoaded)  // a normal chest (state == 0) glows when hovered
	{
		texture = &glowingTexture;
		available = true;
	}

	float scaleMultiplier = 1.0f;

	if (hovered && state == 0)
	{
		scaleMultiplier = 1.08f;
	}

	float width = chestWidth * scaleMultiplier;
	float height = chestHeight * scaleMultiplier;

	if (available)
	{
		Sprite chest(*texture);

		Vector2u dimensions = texture->getSize();

		chest.setOrigin({
			dimensions.x / 2.0f,
			dimensions.y / 2.0f
			});

		chest.setPosition(position);

		// This scales the original texture to the desired display dimensions
		chest.setScale({
			width / dimensions.x,
			height / dimensions.y
			});

		if (state == 4)
		{
			chest.setColor(Color(105, 100, 115, 145));
		}
		else if (state == 2)
		{
			chest.setColor(Color(255, 110, 110));
		}

		window.draw(chest);
	}
	// This runs if the selected chest texture is unavailable
	else
	{
		RectangleShape fallback({ width, height });

		fallback.setOrigin({
			width / 2.0f,
			height / 2.0f
			});

		fallback.setPosition(position);
		fallback.setFillColor(Color(126, 70, 32));
		fallback.setOutlineColor(Color(246, 190, 75));
		fallback.setOutlineThickness(3.0f);

		window.draw(fallback);
	}

	if (fontLoaded)
	{
		unsigned int fontSize = 32;
		if (chestWidth < 135.0f)
		{
			fontSize = 27;
		}
		if (chestWidth < 115.0f)
		{
			fontSize = 23;
		}
		if (chestWidth < 90.0f)
		{
			fontSize = 18;
		}
		if (chestWidth < 70.0f)
		{
			fontSize = 15;
		}

		Text number(font, value, fontSize);

		number.setStyle(Text::Bold);
		number.setFillColor(Color(255, 248, 222));
		number.setOutlineColor(Color(48, 23, 12));
		number.setOutlineThickness(2.0f);

		FloatRect bounds = number.getLocalBounds();

		number.setOrigin({
			bounds.position.x + bounds.size.x / 2.0f,
			bounds.position.y + bounds.size.y / 2.0f
			});

		number.setPosition({
			position.x,
			position.y + chestHeight * 0.10f
			});

		window.draw(number);
	}
}


// A small text tag centred on a point: dark box, gold outline, light text. It is used for the
// captions under chests and for the labels on edges (weights, flow/capacity, ...).
void ChestRenderer::drawTagAt(RenderWindow& window, const string& textValue, Vector2f center, unsigned int size)
{
	if (!fontLoaded)
	{
		return;
	}
	Text label(font, textValue, size);
	label.setStyle(Text::Bold);
	label.setFillColor(Color(255, 231, 180));
	FloatRect bounds = label.getLocalBounds();
	label.setOrigin({bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f});
	label.setPosition(center);

	// Dark tag behind the text so it stays readable on any background.
	RectangleShape tag({bounds.size.x + 18.0f, bounds.size.y + 12.0f});
	tag.setOrigin({tag.getSize().x / 2.0f, tag.getSize().y / 2.0f});
	tag.setPosition(center);
	tag.setFillColor(Color(29, 17, 49, 225));
	tag.setOutlineColor(Color(230, 174, 70));
	tag.setOutlineThickness(2.0f);
	window.draw(tag);
	window.draw(label);
}

// The caption sits just below the chest (or just above it when "above" is true).
void ChestRenderer::drawCaption(RenderWindow& window, const string& textValue, Vector2f chestPosition, bool above)
{
	float offset = chestHeight / 2.0f + 16.0f;
	drawTagAt(window, textValue, Vector2f(chestPosition.x, above ? chestPosition.y - offset : chestPosition.y + offset), 20);
}

bool ChestRenderer::contains(Vector2f chestPosition, Vector2f mousePosition) const
{
	return mousePosition.x >= chestPosition.x - chestWidth / 2.0f &&
		mousePosition.x <= chestPosition.x + chestWidth / 2.0f &&
		mousePosition.y >= chestPosition.y - chestHeight / 2.0f &&
		mousePosition.y <= chestPosition.y + chestHeight / 2.0f;
}

void ChestRenderer::setSize(float width, float height)
{
	chestWidth = width;
	chestHeight = height;
}
