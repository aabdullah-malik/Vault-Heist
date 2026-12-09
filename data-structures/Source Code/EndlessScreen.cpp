#include "EndlessScreen.h"
#include "NumberToString.h"
#include <cstdlib>
#include <fstream>
#include <cstdio>

using namespace sf;
using namespace std;

// ---------------- Setup ----------------

// Loads the campaign font and panels, places the buttons and shows the title card
EndlessScreen::EndlessScreen()
{
	bool fontLoaded = font.openFromFile("assets/fonts/corbel.ttf");
	if (!fontLoaded)
	{
		fontLoaded = font.openFromFile("assets/fonts/georgiab.ttf");
	}

	backgroundLoaded = backgroundTexture.loadFromFile("assets/images/backgrounds/endless.png");
	missionLoaded = missionTexture.loadFromFile("assets/images/ui/mission_panel.png");
	logLoaded = logTexture.loadFromFile("assets/images/ui/action_log_panel.png");
	alarmLoaded = alarmTexture.loadFromFile("assets/images/ui/alarm_panel.png");

	bestScore = 0;
	randomSeeded = false;
	randomState = 1;
	saveAccumulator = 0.0f;
	hasSavedRun = false;
	logCount = 0;
	leaderboardPath = "data/leaderboard.txt";
	leaderboardRequested = false;

	// Tree area: between the panels, below the operation card, above the answer buttons
	treeView.setArea(FloatRect({ 425.0f, 320.0f }, { 750.0f, 470.0f }));
	treeView.setShowAvlInfo(true);

	// Buttons on the title and game-over cards (same sizes as the campaign popup)
	startButton.setup("Start", 715.0f, 562.0f, 170.0f, 60.0f);
	retryButton.setup("Retry", 515.0f, 578.0f, 170.0f, 60.0f);
	menuButton.setup("Menu", 705.0f, 578.0f, 170.0f, 60.0f);
	leaderboardButton.setup("Leaderboard", 895.0f, 578.0f, 190.0f, 60.0f);

	// Name entry row on the game-over card (only when the score makes the top 10)
	nameInput.setArea(625.0f, 500.0f, 250.0f, 46.0f);
	saveButton.setup("Save", 895.0f, 495.0f, 150.0f, 56.0f);

	// Five answer buttons in one row along the bottom (y 805, height 70)
	string labels[ANSWER_COUNT] = { "1: No rotation", "2: LL", "3: RR", "4: LR", "5: RL" };
	float gap = 10.0f;
	float width = (1564.0f - (ANSWER_COUNT - 1) * gap) / ANSWER_COUNT;

	for (int i = 0; i < ANSWER_COUNT; i++)
	{
		answerButtons[i].setup(labels[i], 18.0f + i * (width + gap), 805.0f, width, 70.0f);
	}

	reset();
}

// Title card: empty vault, no answer buttons; the session best score is kept
void EndlessScreen::reset()
{
	state = STATE_START;
	menuRequested = false;
	leaderboardRequested = false;

	newRank = -1;
	nameSaved = false;
	savedName = "";
	nameInput.clear();
	nameInput.setFocused(false);
	refreshBest();
	{
		std::ifstream saved("endless_save.txt");
		hasSavedRun = saved.good();
	}
	saveAccumulator = 0.0f;

	score = 0;
	round = 0;
	streak = 0;
	alarm = 0;
	correctCount = 0;
	survivalTime = 0.0f;

	insertRound = true;
	roundKey = 0;
	roundDuration = 8.0f;
	timeLeft = 0.0f;

	playerAnswer = ANSWER_NONE;
	correctAnswer = ANSWER_NONE;
	rotationCount = 0;
	lastPoints = 0;
	lastCorrect = false;
	lastValid = true;
	resultTimer = 0.0f;

	avl.clear();
	avl.clearLog();
	treeView.setTree(NULL);
	treeView.clearMarks();

	setAnswerButtonsVisible(false);
}

// New game: 5 random keys, then the first round
void EndlessScreen::startGame()
{
	reset();
	discardEndlessSave();
	seedRandom();

	logCount = 0;
	addLog("New game: the vault has 5 keys");

	for (int i = 0; i < START_KEYS; i++)
	{
		avl.insert(randomMissingKey());
	}

	avl.clearLog();
	lastValid = avl.isValidAVL();
	nextRound();
}

// Picks INSERT or DELETE and a key, and starts the countdown
void EndlessScreen::nextRound()
{
	round++;
	roundDuration = durationForRound(round);
	timeLeft = roundDuration;

	int keys = avl.countNodes();

	if (keys < MIN_KEYS)
	{
		insertRound = true;
	}
	else if (keys > MAX_KEYS)
	{
		insertRound = false;
	}
	else
	{
		insertRound = nextRandom() % 100 < INSERT_PERCENT;
	}

	if (insertRound)
	{
		roundKey = randomMissingKey();
	}
	else
	{
		roundKey = randomTreeKey();
	}

	treeView.setTree(avl.getRoot());
	treeView.clearMarks();

	// The chest that is about to be deleted gets a label so the player can find it
	if (!insertRound)
	{
		treeView.markNode(avl.search(roundKey)->id, SandboxTreeView::STATE_VISITING, "DELETE");
	}

	for (int i = 0; i < ANSWER_COUNT; i++)
	{
		answerButtons[i].setSelected(false);
	}

	setAnswerButtonsVisible(true);
	state = STATE_ROUND;
	saveEndless();
}

// Countdown: 8 s, 0.5 s shorter every 5 rounds, never below 2.5 s
float EndlessScreen::durationForRound(int roundNumber) const
{
	float duration = 8.0f - 0.5f * ((roundNumber - 1) / 5);

	if (duration < 2.5f)
	{
		duration = 2.5f;
	}
	return duration;
}

// ---------------- Answering ----------------

