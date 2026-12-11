#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "CampaignSave.h"

using namespace sf;
using namespace std;

class LevelSelectionScreen
{
private:
	// Screen textures and font
	Texture background, button, lockIcon, starIcon;
	Font font;
	bool fontLoaded;

	// Current selection and navigation state
	int selectedAct, selected, hovered, request;

	// Feedback message and campaign progress
	string message;
	CampaignSave* progress;

	// Calculate button bounds and level indices
	FloatRect actBounds(int act) const;
	FloatRect tileBounds(int slot) const;
	int levelAtSlot(int slot) const;

	// Activate a level and update mouse hover
	void activate(int index);
	void updateHover(Vector2f point);

	// Rendering helpers
	void image(RenderWindow& window, const Texture& texture, Vector2f position, Vector2f size, Color tint = Color::White);
	void fittedText(RenderWindow& window, const string& value, unsigned size, Vector2f position, Color color, float maxWidth, bool centered = false);
	void highlight(RenderWindow& window, FloatRect bounds, Color color);

public:
	// Initialize screen resources
	LevelSelectionScreen();

	// Connect campaign progress
	void setProgress(CampaignSave* save);

	// Handle input and render the screen
	void handleEvent(const Event& event, RenderWindow& window);
	void draw(RenderWindow& window);

	// Communicate navigation and feedback
	int takeRequest();
	void showMessage(const string& value);
};