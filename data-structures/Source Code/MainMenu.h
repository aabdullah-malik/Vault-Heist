#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>
using namespace sf;
using namespace std;

class MainMenu
{
private:
    Texture backgroundTexture;
    Sprite* background;

    int selectedIndex;  // where the arrows currently are
    int selectedOption; // which option the player has actually activated by pressing Enter or clicking

    float imageW;
    float imageH;

    float buttonY[6];

    void drawArrows(RenderWindow& window);
    void selectOption();

public:
    MainMenu();
    ~MainMenu();

    void handleEvent(const Event& event, RenderWindow& window);
    void draw(RenderWindow& window);

    int getSelectedOption();
    void reset();
};
