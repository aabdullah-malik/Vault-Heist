#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <fstream>
#include "AVL.h"
#include "SandboxTreeView.h"
#include "UIButton.h"
#include "NameInput.h"
#include "Leaderboard.h"

// Endless Mode: the vault inserts or deletes one AVL key per round and the player
// predicts the rotation (No rotation / LL / RR / LR / RL) before the countdown ends.
// Uses the 1600x900 game view and the campaign look (same panels as the Sandbox).
class EndlessScreen
{
public:
	// Screen states
	static const int STATE_START = 0;      // title card with Start
	static const int STATE_ROUND = 1;      // operation card shown, countdown running
	static const int STATE_RESULT = 2;     // result animation, everything paused
	static const int STATE_GAME_OVER = 3;  // alarm full, result card with Retry / Menu

	// Player answers (same numbers as AVL::CASE_*, 0 = no rotation)
	static const int ANSWER_TIMEOUT = -1;
	static const int ANSWER_NONE = 0;
	static const int ANSWER_COUNT = 5;

	// Rules
	static const int START_KEYS = 5;
	static const int MIN_KEYS = 7;          // fewer keys: always insert
	static const int MAX_KEYS = 25;         // more keys: always delete
	static const int INSERT_PERCENT = 60;
	static const int ALARM_CAPACITY = 10;
	static const int LOG_LINES = 12;
	static const int LOG_WIDTH = 38;
	static const int MAX_ROTATIONS = 10;

private:
	// Campaign font and panel images
	sf::Font font;
	sf::Texture backgroundTexture;
	sf::Texture missionTexture;
	sf::Texture logTexture;
	sf::Texture alarmTexture;
	bool backgroundLoaded;
	bool missionLoaded;
	bool logLoaded;
	bool alarmLoaded;

	AVL avl;
	SandboxTreeView treeView;

	UIButton startButton;
	UIButton retryButton;
	UIButton menuButton;
	UIButton leaderboardButton;
	UIButton saveButton;
	UIButton answerButtons[ANSWER_COUNT];

	int state;
	bool menuRequested;
	bool leaderboardRequested;

	// Leaderboard: loaded at game over; a score that makes the top 10 asks for a name
	Leaderboard board;
	std::string leaderboardPath;
	NameInput nameInput;
	int newRank;           // rank the score gets on the board, or -1
	bool nameSaved;
	std::string savedName;

	// Score and statistics
	int score;
	int bestScore;   // top score on the leaderboard (0 when it is empty)
	int round;
	int streak;
	int alarm;
	int correctCount;
	float survivalTime;  // seconds spent in rounds (paused during result animations)

	// Current round
	bool insertRound;
	int roundKey;
	float roundDuration;
	float timeLeft;

	// Result of the last answer
	int playerAnswer;
	int correctAnswer;
	int rotationCases[MAX_ROTATIONS];
	int rotationPivots[MAX_ROTATIONS];
	int rotationCount;
	int lastPoints;
	bool lastCorrect;
	bool lastValid;      // isValidAVL() after the last operation
	float resultTimer;

	// Event log (same parchment log as the Sandbox)
	std::string logLines[LOG_LINES];
	bool logStarts[LOG_LINES];
	bool logError[LOG_LINES];
	int logCount;

	bool randomSeeded;
	unsigned int randomState;
	float saveAccumulator;
	bool hasSavedRun;
	int nextRandom();
	void writeTreePreorder(std::ofstream& out, TreeNode* node) const;
	bool parseKey(const std::string& token, int& key) const;
	bool readTreePreorder(std::ifstream& in, int values[], int& count, int& tokens, int depth);
	bool compareTreePreorder(std::ifstream& in, TreeNode* node) const;
	bool saveEndless();
	bool loadEndless();
	void discardEndlessSave();
	sf::Clock seedClock;

	// Game flow
	void startGame();
	void nextRound();
	void answer(int choice);
	void applyOperation();
	void markResult();
	void finishResult();
	void endGame();
	void saveName();
	void refreshBest();
	bool isEnteringName() const;

	// Helpers
	void seedRandom();
	int randomMissingKey();
	int randomTreeKey();
	float durationForRound(int roundNumber) const;
	std::string caseName(int answerValue) const;
	std::string operationText() const;
	std::string timeText(float seconds) const;
	std::string accuracyText() const;
	void addLog(const std::string& message);
	void pushLogLine(const std::string& line, bool startsMessage, bool isError);
	bool isErrorMessage(const std::string& message) const;

	// Mouse buttons: an action runs on release over the button it went down on
	void updateHover(sf::Vector2f point);
	void pressButtons(sf::Vector2f point);
	void releaseButtons(sf::Vector2f point);
	void setAnswerButtonsVisible(bool on);

	// Drawing (positions copied from GameplayScreen / SandboxScreen)
	void drawImage(sf::RenderTarget& target, const sf::Texture& texture, sf::Vector2f position, sf::Vector2f size) const;
	void drawText(sf::RenderTarget& target, const std::string& value, unsigned int size,
		sf::Vector2f position, sf::Color color) const;
	void drawCenteredText(sf::RenderTarget& target, const std::string& value, unsigned int size,
		sf::Vector2f center, sf::Color color, bool bold) const;
	void drawStatusPanel(sf::RenderTarget& target) const;
	void drawLogPanel(sf::RenderTarget& target) const;
	void drawOperationCard(sf::RenderTarget& target) const;
	void drawPopupFrame(sf::RenderTarget& target) const;
	void drawStartCard(sf::RenderTarget& target) const;
	void drawGameOverCard(sf::RenderTarget& target) const;

public:
	EndlessScreen();

	// Back to the title card (called when the menu opens Endless Mode)
	void reset();

	void handleEvent(const sf::Event& event, sf::RenderTarget& target);
	void update(float seconds);   // seconds since the last frame
	void draw(sf::RenderTarget& target);

	// File the leaderboard is read from and saved to (default data/leaderboard.txt)
	void setLeaderboardPath(const std::string& path);

	// The Menu / Leaderboard buttons on the game-over card ask VaultHeist to change screen
	bool isMenuRequested() const;
	void clearMenuRequest();
	bool isLeaderboardRequested() const;
	void clearLeaderboardRequest();

	// Read-only state (HUD values; also used by the off-screen test driver)
	int getState() const;
	int getScore() const;
	int getBestScore() const;
	int getRound() const;
	int getStreak() const;
	int getAlarm() const;
	float getTimeLeft() const;
	bool isInsertRound() const;
	int getRoundKey() const;
	TreeNode* getTreeRoot();
	int getNewRank() const;
	bool isNameSaved() const;
};