// The player picked an answer (or time ran out): run the operation and score it
void EndlessScreen::answer(int choice)
{
	playerAnswer = choice;
	applyOperation();

	lastCorrect = choice == correctAnswer;
	lastPoints = 0;

	string you = caseName(choice);

	if (choice == ANSWER_TIMEOUT)
	{
		you = "time up";
	}

	addLog("Round " + intToString(round) + ": " + operationText());
	addLog("You: " + you + ", correct: " + caseName(correctAnswer));

	// A delete can rotate more than once: the first rotation is the answer, the log shows all
	if (rotationCount > 1)
	{
		string all = "Rotations:";

		for (int i = 0; i < rotationCount; i++)
		{
			if (i > 0)
			{
				all += ",";
			}
			all += " " + caseName(rotationCases[i]) + " at " + intToString(rotationPivots[i]);
		}
		addLog(all);
	}

	if (choice == ANSWER_TIMEOUT)
	{
		alarm += 1;
		streak = 0;
		addLog("Time up: alarm +1");
	}
	else if (lastCorrect)
	{
		streak++;
		correctCount++;

		int base = 100;
		if (correctAnswer == ANSWER_NONE)
		{
			base = 50;
		}

		int speedBonus = 10 * (int)timeLeft;   // whole seconds left
		int streakBonus = 20 * (streak - 1);   // +20 per answer in a row after the first

		if (streakBonus > 100)
		{
			streakBonus = 100;
		}

		lastPoints = base + speedBonus + streakBonus;
		score += lastPoints;
		addLog("+" + intToString(lastPoints) + " (" + intToString(base) + " + " + intToString(speedBonus) +
			" speed + " + intToString(streakBonus) + " streak)");
	}
	else
	{
		alarm += 2;
		streak = 0;
		lastPoints = -50;
		score -= 50;

		if (score < 0)
		{
			score = 0;
		}
		addLog("Wrong: -50 points, alarm +2");
	}

	if (alarm > ALARM_CAPACITY)
	{
		alarm = ALARM_CAPACITY;
	}

	if (!lastValid)
	{
		addLog("isValidAVL() = false after this operation!");
	}

	markResult();

	// Result animation: the countdown and survival time are paused until it ends
	state = STATE_RESULT;
	resultTimer = 2.0f;
	saveEndless();

	for (int i = 0; i < ANSWER_COUNT; i++)
	{
		answerButtons[i].setSelected(i == choice);
	}
}

// Runs the insert/delete with recording on and reads the ROTATE events it produced
void EndlessScreen::applyOperation()
{
	avl.setRecording(true);
	avl.clearLog();

	if (insertRound)
	{
		avl.insert(roundKey);
	}
	else
	{
		avl.remove(roundKey);
	}

	rotationCount = 0;
	const EventLog& log = avl.getLog();

	for (int i = 0; i < log.size() && rotationCount < MAX_ROTATIONS; i++)
	{
		const GameEvent& event = log.get(i);

		if (event.type == GameEvent::ROTATE)
		{
			rotationCases[rotationCount] = event.a;
			rotationPivots[rotationCount] = event.b;
			rotationCount++;
		}
	}

	correctAnswer = ANSWER_NONE;

	if (rotationCount > 0)
	{
		correctAnswer = rotationCases[0];
	}

	lastValid = avl.isValidAVL();
	treeView.setTree(avl.getRoot());
}

// Highlights the pivot chest(s) with the case name, or the new chest if nothing rotated
void EndlessScreen::markResult()
{
	treeView.clearMarks();

	for (int i = 0; i < rotationCount; i++)
	{
		TreeNode* pivot = avl.search(rotationPivots[i]);

		if (pivot == NULL)
		{
			continue;
		}

		if (i == 0)
		{
			treeView.markNode(pivot->id, SandboxTreeView::STATE_RESULT, caseName(rotationCases[i]) + " PIVOT");
		}
		else
		{
			treeView.markNode(pivot->id, SandboxTreeView::STATE_VISITING,
				"#" + intToString(i + 1) + " " + caseName(rotationCases[i]));
		}
	}

	if (rotationCount == 0 && insertRound)
	{
		TreeNode* added = avl.search(roundKey);

		if (added != NULL)
		{
			treeView.markNode(added->id, SandboxTreeView::STATE_RESULT, "NEW");
		}
	}
}

// Result animation over: next round, or game over when the alarm is full
void EndlessScreen::finishResult()
{
	if (alarm >= ALARM_CAPACITY)
	{
		endGame();
	}
	else
	{
		nextRound();
	}
}

// Alarm full: show the result card and remember the best score of this session
void EndlessScreen::endGame()
{
	state = STATE_GAME_OVER;
	setAnswerButtonsVisible(false);
	treeView.clearMarks();

	addLog("Caught! Final score " + intToString(score));

	// Leaderboard hook: a score that makes the top 10 gets a name box (focused straight away)
	board.load(leaderboardPath);
	newRank = board.rankFor(score);
	nameSaved = false;
	savedName = "";
	nameInput.clear();
	nameInput.setFocused(newRank != -1);

	if (newRank != -1)
	{
		addLog("New high score! Rank #" + intToString(newRank));
	}
	refreshBest();
	discardEndlessSave();
}

// Saves the typed name with this game's score, time and rounds, then shows the normal buttons
void EndlessScreen::saveName()
{
	string name = Leaderboard::cleanName(nameInput.getText());

	// Reload first so the newest file contents are kept
	board.load(leaderboardPath);
	board.addScore(name, score, (int)survivalTime, round);

	if (!board.save(leaderboardPath))
	{
		addLog("Could not save the leaderboard file");
	}

	nameSaved = true;
	savedName = name;
	nameInput.setFocused(false);
	addLog("Saved as " + name);
	refreshBest();
}

// The "best" score shown on the cards is the top entry of the leaderboard file
void EndlessScreen::refreshBest()
{
	board.load(leaderboardPath);
	bestScore = 0;

	if (board.size() > 0)
	{
		bestScore = board.get(0).score;
	}
}

