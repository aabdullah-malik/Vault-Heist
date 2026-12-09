#include "NumberToString.h"
#include "CampaignLevels.h"

#include "LevelSelectionScreen.h"
#include "LevelLoader.h"
#include "ChallengeController.h"
#include "LevelManager.h"

LevelSelectionScreen::LevelSelectionScreen()
{
    background.loadFromFile("assets/images/level_selection/campaign_background.png");
    actPanel.loadFromFile("assets/images/level_selection/act_panel.png");
    levelTile.loadFromFile("assets/images/level_selection/level_tile.png");
    detailPanel.loadFromFile("assets/images/level_selection/detail_panel.png");
    parchment.loadFromFile("assets/images/level_selection/parchment_scroll.png");
    button.loadFromFile("assets/images/level_selection/button.png");
    plaque.loadFromFile("assets/images/level_selection/title_plaque.png");
    lockIcon.loadFromFile("assets/images/level_selection/lock.png");
    starIcon.loadFromFile("assets/images/level_selection/star.png");
    treeIcon.loadFromFile("assets/images/level_selection/tree.png");
    bstIcon.loadFromFile("assets/images/level_selection/bst.png");
    avlIcon.loadFromFile("assets/images/level_selection/avl.png");
    heapIcon.loadFromFile("assets/images/level_selection/heap.png");

    fontLoaded = font.openFromFile("assets/fonts/georgiab.ttf");

    if (!fontLoaded)
    {
        fontLoaded = font.openFromFile("assets/fonts/corbel.ttf");
    }

    selected = 0;
    cachedAlarmSelected = -1;
    cachedAlarmLimit = 0;
    hovered = -1;
    backHovered = false;
    playHovered = false;
    request = -1;
    progress = NULL;
    message = "";
}

void LevelSelectionScreen::setProgress(CampaignSave* save)
{
    progress = save;
}

void LevelSelectionScreen::showMessage(const string& value)
{
    message = value;
}

void LevelSelectionScreen::image(RenderWindow& window, const Texture& texture, Vector2f position, Vector2f size, Color tint)
{
    if (texture.getSize().x == 0 || texture.getSize().y == 0)
    {
        return;
    }

    Sprite sprite(texture);
    sprite.setPosition(position);
    sprite.setScale({ size.x / texture.getSize().x, size.y / texture.getSize().y });
    sprite.setColor(tint);
    window.draw(sprite);
}

void LevelSelectionScreen::text(RenderWindow& window, const string& value, unsigned size, Vector2f position, Color color, bool centered)
{
    if (!fontLoaded)
    {
        return;
    }

    Text label(font, value, size);
    label.setFillColor(color);
    label.setOutlineColor(Color(22, 8, 35));
    label.setOutlineThickness(1.2f);

    if (centered)
    {
        FloatRect b = label.getLocalBounds();

        label.setOrigin({
            b.position.x + b.size.x / 2.0f,
            b.position.y + b.size.y / 2.0f
            });
    }

    label.setPosition(position);
    window.draw(label);
}

void LevelSelectionScreen::fittedText(RenderWindow& window, const string& value, unsigned size, Vector2f position, Color color, float maxWidth, bool centered)
{
    if (!fontLoaded)
    {
        return;
    }

    Text label(font, value, size);
    label.setFillColor(color);
    label.setOutlineColor(Color(22, 8, 35));
    label.setOutlineThickness(0.6f);

    FloatRect bounds = label.getLocalBounds();
    float scale = 1.0f;

    if (bounds.size.x > maxWidth && bounds.size.x > 0.0f)
    {
        scale = maxWidth / bounds.size.x;
    }

    label.setScale({ scale, scale });

    if (centered)
    {
        label.setOrigin({
            bounds.position.x + bounds.size.x / 2.0f,
            bounds.position.y + bounds.size.y / 2.0f
            });
    }

    label.setPosition(position);
    window.draw(label);
}

