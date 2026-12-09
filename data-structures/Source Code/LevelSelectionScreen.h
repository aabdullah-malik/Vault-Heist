#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "CampaignSave.h"
using namespace sf;
using namespace std;

class LevelSelectionScreen
{
private:
    Texture background, actPanel, levelTile, detailPanel, button, plaque, parchment;
    Texture lockIcon, starIcon, treeIcon, bstIcon, avlIcon, heapIcon;
    Font font;
    bool fontLoaded;
    
    int selected, hovered;
    int cachedAlarmSelected, cachedAlarmLimit;
    bool backHovered, playHovered;
    
    int request; // -1 none, -2 back, 0..19 play
    string message;
   
    CampaignSave* progress;
    
    void image(RenderWindow& window, const Texture& texture, Vector2f position, Vector2f size, Color tint = Color::White);
    void text(RenderWindow& window, const string& value, unsigned size, Vector2f position, Color color, bool centered = false);
    void fittedText(RenderWindow& window, const string& value, unsigned size, Vector2f position, Color color, float maxWidth, bool centered = false);
    void updateHover(Vector2f point);
public:
    LevelSelectionScreen();
    void setProgress(CampaignSave* save);
    void handleEvent(const Event& event, RenderWindow& window);
    void draw(RenderWindow& window);
    int takeRequest();
    void showMessage(const string& value);
};