// Game over with a top-10 score whose name has not been saved yet
bool EndlessScreen::isEnteringName() const
{
	return state == STATE_GAME_OVER && newRank != -1 && !nameSaved;
}

// ---------------- Input and update ----------------

// Mouse hover/clicks on the buttons; Enter starts/retries; keys 1-5 answer during a round
void EndlessScreen::handleEvent(const Event& event, RenderTarget& target)
{
	View gameView(FloatRect({ 0.0f, 0.0f }, { 1600.0f, 900.0f }));

	if (const Event::MouseMoved* moved = event.getIf<Event::MouseMoved>())
	{
		Vector2f point = target.mapPixelToCoords(moved->position, gameView);
		updateHover(point);
		treeView.setMouse(point);
	}

	if (const Event::MouseButtonPressed* pressed = event.getIf<Event::MouseButtonPressed>())
	{
		if (pressed->button == Mouse::Button::Left)
		{
			Vector2f point = target.mapPixelToCoords(pressed->position, gameView);

			if (isEnteringName())
			{
				nameInput.handleClick(point);
			}
			pressButtons(point);
		}
	}

	// Typing goes to the name box (it ignores typing unless it is focused)
	if (const Event::TextEntered* typed = event.getIf<Event::TextEntered>())
	{
		if (isEnteringName())
		{
			nameInput.handleTextEntered(typed->unicode);
		}
	}

	if (const Event::MouseButtonReleased* released = event.getIf<Event::MouseButtonReleased>())
	{
		if (released->button == Mouse::Button::Left)
		{
			releaseButtons(target.mapPixelToCoords(released->position, gameView));
		}
	}

	if (const Event::KeyPressed* key = event.getIf<Event::KeyPressed>())
	{
		// Enter saves the name while it is being typed; otherwise it starts / retries
		if (key->code == Keyboard::Key::Enter && isEnteringName())
		{
			saveName();
			return;
		}

		if (key->code == Keyboard::Key::C && state == STATE_START && hasSavedRun)
		{
			loadEndless();
			return;
		}

		if (key->code == Keyboard::Key::Enter && (state == STATE_START || state == STATE_GAME_OVER))
		{
			startGame();
			return;
		}

		if (state != STATE_ROUND)
		{
			return;
		}

		// Keys 1-5 (top row or numpad) = the five answer buttons
		Keyboard::Key topRow[ANSWER_COUNT] = { Keyboard::Key::Num1, Keyboard::Key::Num2,
			Keyboard::Key::Num3, Keyboard::Key::Num4, Keyboard::Key::Num5 };
		Keyboard::Key numpad[ANSWER_COUNT] = { Keyboard::Key::Numpad1, Keyboard::Key::Numpad2,
			Keyboard::Key::Numpad3, Keyboard::Key::Numpad4, Keyboard::Key::Numpad5 };

		for (int i = 0; i < ANSWER_COUNT; i++)
		{
			if (key->code == topRow[i] || key->code == numpad[i])
			{
				answer(i);
				return;
			}
		}
	}
}

// Countdown and survival time run only during a round; the result animation has its own timer
void EndlessScreen::update(float seconds)
{
	if (state == STATE_ROUND)
	{
		timeLeft -= seconds;
		survivalTime += seconds;
		saveAccumulator += seconds;
		if (saveAccumulator >= 1.0f)
		{
			saveAccumulator = 0.0f;
			saveEndless();
		}

		if (timeLeft <= 0.0f)
		{
			timeLeft = 0.0f;
			answer(ANSWER_TIMEOUT);
		}
	}
	else if (state == STATE_RESULT)
	{
		resultTimer -= seconds;

		if (resultTimer <= 0.0f)
		{
			finishResult();
		}
	}
}

void EndlessScreen::updateHover(Vector2f point)
{
	startButton.updateHover(point);
	retryButton.updateHover(point);
	menuButton.updateHover(point);
	leaderboardButton.updateHover(point);
	saveButton.updateHover(point);

	for (int i = 0; i < ANSWER_COUNT; i++)
	{
		answerButtons[i].updateHover(point);
	}
}

// Mouse went down: only the buttons of the current state can be pressed
void EndlessScreen::pressButtons(Vector2f point)
{
	// While a name is being typed only Save works; after that Retry / Menu / Leaderboard
	bool cardButtons = state == STATE_GAME_OVER && !isEnteringName();

	startButton.setPressed(state == STATE_START && startButton.contains(point));
	retryButton.setPressed(cardButtons && retryButton.contains(point));
	menuButton.setPressed(cardButtons && menuButton.contains(point));
	leaderboardButton.setPressed(cardButtons && leaderboardButton.contains(point));
	saveButton.setPressed(isEnteringName() && saveButton.contains(point));

	for (int i = 0; i < ANSWER_COUNT; i++)
	{
		answerButtons[i].setPressed(state == STATE_ROUND && answerButtons[i].contains(point));
	}
}

// Mouse released: run the button only if it was pressed and the mouse is still on it
void EndlessScreen::releaseButtons(Vector2f point)
{
	bool startClicked = startButton.isPressed() && startButton.contains(point);
	bool retryClicked = retryButton.isPressed() && retryButton.contains(point);
	bool menuClicked = menuButton.isPressed() && menuButton.contains(point);
	bool leaderboardClicked = leaderboardButton.isPressed() && leaderboardButton.contains(point);
	bool saveClicked = saveButton.isPressed() && saveButton.contains(point);
	int answerClicked = -1;

	for (int i = 0; i < ANSWER_COUNT; i++)
	{
		if (answerButtons[i].isPressed() && answerButtons[i].contains(point))
		{
			answerClicked = i;
		}
		answerButtons[i].setPressed(false);
	}

	startButton.setPressed(false);
	retryButton.setPressed(false);
	menuButton.setPressed(false);
	leaderboardButton.setPressed(false);
	saveButton.setPressed(false);

	if (saveClicked)
	{
		saveName();
	}
	else if (startClicked || retryClicked)
	{
		startGame();
	}
	else if (menuClicked)
	{
		menuRequested = true;
	}
	else if (leaderboardClicked)
	{
		leaderboardRequested = true;
	}
	else if (answerClicked != -1 && state == STATE_ROUND)
	{
		answer(answerClicked);
	}
}

