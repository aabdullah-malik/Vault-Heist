#include "MainMenu.h"

MainMenu::MainMenu()
{
	background = nullptr;

	selectedIndex = 0;
	selectedOption = 0;

	imageW = 1648.0f;
	imageH = 928.0f;

	buttonY[0] = 305.0f; // Campaign
	buttonY[1] = 397.0f; // Endless Mode
	buttonY[2] = 486.0f; // Sandbox
	buttonY[3] = 574.0f; // Leaderboard
	buttonY[4] = 661.0f; // Settings
	buttonY[5] = 749.0f; // Quit

	if (!backgroundTexture.loadFromFile("assets/images/backgrounds/menu.png"))
	{
		cout << "Failed to load main menu image!" << endl;
	}
	else
	{
		background = new Sprite(backgroundTexture);
	}
}

MainMenu::~MainMenu()
{
	delete background;
}

// Clears the pending choice only; the arrows stay on the last option (bug B1-06)
void MainMenu::reset()
{
	selectedOption = 0;
}

int MainMenu::getSelectedOption()
{
	return selectedOption;
}

void MainMenu::selectOption()
{
	selectedOption = selectedIndex + 1;
}

void MainMenu::handleEvent(const Event& event, RenderWindow& window)
{
	// Keyboard controls
	if (const Event::KeyPressed* key = event.getIf<Event::KeyPressed>())
	{
		if (key->code == Keyboard::Key::Up)
		{
			selectedIndex--;

			if (selectedIndex < 0)
			{
				selectedIndex = 5;
			}
		}

		else if (key->code == Keyboard::Key::Down)
		{
			selectedIndex++;

			if (selectedIndex > 5)
			{
				selectedIndex = 0;
			}
		}

		else if (key->code == Keyboard::Key::Enter)
		{
			selectOption();
		}
	}

	// Mouse movement
	if (const Event::MouseMoved* mouse = event.getIf<Event::MouseMoved>())
	{
		Vector2f size = Vector2f(window.getSize());

		float mx = mouse->position.x * imageW / size.x;
		float my = mouse->position.y * imageH / size.y;

		for (int i = 0; i < 6; i++)
		{
			if (mx >= 1030 && mx <= 1475 && my >= buttonY[i] - 38 && my <= buttonY[i] + 38)
			{
				selectedIndex = i;
				break;
			}
		}
	}

	// Mouse click
	if (const Event::MouseButtonPressed* mouse = event.getIf<Event::MouseButtonPressed>())
	{
		if (mouse->button == Mouse::Button::Left)
		{
			Vector2f size = Vector2f(window.getSize());

			float mx = mouse->position.x * imageW / size.x;
			float my = mouse->position.y * imageH / size.y;

			for (int i = 0; i < 6; i++)
			{
				if (mx >= 1030 && mx <= 1475 && my >= buttonY[i] - 38 && my <= buttonY[i] + 38)
				{
					selectedIndex = i;
					selectOption();
					break;
				}
			}
		}
	}
}

void MainMenu::drawArrows(RenderWindow& window)
{
	Vector2f size = Vector2f(window.getSize());

	float scaleX = size.x / imageW;
	float scaleY = size.y / imageH;

	float y = buttonY[selectedIndex] * scaleY;

	float arrowW = 24.0f * scaleX;
	float arrowH = 25.0f * scaleY;

	// Left arrow points right
	ConvexShape leftArrow(3);

	leftArrow.setPoint(0, { 0.0f, 0.0f });
	leftArrow.setPoint(1, { arrowW, arrowH });
	leftArrow.setPoint(2, { 0.0f, arrowH * 2.0f });

	leftArrow.setPosition({ 996.0f * scaleX, y - arrowH });

	leftArrow.setFillColor(Color(255, 232, 150));
	leftArrow.setOutlineColor(Color(49, 17, 69));
	leftArrow.setOutlineThickness(5.0f * scaleY);

	// Right arrow points left
	ConvexShape rightArrow(3);

	rightArrow.setPoint(0, { arrowW, 0.0f });
	rightArrow.setPoint(1, { 0.0f, arrowH });
	rightArrow.setPoint(2, { arrowW, arrowH * 2.0f });

	rightArrow.setPosition({ 1492.0f * scaleX, y - arrowH });

	rightArrow.setFillColor(Color(255, 232, 150));
	rightArrow.setOutlineColor(Color(49, 17, 69));
	rightArrow.setOutlineThickness(5.0f * scaleY);

	// Soft golden glow behind arrows
	ConvexShape leftGlow = leftArrow;
	ConvexShape rightGlow = rightArrow;

	leftGlow.setFillColor(Color::Transparent);
	rightGlow.setFillColor(Color::Transparent);

	leftGlow.setOutlineColor(Color(255, 175, 35, 95));
	rightGlow.setOutlineColor(Color(255, 175, 35, 95));

	leftGlow.setOutlineThickness(12.0f * scaleY);
	rightGlow.setOutlineThickness(12.0f * scaleY);

	window.draw(leftGlow);
	window.draw(rightGlow);

	window.draw(leftArrow);
	window.draw(rightArrow);
}

void MainMenu::draw(RenderWindow& window)
{
	if (background != nullptr)
	{
		Vector2f windowSize = Vector2f(window.getSize());
		Vector2f textureSize = Vector2f(backgroundTexture.getSize());

		background->setScale({ windowSize.x / textureSize.x, windowSize.y / textureSize.y });

		window.draw(*background);
	}

	drawArrows(window);
}
