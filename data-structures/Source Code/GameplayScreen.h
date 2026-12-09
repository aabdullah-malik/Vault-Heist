#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "LevelManager.h"
#include "ChallengeController.h"
#include "TreeRenderer.h"
#include "HeapView.h"
#include "NumberInput.h"
#include "AudioManager.h"
using namespace sf;
using namespace std;

class GameplayScreen
{
private:
	int stringToInt(const string& value) const;

	// Main gampeplay objects
	LevelManager manager;
	ChallengeController controller;
	TreeRenderer renderer;
	HeapView heapView;
	int selectedHeapIndex;

	View structureView;
	bool panningStructure;
	Vector2i lastPanPixel;  // Previous mouse position
	Vector2f structurePoint(Vector2i pixel, RenderWindow& window) const;
	bool insideStructure(Vector2f point) const;
	void resetStructureView();

    // Undo and replay
    static const int MAX_HISTORY = 4096;
    Event* history[MAX_HISTORY];
    int historyCount;
    int checkpoints[MAX_HISTORY];
    int checkpointCount;

    bool rebuildingHistory;
    bool replayMode;
    bool replayPlaying;
    int replayStep;
    sf::Clock replayClock;

    void clearHistory();
    void restoreHistory(int eventCount, RenderWindow& window);
    void recordInput(const Event& event);
    void processGameEvent(const Event& event, RenderWindow& window);
    void undoLast(RenderWindow& window);
    void startReplay(RenderWindow& window);
    void replayTo(int step, RenderWindow& window);

	// Audio variables
	int lastAudioHoveredChest;
	AudioManager* audioManager;

	void refreshHeapView();
	void handleHeapResult(int result, const string& action);

	// Graphics and resource variables
	Texture backgroundTexture;
	Texture alarmTexture;
	Texture missionTexture;
	Texture logTexture;
	Font font;

	bool backgroundLoaded;
	bool alarmLoaded;
	bool missionLoaded;
	bool logLoaded;
	bool fontLoaded;

	// General gameplay state
	bool loaded;
	int hintsUsed;
	int lastWrongNode;
	string feedback;
	string actionLog[5];
	int logCount;

	// Button interaction state
	bool hintHovered;
	bool resetHovered;
	bool hintPressed;
	bool resetPressed;

	// Popup
	bool popupRetryHovered;
	bool popupNextHovered;
	bool popupSelectHovered;
	bool popupRetryPressed;
	bool popupNextPressed;
	bool popupSelectPressed;
	
	// Level and challenge-specific state
	bool levelFailed;
	int requestedAction;
	int selectedNode;
	string typedValue;
	NumberInput numberInput;
	string currentLevelPath;

	// particular challenge types
	bool reconstructionUsed[100];
	int draggedToken;
	int pruningScore;
	int avlDragPivotId;
	Vector2f avlDragStart;

	void activateHint();
	void submitTypedValue();
	void handleChallengeResult(int result, int nodeId);

	string sequenceText(const int values[], int count) const;
	void updatePopupHover(Vector2f mousePosition);
	void drawResultPopup(RenderWindow& window);
	void updateButtonHover(Vector2f mousePosition);
	void drawImage(RenderWindow& window, const Texture& texture, Vector2f pos, Vector2f size);
	void drawText(RenderWindow& window, const string& message, unsigned int size, Vector2f position, Color color);
	void drawButton(RenderWindow& window, const string& label, FloatRect area, bool hovered, bool pressed, bool enabled);
	void addLog(const string& message);
	void clickChest(int nodeId);
	void drawCenteredText(RenderWindow& window, const string& value, unsigned int size, Vector2f center, Color color, bool bold = false);

public:
	GameplayScreen();
    ~GameplayScreen();

	int getRequestedAction() const;
	void clearRequestedAction();
	bool loadLevel(const string& filePath);
	string getLoadError() const;
	void handleEvent(const Event& event, RenderWindow& window);
	void draw(RenderWindow& window);
	void reset();

	bool isLoaded() const;
	bool isCompleted() const;
	bool isFailed() const;
	int getMistakes() const;
	int getOptimalSteps() const;
	int getStepsTaken() const;
	int getHintsUsed() const;
	void setAudioManager(AudioManager* manager);
	int getAlarmSteps() const;
	int getScorePenalties() const;
	int getBonusPoints() const;
	int getScore() const;
	int getEarnedStars() const;
};