void EndlessScreen::setAnswerButtonsVisible(bool on)
{
	for (int i = 0; i < ANSWER_COUNT; i++)
	{
		answerButtons[i].setVisible(on);
	}
}

// ---------------- Save / load ----------------
// Endless is saved independently of campaign progress. AVL is the only structure in Endless.

// Writes the tree in preorder: each key followed by a space, "#" for an empty child
void EndlessScreen::writeTreePreorder(std::ofstream& out, TreeNode* node) const
{
	if (node == NULL)
	{
		out << "# ";
		return;
	}
	out << node->value << ' ';
	writeTreePreorder(out, node->left);
	writeTreePreorder(out, node->right);
}

// Converts a saved key token to an int by hand (digits only, like NumberInput::getValue)
bool EndlessScreen::parseKey(const std::string& token, int& key) const
{
	if (token.empty())
	{
		return false;
	}

	int result = 0;

	for (int i = 0; i < (int)token.length(); i++)
	{
		if (token[i] < '0' || token[i] > '9')
		{
			return false;
		}
		result = result * 10 + (token[i] - '0');

		// Keys are at most 99, so stop before a long token could overflow
		if (result > 99)
		{
			return false;
		}
	}

	key = result;
	return true;
}

// Reads a preorder tree written by writeTreePreorder; collects keys and counts tokens
bool EndlessScreen::readTreePreorder(std::ifstream& in, int values[], int& count, int& tokens, int depth)
{
	if (depth > 30 || tokens > 55)
	{
		return false;
	}

	std::string token;
	if (!(in >> token))
	{
		return false;
	}
	tokens++;

	if (token == "#")
	{
		return true;
	}

	int key = 0;
	if (!parseKey(token, key) || key < 1 || key > 99 || count >= 26)
	{
		return false;
	}

	for (int i = 0; i < count; i++)
	{
		if (values[i] == key)
		{
			return false;
		}
	}
	values[count] = key;
	count++;

	if (!readTreePreorder(in, values, count, tokens, depth + 1))
	{
		return false;
	}
	return readTreePreorder(in, values, count, tokens, depth + 1);
}

// Checks that the saved preorder tokens match this tree's exact shape and keys
bool EndlessScreen::compareTreePreorder(std::ifstream& in, TreeNode* node) const
{
	std::string token;
	if (!(in >> token))
	{
		return false;
	}

	if (node == NULL)
	{
		return token == "#";
	}

	if (token != intToString(node->value))
	{
		return false;
	}

	if (!compareTreePreorder(in, node->left))
	{
		return false;
	}
	return compareTreePreorder(in, node->right);
}

// Saves the current run to a temp file, then renames it over endless_save.txt
bool EndlessScreen::saveEndless()
{
	if (state != STATE_ROUND && state != STATE_RESULT)
	{
		return false;
	}

	std::ofstream file("endless_save.tmp", std::ios::trunc);
	if (!file)
	{
		return false;
	}

	file << "VAULT_ENDLESS_V1\n";
	file << state << ' ' << randomState << '\n';
	file << score << ' ' << round << ' ' << streak << ' ' << alarm << ' '
		<< correctCount << ' ' << survivalTime << '\n';
	file << insertRound << ' ' << roundKey << ' ' << roundDuration << ' ' << timeLeft << '\n';
	file << playerAnswer << ' ' << correctAnswer << ' ' << rotationCount << ' '
		<< lastPoints << ' ' << lastCorrect << ' ' << lastValid << ' ' << resultTimer << '\n';

	for (int i = 0; i < rotationCount; i++)
	{
		file << rotationCases[i] << ' ' << rotationPivots[i] << ' ';
	}
	file << '\n';

	writeTreePreorder(file, avl.getRoot());
	file << '\n';
	file.flush();

	if (!file.good())
	{
		return false;
	}
	file.close();

	if (std::rename("endless_save.tmp", "endless_save.txt") != 0)
	{
		// Windows rename cannot replace an existing destination.
		std::remove("endless_save.txt");
		if (std::rename("endless_save.tmp", "endless_save.txt") != 0)
		{
			return false;
		}
	}
	return true;
}