void LevelSelectionScreen::updateHover(Vector2f point)
{
    hovered = -1;

    for (int act = 0; act < CampaignLevels::actCount(); act++)
    {
        for (int level = 0; level < CampaignLevels::levelsInAct(act + 1); level++)
        {
            FloatRect area(
                { 500.0f + (580.0f / CampaignLevels::levelsInAct(act + 1)) * level, 217.0f + 145.0f * act },
                { 94.0f, 92.0f }
            );

            if (area.contains(point))
            {
                hovered = CampaignLevels::toIndex(act + 1, level + 1);
            }
        }
    }

    backHovered = FloatRect({ 55.0f, 40.0f }, { 160.0f, 65.0f }).contains(point);
    playHovered = FloatRect({ 1190.0f, 653.0f }, { 245.0f, 78.0f }).contains(point);
}

void LevelSelectionScreen::handleEvent(const Event& event, RenderWindow& window)
{
    if (const Event::MouseMoved* mouse = event.getIf<Event::MouseMoved>())
    {
        updateHover(window.mapPixelToCoords(mouse->position));
    }

    if (const Event::MouseButtonReleased* mouse = event.getIf<Event::MouseButtonReleased>())
    {
        if (mouse->button != Mouse::Button::Left)
        {
            return;
        }

        updateHover(window.mapPixelToCoords(mouse->position));

        if (backHovered)
        {
            request = -2;
            return;
        }

        if (hovered >= 0)
        {
            if (progress != NULL && progress->isUnlocked(hovered))
            {
                selected = hovered;
                message = "";
            }
            else
            {
                message = "Complete previous levels to unlock this one.";
            }
        }
        else if (playHovered && progress != NULL && progress->isUnlocked(selected))
        {
            request = selected;
        }
    }
}

int LevelSelectionScreen::takeRequest()
{
    int result = request;
    request = -1;

    return result;
}