// Loads endless_save.txt; changes nothing unless every value and the tree are valid
bool EndlessScreen::loadEndless()
{
	std::ifstream file("endless_save.txt");
	std::string magic;
	if (!(file >> magic) || magic != "VAULT_ENDLESS_V1")
	{
		return false;
	}

	int loadedState = 0;
	unsigned int loadedRandom = 0;
	int loadedScore = 0;
	int loadedRound = 0;
	int loadedStreak = 0;
	int loadedAlarm = 0;
	int loadedCorrect = 0;
	float loadedSurvival = 0;
	int loadedInsert = 0;
	int loadedKey = 0;
	float loadedDuration = 0;
	float loadedTime = 0;
	int loadedAnswer = 0;
	int loadedCorrectAnswer = 0;
	int loadedRotations = 0;
	int loadedPoints = 0;
	int loadedLastCorrect = 0;
	int loadedValid = 0;
	float loadedResultTime = 0;

	if (!(file >> loadedState >> loadedRandom >> loadedScore >> loadedRound >> loadedStreak
		>> loadedAlarm >> loadedCorrect >> loadedSurvival >> loadedInsert >> loadedKey
		>> loadedDuration >> loadedTime >> loadedAnswer >> loadedCorrectAnswer
		>> loadedRotations >> loadedPoints >> loadedLastCorrect >> loadedValid >> loadedResultTime))
	{
		return false;
	}

	if ((loadedState != STATE_ROUND && loadedState != STATE_RESULT) || loadedRandom == 0 ||
		loadedScore < 0 || loadedRound < 1 || loadedStreak < 0 || loadedAlarm < 0 ||
		loadedAlarm >= ALARM_CAPACITY || loadedCorrect < 0 || loadedSurvival < 0 ||
		loadedInsert < 0 || loadedInsert > 1 || loadedKey < 1 || loadedKey > 99 ||
		loadedDuration < 2.5f || loadedDuration > 8.0f || loadedTime < 0 ||
		loadedTime > loadedDuration || loadedRotations < 0 || loadedRotations > MAX_ROTATIONS ||
		loadedLastCorrect < 0 || loadedLastCorrect > 1 || loadedValid != 1 ||
		loadedResultTime < 0 || loadedResultTime > 2.0f)
	{
		return false;
	}

	int cases[MAX_ROTATIONS] = {};
	int pivots[MAX_ROTATIONS] = {};
	for (int i = 0; i < loadedRotations; i++)
	{
		if (!(file >> cases[i] >> pivots[i]) || cases[i] < 1 || cases[i] > 4)
		{
			return false;
		}
	}

	int values[26] = {};
	int count = 0;
	int tokens = 0;
	std::streampos treeStart = file.tellg();
	if (!readTreePreorder(file, values, count, tokens, 0) || count < 1 || tokens != count * 2 + 1)
	{
		return false;
	}

	std::string trailing;
	if (file >> trailing)
	{
		return false;
	}

	// Validate a candidate using the actual AVL implementation, including recomputed metadata.
	AVL candidate;
	for (int i = 0; i < count; i++)
	{
		candidate.insert(values[i]);
	}
	if (!candidate.isValidAVL())
	{
		return false;
	}

	// Check exact tree shape, not just its keys.
	file.clear();
	file.seekg(treeStart);
	if (!compareTreePreorder(file, candidate.getRoot()))
	{
		return false;
	}
	if (candidate.countNodes() != count)
	{
		return false;
	}

	// Commit only after validation; insertion in preorder preserves a valid AVL tree's shape.
	avl.clear();
	for (int i = 0; i < count; i++)
	{
		avl.insert(values[i]);
	}
	if (!avl.isValidAVL())
	{
		return false;
	}
	if (loadedState == STATE_ROUND && !loadedInsert && !avl.contains(loadedKey))
	{
		return false;
	}

	score = loadedScore;
	round = loadedRound;
	streak = loadedStreak;
	alarm = loadedAlarm;
	correctCount = loadedCorrect;
	survivalTime = loadedSurvival;
	insertRound = loadedInsert != 0;
	roundKey = loadedKey;
	roundDuration = loadedDuration;
	timeLeft = loadedTime;
	playerAnswer = loadedAnswer;
	correctAnswer = loadedCorrectAnswer;
	rotationCount = loadedRotations;
	lastPoints = loadedPoints;
	lastCorrect = loadedLastCorrect != 0;
	lastValid = true;
	resultTimer = loadedResultTime;
	for (int i = 0; i < rotationCount; i++)
	{
		rotationCases[i] = cases[i];
		rotationPivots[i] = pivots[i];
	}
	randomState = loadedRandom;
	randomSeeded = true;

	treeView.setTree(avl.getRoot());
	treeView.clearMarks();
	if (loadedState == STATE_RESULT)
	{
		markResult();
	}
	else if (!insertRound)
	{
		TreeNode* deleted = avl.search(roundKey);
		if (deleted == NULL)
		{
			return false;
		}
		treeView.markNode(deleted->id, SandboxTreeView::STATE_VISITING, "DELETE");
	}

	state = loadedState;
	setAnswerButtonsVisible(state == STATE_ROUND);
	hasSavedRun = true;
	return true;
}

// Deletes the saved run (and any leftover temp file)
void EndlessScreen::discardEndlessSave()
{
	std::remove("endless_save.txt");
	std::remove("endless_save.tmp");
	hasSavedRun = false;
}

// ---------------- Helpers ----------------

// Seeds rand() once, using how long the player waited before the first game
void EndlessScreen::seedRandom()
{
	if (!randomSeeded)
	{
		randomState = (unsigned int)seedClock.getElapsedTime().asMicroseconds();
		if (randomState == 0) randomState = 1;
		randomSeeded = true;
	}
}

int EndlessScreen::nextRandom()
{
	randomState = randomState * 1664525 + 1013904223;
	return (int)(randomState % 2147483647);
}

// A random key 1-99 that is not in the tree yet (the tree never has more than 26 keys)
int EndlessScreen::randomMissingKey()
{
	int key = 1 + nextRandom() % 99;

	while (avl.contains(key))
	{
		key = 1 + nextRandom() % 99;
	}
	return key;
}

// A random key that is in the tree (picked from the inorder list)
int EndlessScreen::randomTreeKey()
{
	int keys[100];
	int count = 0;
	avl.inorder(keys, count);

	return keys[nextRandom() % count];
}

std::string EndlessScreen::caseName(int answerValue) const
{
	if (answerValue == AVL::CASE_LL)
	{
		return "LL";
	}
	if (answerValue == AVL::CASE_RR)
	{
		return "RR";
	}
	if (answerValue == AVL::CASE_LR)
	{
		return "LR";
	}
	if (answerValue == AVL::CASE_RL)
	{
		return "RL";
	}
	return "No rotation";
}

// "INSERT 42" or "DELETE 17"
std::string EndlessScreen::operationText() const
{
	if (insertRound)
	{
		return "INSERT " + intToString(roundKey);
	}
	return "DELETE " + intToString(roundKey);
}

// m:ss
std::string EndlessScreen::timeText(float seconds) const
{
	int total = (int)seconds;
	int secondsPart = total % 60;
	string padding = "";

	if (secondsPart < 10)
	{
		padding = "0";
	}
	return intToString(total / 60) + ":" + padding + intToString(secondsPart);
}

// "5/6 (83%)", rounds that timed out count as wrong
std::string EndlessScreen::accuracyText() const
{
	int answered = round;

	if (state == STATE_ROUND)
	{
		answered = round - 1;   // the current round has no answer yet
	}

	if (answered <= 0)
	{
		return "-";
	}
	return intToString(correctCount) + "/" + intToString(answered) + " (" +
		intToString(correctCount * 100 / answered) + "%)";
}

// Adds a message to the log, wrapping long messages at spaces (same as the Sandbox log)
void EndlessScreen::addLog(const string& message)
{
	bool error = isErrorMessage(message);
	bool first = true;
	string rest = message;

	while ((int)rest.length() > LOG_WIDTH)
	{
		int cut = LOG_WIDTH;

		while (cut > 0 && rest[cut] != ' ')
		{
			cut--;
		}

		if (cut == 0)
		{
			pushLogLine(rest.substr(0, LOG_WIDTH), first, error);
			rest = rest.substr(LOG_WIDTH);
		}
		else
		{
			pushLogLine(rest.substr(0, cut), first, error);
			rest = rest.substr(cut + 1);
		}

		first = false;
	}

	pushLogLine(rest, first, error);
}

// Appends one line; when the log is full the oldest line is dropped
void EndlessScreen::pushLogLine(const string& line, bool startsMessage, bool isError)
{
	if (logCount == LOG_LINES)
	{
		for (int i = 1; i < LOG_LINES; i++)
		{
			logLines[i - 1] = logLines[i];
			logStarts[i - 1] = logStarts[i];
			logError[i - 1] = logError[i];
		}

		logCount--;
	}

	logLines[logCount] = line;
	logStarts[logCount] = startsMessage;
	logError[logCount] = isError;
	logCount++;
}

// Wrong answers, timeouts and failed checks get a red marker
bool EndlessScreen::isErrorMessage(const string& message) const
{
	string words[4] = { "alarm", "= false", "Caught", "time up" };

	for (int i = 0; i < 4; i++)
	{
		if (message.find(words[i]) != string::npos)
		{
			return true;
		}
	}
	return false;
}

bool EndlessScreen::isMenuRequested() const
{
	return menuRequested;
}

void EndlessScreen::clearMenuRequest()
{
	menuRequested = false;
}

bool EndlessScreen::isLeaderboardRequested() const
{
	return leaderboardRequested;
}

void EndlessScreen::clearLeaderboardRequest()
{
	leaderboardRequested = false;
}

void EndlessScreen::setLeaderboardPath(const string& path)
{
	leaderboardPath = path;
	refreshBest();
}

int EndlessScreen::getNewRank() const
{
	return newRank;
}

bool EndlessScreen::isNameSaved() const
{
	return nameSaved;
}

int EndlessScreen::getState() const
{
	return state;
}

int EndlessScreen::getScore() const
{
	return score;
}

int EndlessScreen::getBestScore() const
{
	return bestScore;
}

int EndlessScreen::getRound() const
{
	return round;
}

int EndlessScreen::getStreak() const
{
	return streak;
}

int EndlessScreen::getAlarm() const
{
	return alarm;
}

float EndlessScreen::getTimeLeft() const
{
	return timeLeft;
}

bool EndlessScreen::isInsertRound() const
{
	return insertRound;
}

int EndlessScreen::getRoundKey() const
{
	return roundKey;
}

TreeNode* EndlessScreen::getTreeRoot()
{
	return avl.getRoot();
}

// ---------------- Drawing ----------------

// Draws a texture stretched to a rectangle (same as GameplayScreen::drawImage)
void EndlessScreen::drawImage(RenderTarget& target, const Texture& texture, Vector2f position, Vector2f size) const
{
	Vector2u original = texture.getSize();

	if (original.x == 0 || original.y == 0)
	{
		return;
	}

	Sprite sprite(texture);
	sprite.setPosition(position);
	sprite.setScale({ size.x / original.x, size.y / original.y });
	target.draw(sprite);
}

// Plain text, top-left at position
void EndlessScreen::drawText(RenderTarget& target, const string& value, unsigned int size,
	Vector2f position, Color color) const
{
	Text text(font, value, size);
	text.setFillColor(color);
	text.setPosition(position);
	target.draw(text);
}

// Text centred on a point, optionally bold
void EndlessScreen::drawCenteredText(RenderTarget& target, const string& value, unsigned int size,
	Vector2f center, Color color, bool bold) const
{
	Text text(font, value, size);

	if (bold)
	{
		text.setStyle(Text::Bold);
	}

	text.setFillColor(color);

	FloatRect bounds = text.getLocalBounds();
	text.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
	text.setPosition(center);
	target.draw(text);
}

// Left panel: score, round, streak, survival time, accuracy, VALID AVL line and best score
void EndlessScreen::drawStatusPanel(RenderTarget& target) const
{
	if (missionLoaded)
	{
		drawImage(target, missionTexture, { 18.0f, 185.0f }, { 390.0f, 425.0f });
	}

	drawCenteredText(target, "VAULT STATUS", 27, { 208.0f, 325.0f }, Color(255, 219, 145), true);

	Color body(244, 226, 202);
	Color gold(255, 217, 132);
	float x = 67.0f;
	float y = 345.0f;
	float row = 26.0f;

	drawText(target, "Score: " + intToString(score), 21, { x, y }, gold);
	drawText(target, "Round: " + intToString(round), 19, { x, y + row }, body);
	drawText(target, "Streak: " + intToString(streak), 19, { x, y + 2.0f * row }, body);
	drawText(target, "Time: " + timeText(survivalTime), 19, { x, y + 3.0f * row }, body);
	drawText(target, "Accuracy: " + accuracyText(), 19, { x, y + 4.0f * row }, body);

	// isValidAVL() result in words, never colour alone
	if (lastValid)
	{
		drawText(target, "VALID AVL: YES", 19, { x, y + 5.0f * row }, Color(150, 220, 140));
	}
	else
	{
		drawText(target, "VALID AVL: NO", 19, { x, y + 5.0f * row }, Color(255, 130, 120));
	}

	drawText(target, "Top score: " + intToString(bestScore), 17, { x, y + 6.0f * row + 4.0f }, body);
}