void LevelSelectionScreen::draw(RenderWindow& window)
{
    image(window, background, { 0, 0 }, { 1600, 900 });

    RectangleShape shade({ 1600, 900 });
    shade.setFillColor(Color(12, 4, 28, 45));
    window.draw(shade);

    image(window, plaque, { 485, 18 }, { 635, 112 });
    text(window, "CAMPAIGN", 52, { 800, 73 }, Color(255, 213, 107), true);

    image(window, button, { 50, 35 }, { 170, 70 },
        backHovered ? Color(255, 240, 185) : Color::White);

    text(window, "< BACK", 23, { 135, 70 }, Color(255, 217, 120), true);

    // Secondary ribbon below the title.
    RectangleShape ribbon({ 365.0f, 44.0f });
    ribbon.setOrigin({ 182.5f, 22.0f });
    ribbon.setPosition({ 800.0f, 148.0f });
    ribbon.setFillColor(Color(55, 16, 70, 235));
    ribbon.setOutlineColor(Color(227, 153, 57));
    ribbon.setOutlineThickness(2.0f);
    window.draw(ribbon);

    text(window, "SELECT A LEVEL", 25, { 800, 148 }, Color(255, 221, 150), true);

    const char* actNames[4] = {
        "Binary Tree",
        "BST",
        "AVL",
        "Max Heap"
    };

    const Texture* icons[4] = {
        &treeIcon,
        &bstIcon,
        &avlIcon,
        &heapIcon
    };

    const char* roman[4] = {
        "I",
        "II",
        "III",
        "IV"
    };

    for (int act = 0; act < CampaignLevels::actCount(); act++)
    {
        float y = 192.0f + 145.0f * act;

        image(window, actPanel, { 94, y }, { 1035, 126 });
        image(window, *icons[act], { 116, y + 16 }, { 96, 96 });

        text(window, string("ACT ") + roman[act], 29,
            { 300, y + 38 }, Color(255, 213, 115));

        text(window, actNames[act], 21,
            { 300, y + 74 }, Color(238, 210, 195));

        for (int level = 0; level < CampaignLevels::levelsInAct(act + 1); level++)
        {
            int index = CampaignLevels::toIndex(act + 1, level + 1);

            bool unlocked = progress != NULL && progress->isUnlocked(index);
            bool active = selected == index;

            float x = 500.0f + (580.0f / CampaignLevels::levelsInAct(act + 1)) * level;
            float tileY = y + 25.0f;

            Color tint = unlocked
                ? (active ? Color(255, 225, 165) : Color::White)
                : Color(110, 100, 122);

            if (hovered == index && unlocked)
            {
                tint = Color(255, 245, 200);
            }

            image(window, levelTile, { x, tileY }, { 94, 92 }, tint);

            fittedText(
                window,
                intToString(act + 1) + "." + intToString(level + 1),
                24,
                { x + 47, tileY + 30 },
                unlocked ? Color(255, 232, 171) : Color(188, 180, 191),
                70.0f,
                true
            );

            if (!unlocked)
            {
                image(window, lockIcon, { x + 34, tileY + 49 }, { 26, 27 });
            }
            else
            {
                int earned = progress->getStars(index);

                for (int st = 0; st < 3; st++)
                {
                    image(
                        window,
                        starIcon,
                        { x + 16.0f + 22.0f * st, tileY + 60 },
                        { 20, 20 },
                        st < earned ? Color::White : Color(79, 62, 85)
                    );
                }
            }
        }
    }

    // Right-side parchment panel.
    image(window, parchment, { 1080, 177 }, { 490, 600 });
    image(window, plaque, { 1152, 209 }, { 335, 57 });

    int selectedAct = 1, selectedLevel = 1;
    CampaignLevels::fromIndex(selected, selectedAct, selectedLevel);
    text(window, "LEVEL " + intToString(selectedAct) + "." +
        intToString(selectedLevel), 27, { 1320, 237 },
        Color(255, 229, 167), true);

    string filePath = CampaignLevels::path(selected);

    LevelLoader loader;
    LevelData level;
    Color ink(65, 34, 22);

    if (loader.loadLevel(filePath, level))
    {
        // Only the font sizes have been reduced.
        fittedText(window, level.title, 21,
            { 1325, 322 }, ink, 380, true);

        fittedText(window, "Structure: " + level.structure, 17,
            { 1152, 383 }, ink, 380);

        fittedText(window, "Challenge: " + level.challenge, 15,
            { 1152, 428 }, ink, 380);

        text(window, "Difficulty: " + intToString(level.difficulty), 18,
            { 1152, 473 }, ink);

        // Calculate the selected level's alarm limit only when the selection changes.
        if (cachedAlarmSelected != selected)
        {
            cachedAlarmSelected = selected;
            cachedAlarmLimit = 0;
            LevelManager alarmManager;
            if (alarmManager.loadLevel(filePath))
            {
                ChallengeController alarmController;
                if (alarmController.startChallenge(alarmManager))
                {
                    cachedAlarmLimit = alarmController.getAlarmLimit();
                }
            }
        }

        if (cachedAlarmLimit > 0)
        {
            text(window, "Alarm Limit: " + intToString(cachedAlarmLimit), 18,
                { 1152, 518 }, ink);
        }
    }
    else
    {
        fittedText(
            window,
            "Level data unavailable",
            19,
            { 1334, 385 },
            Color(120, 45, 35),
            380,
            true
        );
    }

    bool available = progress != NULL && progress->isUnlocked(selected);

    image(
        window,
        button,
        { 1190, 653 },
        { 245, 78 },
        available
        ? (playHovered ? Color(255, 185, 80) : Color::White)
        : Color(110, 100, 115)
    );

    text(
        window,
        available ? "PLAY" : "LOCKED",
        28,
        { 1312, 691 },
        available ? Color(255, 221, 120) : Color(170, 157, 170),
        true
    );

    // Bottom campaign progress bar.
    image(window, button, { 222, 810 }, { 1190, 74 });

    int cleared = progress == NULL ? 0 : progress->getClearedCount();
    int stars = progress == NULL ? 0 : progress->getTotalStars();

    fittedText(
        window,
        "Campaign Progress",
        21,
        { 335.0f, 833.0f },
        Color(255, 215, 120),
        255,
        false
    );

    fittedText(
        window,
        intToString(cleared) + " / " + intToString(CampaignLevels::totalLevels()) + " Levels Cleared",
        21,
        { 825, 847 },
        Color(255, 227, 170),
        300,
        true
    );

    fittedText(
        window,
        intToString(stars) + " / " + intToString(3 * CampaignLevels::totalLevels()) + " Stars",
        21,
        { 1200, 847 },
        Color(255, 227, 170),
        245,
        true
    );

    if (!message.empty())
    {
        fittedText(
            window,
            message,
            17,
            { 800, 791 },
            Color(255, 171, 146),
            800,
            true
        );
    }
}