// Right panel: event log on the parchment, dark brown text, green/red markers and dividers
void EndlessScreen::drawLogPanel(RenderTarget& target) const
{
	if (logLoaded)
	{
		drawImage(target, logTexture, { 1195.0f, 185.0f }, { 390.0f, 425.0f });
	}

	drawCenteredText(target, "EVENT LOG", 25, { 1390.0f, 270.0f }, Color(255, 226, 171), true);

	for (int i = 0; i < logCount; i++)
	{
		float y = 305.0f + 20.0f * i;

		if (logStarts[i])
		{
			if (i > 0)
			{
				RectangleShape divider({ 275.0f, 1.0f });
				divider.setPosition({ 1252.0f, y - 2.0f });
				divider.setFillColor(Color(151, 111, 74, 90));
				target.draw(divider);
			}

			CircleShape marker(4.0f);
			marker.setPosition({ 1243.0f, y + 5.0f });

			if (logError[i])
			{
				marker.setFillColor(Color(170, 52, 44));
			}
			else
			{
				marker.setFillColor(Color(51, 125, 64));
			}

			target.draw(marker);
		}

		drawText(target, logLines[i], 15, { 1256.0f, y }, Color(65, 39, 31));
	}
}

// Operation card (campaign feedback-box style) with the countdown bar under it
void EndlessScreen::drawOperationCard(RenderTarget& target) const
{
	FloatRect card({ 500.0f, 212.0f }, { 600.0f, 66.0f });

	RectangleShape shadow(card.size);
	shadow.setPosition({ card.position.x + 4.0f, card.position.y + 6.0f });
	shadow.setFillColor(Color(7, 5, 18, 170));
	target.draw(shadow);

	RectangleShape box(card.size);
	box.setPosition(card.position);
	box.setFillColor(Color(33, 23, 52, 245));
	box.setOutlineColor(Color(241, 187, 87));
	box.setOutlineThickness(3.0f);
	target.draw(box);

	RectangleShape inner({ card.size.x - 12.0f, card.size.y - 12.0f });
	inner.setPosition({ card.position.x + 6.0f, card.position.y + 6.0f });
	inner.setFillColor(Color(47, 32, 66, 220));
	inner.setOutlineThickness(1.0f);
	inner.setOutlineColor(Color(255, 218, 140, 90));
	target.draw(inner);

	Vector2f center({ 800.0f, 245.0f });

	if (state == STATE_ROUND)
	{
		drawText(target, "ROUND " + intToString(round), 16, { 518.0f, 235.0f }, Color(220, 200, 235));
		drawCenteredText(target, operationText(), 34, center, Color(255, 226, 165), true);
	}
	else if (state == STATE_RESULT)
	{
		string first = caseName(correctAnswer);

		if (rotationCount > 0)
		{
			first += " at " + intToString(rotationPivots[0]);
		}

		if (playerAnswer == ANSWER_TIMEOUT)
		{
			drawCenteredText(target, "TIME UP! It was " + first, 26, center, Color(255, 160, 145), true);
		}
		else if (lastCorrect)
		{
			drawCenteredText(target, "CORRECT! " + first + "  +" + intToString(lastPoints), 26, center,
				Color(255, 221, 137), true);
		}
		else
		{
			drawCenteredText(target, "WRONG! It was " + first, 26, center, Color(255, 160, 145), true);
		}
	}
	else
	{
		drawCenteredText(target, "Predict the rotation", 26, center, Color(255, 226, 165), true);
	}

	// Countdown bar: wood track, gold fill that turns red in the last 30%
	FloatRect bar({ 500.0f, 288.0f }, { 600.0f, 16.0f });

	RectangleShape track(bar.size);
	track.setPosition(bar.position);
	track.setFillColor(Color(70, 40, 22, 230));
	track.setOutlineThickness(2.0f);
	track.setOutlineColor(Color(151, 111, 74));
	target.draw(track);

	float fraction = 0.0f;

	if (roundDuration > 0.0f)
	{
		fraction = timeLeft / roundDuration;
	}

	if (fraction > 1.0f)
	{
		fraction = 1.0f;
	}

	RectangleShape fill({ bar.size.x * fraction, bar.size.y });
	fill.setPosition(bar.position);

	if (fraction < 0.3f)
	{
		fill.setFillColor(Color(210, 70, 55));
	}
	else
	{
		fill.setFillColor(Color(255, 196, 75));
	}
	target.draw(fill);

	string label = "";

	if (state == STATE_ROUND)
	{
		int tenths = (int)(timeLeft * 10.0f);
		label = intToString(tenths / 10) + "." + intToString(tenths % 10) + " s";
	}
	else if (state == STATE_RESULT)
	{
		label = "paused";
	}

	drawText(target, label, 16, { 1108.0f, 285.0f }, Color(255, 226, 177));
}

// Dark overlay plus the campaign result-popup panel (GameplayScreen::drawResultPopup)
void EndlessScreen::drawPopupFrame(RenderTarget& target) const
{
	RectangleShape overlay({ 1600.0f, 900.0f });
	overlay.setFillColor(Color(5, 3, 15, 190));
	target.draw(overlay);

	RectangleShape shadow({ 650.0f, 420.0f });
	shadow.setPosition({ 479.0f, 249.0f });
	shadow.setFillColor(Color(0, 0, 0, 170));
	target.draw(shadow);

	RectangleShape panel({ 650.0f, 420.0f });
	panel.setPosition({ 475.0f, 245.0f });
	panel.setFillColor(Color(34, 23, 54));
	panel.setOutlineThickness(5.0f);
	panel.setOutlineColor(Color(245, 191, 85));
	target.draw(panel);

	RectangleShape inner({ 622.0f, 392.0f });
	inner.setPosition({ 489.0f, 259.0f });
	inner.setFillColor(Color::Transparent);
	inner.setOutlineThickness(2.0f);
	inner.setOutlineColor(Color(160, 110, 65));
	target.draw(inner);
}

// Title card: how to play, Start button (or Enter) and the best score of this session
void EndlessScreen::drawStartCard(RenderTarget& target) const
{
	drawPopupFrame(target);

	Color body(255, 240, 205);

	drawCenteredText(target, "ENDLESS MODE", 43, { 800.0f, 300.0f }, Color(255, 219, 110), true);
	drawCenteredText(target, "Each round the vault inserts or deletes one AVL key.", 21, { 800.0f, 360.0f }, body, false);
	drawCenteredText(target, "Predict the rotation before the time runs out:", 21, { 800.0f, 390.0f }, body, false);
	drawCenteredText(target, "1 No rotation    2 LL    3 RR    4 LR    5 RL", 22, { 800.0f, 425.0f },
		Color(255, 225, 175), true);
	drawCenteredText(target, "Wrong answer: alarm +2.  Time up: alarm +1.", 21, { 800.0f, 462.0f }, body, false);
	drawCenteredText(target, "Alarm 10/10 and the guards catch you.", 21, { 800.0f, 492.0f }, body, false);
	drawCenteredText(target, "Leaderboard top score: " + intToString(bestScore), 23, { 800.0f, 532.0f },
		Color(255, 225, 175), false);

	startButton.draw(target, font);
	drawCenteredText(target, hasSavedRun ? "Enter: New game     C: Continue saved run" : "or press Enter", 16,
		{ 800.0f, 636.0f }, Color(220, 200, 235), false);
}

// Game-over card: survival time, rounds, accuracy, score, Retry / Menu
void EndlessScreen::drawGameOverCard(RenderTarget& target) const
{
	drawPopupFrame(target);

	Color stats(255, 225, 175);

	Color gold(255, 219, 110);

	drawCenteredText(target, "CAUGHT!", 43, { 800.0f, 296.0f }, Color(255, 110, 100), true);
	drawCenteredText(target, "The alarm is full (10/10).", 21, { 800.0f, 340.0f }, Color(255, 220, 205), false);
	drawCenteredText(target, "Survived " + timeText(survivalTime) + "    Rounds " + intToString(round) +
		"    Accuracy " + accuracyText(), 21, { 800.0f, 378.0f }, stats, false);
	drawCenteredText(target, "Score: " + intToString(score), 32, { 800.0f, 422.0f }, gold, true);

	if (isEnteringName())
	{
		// New top-10 score: name box (already focused) and Save; Enter saves too
		drawCenteredText(target, "New high score! Rank #" + intToString(newRank), 25, { 800.0f, 466.0f }, gold, true);
		drawText(target, "Name:", 22, { 545.0f, 509.0f }, Color(255, 217, 132));
		nameInput.draw(target, font);
		saveButton.draw(target, font);
		drawCenteredText(target, "Letters, digits and spaces - Enter = Save", 16, { 800.0f, 600.0f },
			Color(220, 200, 235), false);
		return;
	}

	if (nameSaved)
	{
		drawCenteredText(target, "Saved as " + savedName + " - rank #" + intToString(newRank), 25,
			{ 800.0f, 470.0f }, gold, true);
	}
	else
	{
		drawCenteredText(target, "Not in the top 10 this time.", 21, { 800.0f, 466.0f }, stats, false);
	}

	drawCenteredText(target, "Leaderboard top score: " + intToString(bestScore), 19, { 800.0f, 515.0f }, stats, false);

	retryButton.draw(target, font);
	menuButton.draw(target, font);
	leaderboardButton.draw(target, font);
}

// Whole screen in the campaign layout: background, title, alarm, panels, card, vault, buttons
void EndlessScreen::draw(RenderTarget& target)
{
	if (backgroundLoaded)
	{
		drawImage(target, backgroundTexture, { 0.0f, 0.0f }, { 1600.0f, 900.0f });
	}
	else
	{
		RectangleShape background({ 1600.0f, 900.0f });
		background.setFillColor(Color(30, 21, 53));
		target.draw(background);
	}

	if (alarmLoaded)
	{
		drawImage(target, alarmTexture, { 505.0f, 100.0f }, { 590.0f, 100.0f });
	}

	// Campaign-style framed title panels
	RectangleShape gameTitleBox({ 360.0f, 76.0f });
	gameTitleBox.setPosition({ 18.0f, 14.0f });
	gameTitleBox.setFillColor(Color(55, 16, 70, 235));
	gameTitleBox.setOutlineColor(Color(227, 153, 57));
	gameTitleBox.setOutlineThickness(3.0f);
	target.draw(gameTitleBox);

	RectangleShape modeTitleBox({ 530.0f, 76.0f });
	modeTitleBox.setPosition({ 535.0f, 14.0f });
	modeTitleBox.setFillColor(Color(55, 16, 70, 235));
	modeTitleBox.setOutlineColor(Color(227, 153, 57));
	modeTitleBox.setOutlineThickness(3.0f);
	target.draw(modeTitleBox);

	drawCenteredText(target, "VAULT HEIST", 35, { 198.0f, 42.0f }, Color(255, 213, 120), true);
	drawCenteredText(target, "Esc = menu", 15, { 198.0f, 72.0f }, Color(220, 200, 235), false);
	drawCenteredText(target, "Endless Mode", 30, { 800.0f, 52.0f }, Color(255, 226, 165), true);
	drawText(target, "ALARM: " + intToString(alarm) + "/" + intToString(ALARM_CAPACITY), 26, { 660.0f, 128.0f },
		Color(255, 226, 177));

	drawStatusPanel(target);
	drawLogPanel(target);

	if (state == STATE_ROUND || state == STATE_RESULT)
	{
		drawOperationCard(target);
		treeView.draw(target, font);

		for (int i = 0; i < ANSWER_COUNT; i++)
		{
			answerButtons[i].draw(target, font);
		}
	}

	if (state == STATE_START)
	{
		drawStartCard(target);
	}
	else if (state == STATE_GAME_OVER)
	{
		drawGameOverCard(target);
	}
}
