#include "GameplayScreen.h"
#include "NumberToString.h"
#include <string>

// Convert the player's numeric input into an integer
int GameplayScreen::stringToInt(const string& value) const
{
	int result = 0;
	int start = 0;
	bool negative = false;

	if (!value.empty() && value[0] == '-')
	{
		negative = true;
		start = 1;
	}

	for (int i = start; i < static_cast<int>(value.size()); i++)
	{
		result = result * 10 + (value[i] - '0');
	}

	return negative ? -result : result;
}

// Set up the screen, load shared UI assets, and start each gameplay flag in a safe state.
GameplayScreen::GameplayScreen()
{
	historyCount = 0;
	checkpointCount = 0;
	rebuildingHistory = false;
	replayMode = false;
	replayPlaying = false;
	replayStep = 0;
	for (int i = 0; i < MAX_HISTORY; i++) history[i] = NULL;
	audioManager = nullptr;
	lastAudioHoveredChest = -1;
	resetStructureView();
	heapView.setArea(FloatRect({ 420.0f, 207.0f }, { 755.0f, 570.0f }));
	selectedHeapIndex = -1;
	numberInput.setArea(206.0f, 842.0f, 183.0f, 30.0f);
	backgroundLoaded = false;
	alarmLoaded = alarmTexture.loadFromFile("assets/images/ui/alarm_panel.png");
	missionLoaded = missionTexture.loadFromFile("assets/images/ui/mission_panel.png");
	logLoaded = logTexture.loadFromFile("assets/images/ui/action_log_panel.png");

	fontLoaded = font.openFromFile("assets/fonts/corbel.ttf");

	if (!fontLoaded)
	{
		fontLoaded = font.openFromFile("assets/fonts/georgiab.ttf");
	}

	loaded = false;
	hintsUsed = 0;
	lastWrongNode = -1;
	logCount = 0;
	feedback = "Choose the next chest.";

	hintHovered = false;
	resetHovered = false;
	hintPressed = false;
	resetPressed = false;

	levelFailed = false;

	popupRetryHovered = false;
	popupNextHovered = false;
	popupSelectHovered = false;

	popupRetryPressed = false;
	popupNextPressed = false;
	popupSelectPressed = false;

	requestedAction = 0;
	selectedNode = -1;
	avlDragPivotId = -1;
	avlDragStart = { 0.0f, 0.0f };
	typedValue = "";
	numberInput.clear();
	draggedToken = -1;
	pruningScore = 0;
	for (int i = 0; i < 100; i++) reconstructionUsed[i] = false;
}

bool GameplayScreen::insideStructure(Vector2f point) const
{
	return point.x >= 420.0f && point.x <= 1175.0f &&
		point.y >= 207.0f && point.y <= 777.0f;
}

void GameplayScreen::resetStructureView()
{
	structureView = View(FloatRect({ 420.0f, 207.0f }, { 755.0f, 570.0f }));
	structureView.setViewport(FloatRect({ 420.0f / 1600.0f, 207.0f / 900.0f },
		{ 755.0f / 1600.0f, 570.0f / 900.0f }));
	panningStructure = false;
}

Vector2f GameplayScreen::structurePoint(Vector2i pixel, RenderWindow& window) const
{
	Vector2f screen = window.mapPixelToCoords(pixel);
	if (insideStructure(screen))
	{
		return window.mapPixelToCoords(pixel, structureView);
	}
	return screen;
}

// Use the audio manager owned by the main game
void GameplayScreen::setAudioManager(AudioManager* manager)
{
	audioManager = manager;
}

// This checks whether the mouse is inside the Retry, Level Select, or Next Level button.
void GameplayScreen::updatePopupHover(Vector2f mousePosition)
{
	FloatRect retryArea({ 520.0f, 550.0f }, { 170.0f, 65.0f });
	FloatRect selectArea({ 710.0f, 550.0f }, { 185.0f, 65.0f });
	FloatRect nextArea({ 915.0f, 550.0f }, { 170.0f, 65.0f });

	popupRetryHovered = retryArea.contains(mousePosition);
	popupSelectHovered = selectArea.contains(mousePosition);
	popupNextHovered = controller.isCompleted() && nextArea.contains(mousePosition);
}

// Show the win or loss summary above the paused gameplay screen.
void GameplayScreen::drawResultPopup(RenderWindow& window)
{
	bool completed = controller.isCompleted();

	if (!completed && !levelFailed)
	{
		return;
	}

	// Darken the gameplay screen.
	RectangleShape overlay({ 1600.0f, 900.0f });
	overlay.setFillColor(Color(5, 3, 15, 190));
	window.draw(overlay);

	// Popup shadow.
	RectangleShape shadow({ 650.0f, 420.0f });
	shadow.setPosition({ 479.0f, 249.0f });
	shadow.setFillColor(Color(0, 0, 0, 170));
	window.draw(shadow);

	// Main popup panel.
	RectangleShape panel({ 650.0f, 420.0f });
	panel.setPosition({ 475.0f, 245.0f });
	panel.setFillColor(Color(34, 23, 54));
	panel.setOutlineThickness(5.0f);
	panel.setOutlineColor(Color(245, 191, 85));
	window.draw(panel);

	// Decorative inner border.
	RectangleShape inner({ 622.0f, 392.0f });
	inner.setPosition({ 489.0f, 259.0f });
	inner.setFillColor(Color::Transparent);
	inner.setOutlineThickness(2.0f);
	inner.setOutlineColor(Color(160, 110, 65));
	window.draw(inner);

	if (completed)
	{
		drawCenteredText(window, "LEVEL COMPLETE!", 43,
			{ 800.0f, 315.0f },
			Color(255, 219, 110), true);

		drawCenteredText(window,
			controller.getMode() == 10 ? "Sorted keys formed a long corridor!" : "The vault has been conquered!", 25,
			{ 800.0f, 385.0f }, Color(255, 240, 205));
		if (controller.getMode() == 10)
			drawCenteredText(window, "AVL rotations restore balance and shorten searches.", 18,
				{ 800.0f, 414.0f }, Color(255, 225, 175));
	}
	else
	{
		drawCenteredText(window, "VAULT FAILED!", 43,
			{ 800.0f, 315.0f },
			Color(255, 110, 100), true);

		drawCenteredText(window, "The alarm has been triggered!", 25,
			{ 800.0f, 385.0f },
			Color(255, 220, 205));
	}

	drawCenteredText(window,
		"Mistakes: " + intToString(controller.getMistakes()),
		23, { 800.0f, 445.0f },
		Color(255, 225, 175));

	drawCenteredText(window,
		(controller.getMode() == 9 ? "Pruning Bonus: " + intToString(pruningScore) :
			"Hints Used: " + intToString(hintsUsed)),
		23, { 800.0f, 480.0f },
		Color(255, 225, 175));

	// Show the same campaign score and star rating used when saving the result.
	drawCenteredText(window,
		"Steps: " + intToString(getStepsTaken()) + "/" + intToString(getOptimalSteps()) +
		"   Score: " + intToString(getScore()) +
		"   Stars: " + intToString(getEarnedStars()),
		18, { 800.0f, 521.0f }, Color(255, 230, 185));

	drawButton(window, "Retry",
		FloatRect({ 520.0f, 550.0f }, { 170.0f, 65.0f }),
		popupRetryHovered, popupRetryPressed, true);

	drawButton(window, "Level Select",
		FloatRect({ 710.0f, 550.0f }, { 185.0f, 65.0f }),
		popupSelectHovered, popupSelectPressed, true);

	if (completed)
	{
		drawButton(window, "Next Level",
			FloatRect({ 915.0f, 550.0f }, { 170.0f, 65.0f }),
			popupNextHovered, popupNextPressed, true);
	}
}


// Only highlight Hint when the challenge is active and hints remain.
void GameplayScreen::updateButtonHover(Vector2f mousePosition)
{
	FloatRect hintArea({ 1090.0f, 805.0f }, { 185.0f, 70.0f });
	FloatRect resetArea({ 1295.0f, 805.0f }, { 185.0f, 70.0f });

	bool hintEnabled = hintsUsed < manager.getLevel().maxHints && controller.isActive();

	hintHovered = hintEnabled && hintArea.contains(mousePosition);
	resetHovered = resetArea.contains(mousePosition);
}


// Start a fresh attempt: load the level, prepare its structure, and reset the UI.
bool GameplayScreen::loadLevel(const string& filePath)
{
	if (!rebuildingHistory)
	{
		clearHistory();
		resetStructureView();
	}
	loaded = false;
	levelFailed = false;
	currentLevelPath = filePath;

	lastAudioHoveredChest = -1;
	if (!manager.loadLevel(filePath))
	{
		feedback = "Could not load level: " + filePath;
		return false;
	}

	// Each act uses its own background
	int act = manager.getLevel().act;
	if (act < 1 || act > 4)
	{
		feedback = "Invalid act number for background.";
		return false;
	}
	string backgroundPath = "assets/images/backgrounds/act" + intToString(act) + ".png";
	backgroundLoaded = backgroundTexture.loadFromFile(backgroundPath);

	if (!controller.startChallenge(manager))
	{
		feedback = "This challenge is not supported yet.";
		return false;
	}

	TreeNode* root = NULL;

	if (manager.getBinaryTree() != NULL)
	{
		root = manager.getBinaryTree()->getRoot();
	}
	else if (manager.getBST() != NULL)
	{
		root = manager.getBST()->getRoot();
	}
	else if (manager.getAVL() != NULL)
	{
		root = manager.getAVL()->getRoot();
	}


	// TreeRenderer calculates a layout from the actual tree shape.
	// Keep large chests on small trees and reduce their size gently.
	renderer.setTree(root);
	renderer.setHideUnopenedValues(controller.getMode() == 2);
	renderer.setSelectedNode(-1);


	// Reset gameplay state.
	selectedHeapIndex = -1;
	heapView.clearHighlight();
	if (act == 4)
	{
		refreshHeapView();
	}
	hintsUsed = 0;
	lastWrongNode = -1;
	logCount = 0;

	selectedNode = -1;
	avlDragPivotId = -1;
	avlDragStart = { 0.0f, 0.0f };
	typedValue = "";
	numberInput.clear();
	draggedToken = -1;
	pruningScore = 0;
	for (int i = 0; i < 100; i++)
	{
		reconstructionUsed[i] = false;
	}

	hintHovered = false;
	resetHovered = false;
	hintPressed = false;
	resetPressed = false;

	popupRetryHovered = false;
	popupNextHovered = false;
	popupSelectHovered = false;

	popupRetryPressed = false;
	popupNextPressed = false;
	popupSelectPressed = false;

	requestedAction = 0;

	// Set instructions based on challenge type.
	int mode = controller.getMode();

	if (mode == 1)
	{
		feedback = "Select chests in " +
			manager.getLevel().traversalType + " order.";
	}
	else if (mode == 2)
	{
		feedback = "Select a position and enter its correct value.";
	}
	else if (mode == 3)
	{
		feedback = "Click a node, type its height, press Enter.";
	}
	else if (mode == 4)
	{
		feedback = "Click target 1, target 2, LCA, then trace the connecting path.";
	}
	else if (mode == 5)
	{
		feedback = "Click nodes bottom-up to swap.";
	}
	else if (mode == 6) feedback = "Follow the BST search path to the target.";
	else if (mode == 7) feedback = "Follow the BST path, then press L or R to insert.";
	else if (mode == 8) feedback = "Click target; press 1 leaf, 2 one-child, 3 two-child.";
	else if (mode == 9) feedback = "Collect range keys in ascending order.";
	else if (mode == 10) feedback = "Press SPACE for each sorted delivery. Watch the corridor grow.";
	else if (mode == 11) feedback = "Press SPACE to delete a key, then click every RED badge.";
	else if (mode == 12) feedback = "SPACE: insert. Select pivot chest, then L or R to rotate.";
	else if (mode == 13) feedback = "SPACE: insert. Choose case 3 LR or 4 RL; rotate twice.";
	else if (mode == 14) feedback = "Predict BEFORE insertion: 0 None, 1 LL, 2 RR, 3 LR, 4 RL.";
	else if (mode == 15) feedback = "Click the rank-search path from root using RIGHT subtree sizes.";
	else if (mode == 16) feedback = "Build the max heap: click two chests to swap.";
	else if (mode == 17) feedback = "Repair the heap: swap a larger child with its parent.";
	else if (mode == 18) feedback = "Click ROOT then LAST chest to extract; repair with swaps.";
	else if (mode == 19) feedback = "Build bottom-up; click ROOT then LAST to extract. Moves cost alarm.";
	else if (mode == 20) feedback = "Build bottom-up; click ROOT then LAST; sort ascending.";

	loaded = true;
	return true;
}


// Keep the five most recent actions, dropping the oldest when the log is full.
void GameplayScreen::addLog(const string& message)
{
	if (logCount < 5)
	{
		actionLog[logCount++] = message;
		return;
	}

	for (int i = 1; i < 5; i++)
	{
		actionLog[i - 1] = actionLog[i];
	}

	actionLog[4] = message;
}

// Handle a normal chest selection and mark correct or incorrect choices visually.
void GameplayScreen::clickChest(int nodeId)
{
	if (lastWrongNode >= 0)
	{
		renderer.setChestState(lastWrongNode, 0);
		lastWrongNode = -1;
	}

	int result = controller.selectNode(nodeId);

	// 0 no action, 1 correct action, 2 wrong action, 3 correct action that completes the challenge
	if (result == 1 || result == 3)
	{
		renderer.setChestState(nodeId, 1);

		if (result == 3)
		{
			feedback = "Vault cleared! Route challenge complete.";
			addLog("Traversal completed!");
		}
		else
		{
			feedback = "Correct chest! Continue.";
			addLog("Correct chest opened.");
		}
	}
	else if (result == 2)
	{
		renderer.setChestState(nodeId, 2);
		lastWrongNode = nodeId;

		feedback = "Wrong chest! Try the same step.";
		addLog("Wrong chest - alarm increased.");
	}

	if (!controller.isCompleted() &&
		controller.getAlarm() >= controller.getAlarmLimit())
	{
		levelFailed = true;
		feedback = "Vault failed! Alarm limit reached.";
	}
}

// Reloading the level also resets the controller, input, and screen state.
void GameplayScreen::reset()
{
	if (!currentLevelPath.empty())
	{
		loadLevel(currentLevelPath);
	}
}

// Turn a traversal array into readable comma-separated text.
// It is useful for displaying preorder, inorder, or postorder sequences.
string GameplayScreen::sequenceText(const int values[], int count) const
{
	string result;
	for (int i = 0; i < count; i++)
	{
		if (i > 0)
		{
			result += ", ";
		}
		result += intToString(values[i]);
	}
	return result;
}

// Translate controller results into feedback, chest states, and alarm failure.
void GameplayScreen::handleChallengeResult(int result, int nodeId)
{
	if (result == 0)
	{
		return;
	}
	if (result == 2)
	{
		feedback = "Incorrect answer! Alarm increased.";
		addLog("Wrong answer - alarm +1");
	}
	else
	{
		if (nodeId >= 0) renderer.setChestState(nodeId, 1);
		feedback = result == 3 ? "Vault cleared! Challenge complete." : "Correct! Continue the mission.";
		addLog(result == 3 ? "Challenge completed!" : "Correct answer.");
	}
	if (!controller.isCompleted() && controller.getAlarm() >= controller.getAlarmLimit())
	{
		levelFailed = true;
		feedback = "Vault failed! Alarm limit reached.";
	}
}

// Send the current numeric answer to the controller for validation.
void GameplayScreen::submitTypedValue()
{
	if (typedValue.empty() || typedValue == "-") return;
	int mode = controller.getMode();
	if (mode == 2) return; // Reconstruction submits when a slot is clicked.
	if (mode == 3 && selectedNode < 0 && controller.getProgress() < controller.getTotalSteps() - 1)
	{
		feedback = "Select a chest before entering its height.";
		return;
	}
	int number = stringToInt(typedValue);
	int id = (mode == 10 || (mode == 3 && controller.getProgress() == controller.getTotalSteps() - 1)) ? -1 : selectedNode;
	int result = controller.submitValue(id, number);
	handleChallengeResult(result, id);
	if (result == 1 || result == 3)
	{
		selectedNode = -1;
		renderer.setSelectedNode(-1);
		typedValue = "";
		numberInput.clear();

		if (mode == 3 &&
			controller.getProgress() == controller.getTotalSteps() - 1)
		{
			feedback = "All heights correct! Enter the diameter in EDGES.";
		}
	}
}

// Release the dynamically stored input events when the screen is destroyed.
GameplayScreen::~GameplayScreen()
{
	clearHistory();
}

// Free saved events and return undo and replay to their initial state.
void GameplayScreen::clearHistory()
{
	for (int i = 0; i < historyCount; i++) 
	{
		delete history[i]; 
		history[i] = NULL; 
	}
	historyCount = 0;
	checkpointCount = 0;
	replayMode = false;
	replayPlaying = false;
	replayStep = 0;
}

// Save meaningful player inputs so previous states can be reconstructed later.
void GameplayScreen::recordInput(const Event& event)
{
	if (historyCount >= MAX_HISTORY || checkpointCount >= MAX_HISTORY)
	{
		return;
	}
	bool press = event.is<Event::MouseButtonPressed>();
	bool release = event.is<Event::MouseButtonReleased>();
	bool key = event.is<Event::KeyPressed>();
	bool typed = event.is<Event::TextEntered>();
	bool buttonHover = false;
	if (event.is<Event::MouseMoved>())
	{
		// Keep hover transitions used by existing hint/reset and popup buttons.
		buttonHover = hintHovered || resetHovered || popupRetryHovered ||
			popupNextHovered || popupSelectHovered;
	}
	if (!press && !release && !key && !typed && !buttonHover)
	{
		return;
	}
	// Own a copy because the original SFML event will not stay alive.
	history[historyCount++] = new Event(event);
	if (release || key)
	{
		checkpoints[checkpointCount++] = historyCount;
	}
}

// Rebuild the level by replaying inputs instead of copying the entire tree.
void GameplayScreen::restoreHistory(int eventCount, RenderWindow& window)
{
	if (currentLevelPath.empty())
	{
		return;
	}
	rebuildingHistory = true;
	AudioManager* savedAudio = audioManager; 
	// It temporarily disables audio so old sounds don't play during reconstruction
	audioManager = NULL;
	loadLevel(currentLevelPath);
	for (int i = 0; i < eventCount; i++)
	{
		processGameEvent(*history[i], window);
	}
	audioManager = savedAudio;
	rebuildingHistory = false;
}

// Discard the latest checkpoint and reconstruct the preceding game state.
void GameplayScreen::undoLast(RenderWindow& window)
{
	if (checkpointCount <= 0) 
	{
		feedback = "Nothing to undo.";
		return; 
	}
	--checkpointCount;
	int previous = checkpointCount > 0 ? checkpoints[checkpointCount - 1] : 0;
	for (int i = previous; i < historyCount; i++) 
	{
		delete history[i]; 
		history[i] = NULL;
	}
	historyCount = previous;
	restoreHistory(previous, window);
	feedback = "Last input undone. Press F5 to replay.";
}

// Jump to a replay checkpoint by restoring the matching number of events.
void GameplayScreen::replayTo(int step, RenderWindow& window)
{
	if (step < 0)
	{
		step = 0;
	}
	if (step > checkpointCount)
	{
		step = checkpointCount;
	}
	replayStep = step;
	// Replay step zero is the untouched level; later steps use saved event counts.
	int eventCount = step == 0 ? 0 : checkpoints[step - 1];
	restoreHistory(eventCount, window);
}

// Begin playback from the initial state if any actions were recorded.
void GameplayScreen::startReplay(RenderWindow& window)
{
	if (checkpointCount == 0) 
	{
		feedback = "No actions to replay.";
		return;
	}
	replayMode = true;
	replayPlaying = true;
	replayStep = 0;
	replayTo(0, window);
	replayClock.restart();
}

// Handle replay shortcuts first, then record ordinary gameplay input.
void GameplayScreen::handleEvent(const Event& event, RenderWindow& window)
{
	if (!loaded) return;
	if (const Event::MouseWheelScrolled* wheel = event.getIf<Event::MouseWheelScrolled>())
	{
		Vector2f screen = window.mapPixelToCoords(wheel->position);
		if (insideStructure(screen) && !replayMode)
		{
			float factor = wheel->delta > 0.0f ? 0.85f : 1.15f;
			float nextWidth = structureView.getSize().x * factor;
			if (nextWidth >= 190.0f && nextWidth <= 3000.0f)
			{
				Vector2f before = window.mapPixelToCoords(wheel->position, structureView);
				structureView.zoom(factor);
				Vector2f after = window.mapPixelToCoords(wheel->position, structureView);
				structureView.move(before - after);
			}
		}
		return;
	}
	if (const Event::MouseButtonPressed* mouse = event.getIf<Event::MouseButtonPressed>())
	{
		if (mouse->button == Mouse::Button::Right)
		{
			panningStructure = insideStructure(window.mapPixelToCoords(mouse->position)) && !replayMode;
			lastPanPixel = mouse->position;
			return;
		}
	}
	if (const Event::MouseButtonReleased* mouse = event.getIf<Event::MouseButtonReleased>())
	{
		if (mouse->button == Mouse::Button::Right)
		{
			panningStructure = false;
			return;
		}
	}
	if (const Event::MouseMoved* mouse = event.getIf<Event::MouseMoved>())
	{
		if (panningStructure)
		{
			Vector2f oldWorld = window.mapPixelToCoords(lastPanPixel, structureView);
			Vector2f newWorld = window.mapPixelToCoords(mouse->position, structureView);
			structureView.move(oldWorld - newWorld);
			lastPanPixel = mouse->position;
			return;
		}
	}
	if (const Event::KeyPressed* key = event.getIf<Event::KeyPressed>())
	{
		if (key->code == Keyboard::Key::F6)
		{
			resetStructureView();
			return;
		}

		if (replayMode)
		{
			if (key->code == Keyboard::Key::Escape || key->code == Keyboard::Key::F5)
			{
				replayMode = false;
				replayPlaying = false;
				replayTo(checkpointCount, window);
				feedback = "Replay closed.";
			}
			else if (key->code == Keyboard::Key::Space)
			{
				replayPlaying = !replayPlaying;
				replayClock.restart();
			}
			else if (key->code == Keyboard::Key::Left)
			{
				replayPlaying = false;
				replayTo(replayStep - 1, window);
			}
			else if (key->code == Keyboard::Key::Right)
			{
				replayPlaying = false;
				replayTo(replayStep + 1, window);
			}
			return;
		}
		if (key->code == Keyboard::Key::Z)
		{
			undoLast(window);
			return;
		}
		if (key->code == Keyboard::Key::F5)
		{
			startReplay(window);
			return;
		}
	}
	if (replayMode)
	{
		return;
	}
	// Preserve existing gameplay behavior; record only inputs that can change it.
	bool wasLoaded = loaded;
	processGameEvent(event, window);
	if (wasLoaded && loaded && !rebuildingHistory)
	{
		recordInput(event);
	}
}

// Apply the same hint behavior for the Hint button and H shortcut.
void GameplayScreen::activateHint()
{
	if (hintsUsed < manager.getLevel().maxHints && controller.isActive())
	{
		if (lastWrongNode >= 0)
		{
			renderer.setChestState(lastWrongNode, 0);
			lastWrongNode = -1;
		}

		if (controller.getMode() >= 16)
		{
			hintsUsed++;
			int parent = controller.getHeapHintParent();
			int child = controller.getHeapHintChild();
			if (parent >= 0)
			{
				heapView.setHighlight(parent, child, HeapView::HIGHLIGHT_GOLD, "HINT");
				feedback = "Hint: swap indices " + intToString(parent) + " and " + intToString(child) + ".";
			}
			else feedback = controller.getMode() >= 18 ? "Heap valid: click ROOT and LAST active chest." : "Heap property is satisfied.";
			return;
		}
		int avlMode = controller.getMode();
		if (avlMode >= 12 && avlMode <= 15)
		{
			hintsUsed++;
			if (avlMode == 15)
			{
				feedback = "Hint: rightSize + 1 is the rank of the current chest.";
			}
			else if (controller.isAVLAwaitingRotation())
			{
				renderer.setChestState(controller.getAVLPivotId(), 3);
				feedback = "Hint: glowing chest is the pivot. Choose rotation direction.";
			}
			else
			{
				string cases[5] = { "NONE", "LL", "RR", "LR", "RL" };
				feedback = "Hint: expected rotation is " + cases[controller.getAVLCase()] + ".";
			}
			return;
		}
		int id = controller.getNextExpectedNodeId();

		if (id >= 0 || controller.getMode() == 4 || (controller.getMode() == 10 && controller.isBSTAwaitingHeight()) || (controller.getMode() == 3 && controller.getProgress() == controller.getTotalSteps() - 1))
		{
			if (id >= 0) renderer.setChestState(id, 3);
			hintsUsed++;
			int mode = controller.getMode();
			int hintValue = controller.getHintValue();

			if (mode == 4)
			{
				feedback = "Hint: click the glowing room (" + intToString(hintValue) + ").";
			}

			else if (mode == 10 && controller.isBSTAwaitingHeight())
			{
				feedback = "Hint: height is " + intToString(hintValue) + " edges.";
			}
			else if (mode == 3 &&
				controller.getProgress() == controller.getTotalSteps() - 1)
			{
				feedback = "Hint: diameter is " + intToString(hintValue) + " edges.";
			}
			else
			{
				feedback = "Hint: answer " + intToString(hintValue) +
					" for the glowing chest.";
			}
		}
	}
}

// Route mouse and keyboard actions to the challenge rules for the current mode.
void GameplayScreen::processGameEvent(const Event& event, RenderWindow& window)
{
	if (!loaded)
	{
		return;
	}

	// If the game has ended, normal tree and heap interactions stop
	if (controller.isCompleted() || levelFailed)
	{
		FloatRect retryArea({ 520.0f, 550.0f }, { 170.0f, 65.0f });
		FloatRect selectArea({ 710.0f, 550.0f }, { 185.0f, 65.0f });
		FloatRect nextArea({ 915.0f, 550.0f }, { 170.0f, 65.0f });

		if (const Event::MouseMoved* mouse = event.getIf<Event::MouseMoved>())
		{
			Vector2f point = window.mapPixelToCoords(mouse->position);
			updatePopupHover(point);
		}

		if (const Event::MouseButtonPressed* mouse = event.getIf<Event::MouseButtonPressed>())
		{
			if (mouse->button == Mouse::Button::Left)
			{
				Vector2f point = window.mapPixelToCoords(mouse->position);

				updatePopupHover(point);

				popupRetryPressed = popupRetryHovered;
				popupSelectPressed = popupSelectHovered;
				popupNextPressed = popupNextHovered;
			}
		}

		if (const Event::MouseButtonReleased* mouse = event.getIf<Event::MouseButtonReleased>())
		{
			if (mouse->button == Mouse::Button::Left)
			{
				Vector2f point = window.mapPixelToCoords(mouse->position);

				bool retryClicked = popupRetryPressed && retryArea.contains(point);
				bool selectClicked = popupSelectPressed && selectArea.contains(point);
				bool nextClicked = popupNextPressed && nextArea.contains(point);

				popupRetryPressed = false;
				popupSelectPressed = false;
				popupNextPressed = false;

				if (retryClicked)
				{
					reset();
				}
				else if (selectClicked)
				{
					requestedAction = 2;
				}
				else if (nextClicked && controller.isCompleted())
				{
					requestedAction = 1;
				}

				updatePopupHover(point);
			}
		}

		return;
	}

	FloatRect hintArea({ 1090.0f, 805.0f }, { 185.0f, 70.0f });
	FloatRect resetArea({ 1295.0f, 805.0f }, { 185.0f, 70.0f });

	// Hover changes affect highlights and audio, but do not count as a move.
	if (const Event::MouseMoved* mouse = event.getIf<Event::MouseMoved>())
	{
		Vector2f point = window.mapPixelToCoords(mouse->position);

		updateButtonHover(point);

		if (controller.getMode() >= 16) heapView.setMouse(structurePoint(mouse->position, window));
		int hoveredChest = controller.getMode() >= 16 ? heapView.getClickedIndex(structurePoint(mouse->position, window)) : renderer.getClickedNode(structurePoint(mouse->position, window));
		if (hoveredChest != lastAudioHoveredChest)
		{
			if (hoveredChest >= 0 && audioManager) audioManager->play(AudioManager::CHEST_HOVER);
			lastAudioHoveredChest = hoveredChest;
		}
		// The tree renderer still needs its own node IDs for acts 1-3.
		hoveredChest = renderer.getClickedNode(structurePoint(mouse->position, window));
		renderer.setHoveredNode(hoveredChest);
	}

	// Press selects a control or chest; release confirms buttons and drag actions.
	if (const Event::MouseButtonPressed* mouse = event.getIf<Event::MouseButtonPressed>())
	{
		if (mouse->button != Mouse::Button::Left)
		{
			return;
		}

		Vector2f point = window.mapPixelToCoords(mouse->position);
		if (audioManager)
		{
			int chest = controller.getMode() >= 16 ? heapView.getClickedIndex(structurePoint(mouse->position, window)) : renderer.getClickedNode(structurePoint(mouse->position, window));
			audioManager->play(chest >= 0 ? AudioManager::CHEST_OPENING : AudioManager::BUTTON_CLICK);
		}

		if ((controller.getMode() >= 2 && controller.getMode() <= 4) || controller.getMode() == 10)
		{
			numberInput.handleClick(point);
			if (FloatRect({ 200.0f, 805.0f }, { 195.0f, 70.0f }).contains(point))
			{
				return;
			}
		}

		updateButtonHover(point);

		hintPressed = hintHovered;
		resetPressed = resetHovered;

		if (hintPressed || resetPressed)
		{
			return;
		}

		if (controller.getMode() >= 16)
		{
			int index = heapView.getClickedIndex(structurePoint(mouse->position, window));
			if (index >= 0 && index < manager.getMaxHeap()->getHeapSize())
			{
				if (selectedHeapIndex < 0)
				{
					selectedHeapIndex = index;
					heapView.setHighlight(index, -1, HeapView::HIGHLIGHT_BLUE, "PICK 1");
					feedback = controller.getMode() >= 18 ? "Select another chest: parent/child swap or ROOT + LAST extraction." : "Select a parent or child chest to swap.";
				}
				else if (selectedHeapIndex == index)
				{
					selectedHeapIndex = -1;
					heapView.clearHighlight();
					feedback = "Selection cancelled.";
				}
				else
				{
					int first = selectedHeapIndex;
					selectedHeapIndex = -1;
					int mode = controller.getMode();
					int last = manager.getMaxHeap()->getHeapSize() - 1;
					// With two active chests, ROOT and LAST are also a valid repair pair.
					// Extract only after the max-heap property has been restored.
					bool extractionPair = (mode >= 18 && mode <= 20 && last > 0 &&
						manager.getMaxHeap()->isMaxHeap() &&
						((first == 0 && index == last) || (first == last && index == 0)));
					if (extractionPair)
					{
						int result = controller.extractHeap();
						refreshHeapView();
						if (result == 1 || result == 3)
						{
							addLog("Extracted maximum " + intToString(controller.getHeapLastExtracted()));
							feedback = result == 3 ? "Heap challenge complete!" : "Maximum sorted. Repair the active heap.";
						}
						else handleHeapResult(result, "Invalid extraction");
					}
					else
					{
						int result = controller.selectHeapSwap(first, index);
						refreshHeapView();
						heapView.setHighlight(first, index, result == 2 ? HeapView::HIGHLIGHT_BLUE : HeapView::HIGHLIGHT_GOLD, result == 2 ? "INVALID" : "SWAP");
						handleHeapResult(result, "Heap swap");
					}
					if (!controller.isCompleted() && controller.getAlarm() >= controller.getAlarmLimit()) levelFailed = true;
				}
			}
			return;
		}
		if (controller.getMode() == 2)
		{
			const LevelData& level = manager.getLevel();
			int count = controller.usesReconstructionPostorder() ? level.postorderCount : level.preorderCount;
			for (int i = 0; i < count; i++)
			{
				float x = 440.0f + (i % 13) * 54.0f;
				float y = 218.0f + (i / 13) * 46.0f;
				if (!reconstructionUsed[i] && FloatRect({ x, y }, { 50.0f, 38.0f }).contains(point))
				{
					draggedToken = i;
					feedback = "Drag token " + intToString(controller.usesReconstructionPostorder() ? level.postorder[i] : level.preorder[i]) + " onto its correct slot.";
					return;
				}
			}
		}
		int nodeId = renderer.getClickedNode(structurePoint(mouse->position, window));

		if (nodeId >= 0)
		{
			int mode = controller.getMode();
			if (mode == 1 || mode == 4 || mode == 11) clickChest(nodeId);
			else if (mode >= 12 && mode <= 15)
			{
				if ((mode == 12 || mode == 13) && controller.isAVLAwaitingRotation())
				{
					avlDragPivotId = nodeId;
					avlDragStart = structurePoint(mouse->position, window);
				}
				int result = controller.selectNode(nodeId);
				if (result == 1 || result == 3)
				{
					if (mode == 15)
					{
						renderer.setChestState(nodeId, 1);
						feedback = result == 3 ? "Correct k-th largest treasure stolen!" : "Rank comparison correct. Continue down the tree.";
					}
					else
					{
						renderer.setSelectedNode(nodeId);
						feedback = "Pivot selected. Press L for LEFT or R for RIGHT rotation.";
					}
					addLog(result == 3 ? "AVL challenge completed!" : "AVL selection correct.");
				}
				else if (result == 2)
				{
					feedback = "Incorrect AVL node. Alarm +1.";
					addLog("Wrong AVL node - alarm +1");
				}
				if (!controller.isCompleted() && controller.getAlarm() >= controller.getAlarmLimit())
				{
					levelFailed = true;
				}
			}
			else if (mode >= 6 && mode <= 10)
			{
				if (mode == 7 && controller.isBSTAwaitingDirection())
				{
					feedback = "Press L for LEFT or R for RIGHT to insert.";
					return;
				}
				if (mode == 9)
				{
					int ids[100], count = 0;
					int pruned = controller.pruneBSTBranch(nodeId, ids, count,
						manager.getLevel().rangeLow, manager.getLevel().rangeHigh);
					if (pruned > 0)
					{
						for (int i = 0; i < count; i++) renderer.setChestState(ids[i], 4);
						pruningScore += pruned;
						feedback = "Pruned " + intToString(pruned) + " irrelevant room(s)! Bonus +" + intToString(pruned);
						addLog("BST subtree pruned: +" + intToString(pruned));
						return;
					}
				}
				int result = controller.isBSTAwaitingSuccessor() ?
					controller.confirmBSTSuccessor(nodeId) : controller.selectNode(nodeId);
				if (result == 1 || result == 3)
				{
					if (mode == 8)
					{
						if (controller.isBSTAwaitingCase())
						{
							renderer.setChestState(nodeId, 3);
							feedback = "Choose deletion case: 1 leaf, 2 one child, 3 two children.";
						}
						else if (controller.isBSTAwaitingSuccessor())
						{
							feedback = "Choose the inorder successor: smallest key in the RIGHT subtree.";
						}
						else
						{
							controller.advanceBSTDelete(manager.getLevel());
							renderer.setTree(manager.getBST()->getRoot());
							feedback = "Deletion complete. Tree links updated.";
						}
					}
					else renderer.setChestState(nodeId, 1);
					if (mode == 7 && controller.isBSTAwaitingDirection())
						feedback = "Choose insertion direction: L = LEFT, R = RIGHT.";
					else if (mode == 10 && controller.isBSTAwaitingHeight())
						feedback = "Search complete. Enter tree height in EDGES.";
					else if (mode == 8 && !controller.isBSTAwaitingCase() && !controller.isBSTAwaitingSuccessor() && result != 3)
						feedback = "Deleted! Click the next target chest.";
					else if (mode != 8 || (!controller.isBSTAwaitingCase() && !controller.isBSTAwaitingSuccessor()))
						feedback = result == 3 ? "Vault cleared! Challenge complete." : "Correct! Continue.";
					addLog(result == 3 ? "Challenge completed!" : "Correct chest.");
				}
				else if (result == 2)
				{
					feedback = (mode == 8 && controller.isBSTAwaitingSuccessor()) ?
						"Incorrect successor! Find the smallest key in the RIGHT subtree. Alarm +1." :
						"Wrong chest! Alarm increased.";
					addLog("Wrong chest - alarm +1");
				}
				if (!controller.isCompleted() && controller.getAlarm() >= controller.getAlarmLimit())
					levelFailed = true;
			}

			else if (mode == 5)
			{
				int result = controller.selectNode(nodeId);
				handleChallengeResult(result, nodeId);

				if (result == 1 || result == 3)
				{
					renderer.setTree(manager.getBinaryTree()->getRoot());

					TreeNode* root = manager.getBinaryTree()->getRoot();
					TreeNode* stack[100];
					int top = -1;

					if (root != NULL)
					{
						stack[++top] = root;
					}

					while (top >= 0)
					{
						TreeNode* node = stack[top--];

						// Open every parent that has been swapped.
						if (controller.isNodeDone(node->id) &&
							(node->left != NULL || node->right != NULL))
						{
							renderer.setChestState(node->id, 1);

							// Also open its immediate children.
							if (node->left != NULL)
							{
								renderer.setChestState(node->left->id, 1);
							}

							if (node->right != NULL)
							{
								renderer.setChestState(node->right->id, 1);
							}
						}

						if (node->right != NULL)
						{
							stack[++top] = node->right;
						}

						if (node->left != NULL)
						{
							stack[++top] = node->left;
						}
					}
				}
			}
			else if (mode == 2)
			{
				if (controller.isNodeDone(nodeId))
				{
					feedback = "This position is already filled.";
				}
				else
				{
					selectedNode = nodeId;
					renderer.setSelectedNode(nodeId);

					if (typedValue.empty() || typedValue == "-")
					{
						feedback = "Selected a slot. Type its value, then click it again.";
					}
					else
					{
						int result = controller.submitValue(nodeId, stringToInt(typedValue));
						handleChallengeResult(result, nodeId);

						if (result == 1 || result == 3)
						{
							typedValue = "";
							numberInput.clear();
							selectedNode = -1;
							renderer.setSelectedNode(-1);
						}
					}
				}
			}
			else if (mode == 3)
			{
				if (!controller.isNodeDone(nodeId))
				{
					selectedNode = nodeId;
					renderer.setSelectedNode(nodeId);

					typedValue = "";
					numberInput.clear();
					feedback = "Enter the selected chest's height.";
				}
				else
				{
					feedback = "This chest is already completed.";
				}
			}
		}
	}

	// Releasing completes token drops, AVL drags, and pressed UI buttons.
	if (const Event::MouseButtonReleased* mouse = event.getIf<Event::MouseButtonReleased>())
	{
		if (mouse->button != Mouse::Button::Left)
		{
			return;
		}

		Vector2f point = window.mapPixelToCoords(mouse->position);
		if (controller.getMode() == 2 && draggedToken >= 0)
		{
			int nodeId = renderer.getClickedNode(structurePoint(mouse->position, window));
			if (nodeId >= 0)
			{
				int result = controller.submitValue(nodeId, controller.usesReconstructionPostorder() ?
					manager.getLevel().postorder[draggedToken] : manager.getLevel().preorder[draggedToken]);
				handleChallengeResult(result, nodeId);
				if (result == 1 || result == 3) reconstructionUsed[draggedToken] = true;
			}
			else feedback = "Drop the token onto a chest slot.";
			draggedToken = -1;
			return;
		}

		if (avlDragPivotId >= 0 && (controller.getMode() == 12 || controller.getMode() == 13))
		{
			float movement = structurePoint(mouse->position, window).x - avlDragStart.x;
			avlDragPivotId = -1;
			if (movement > 65.0f || movement < -65.0f)
			{
				int result = controller.confirmAVLRotation(movement < 0.0f);
				if (result == 1 || result == 3)
				{
					renderer.setTree(manager.getAVL()->getRoot());
					renderer.setSelectedNode(-1);
					feedback = result == 3 ? "AVL repair complete!" :
						(controller.isAVLAwaitingRotation() ? "First rotation done. Drag the next pivot." : "Balanced! SPACE for next insertion.");
					addLog("AVL pivot dragged and rotated.");
				}
				else if (result == 2)
				{
					feedback = "Wrong drag direction. Alarm +2.";
					addLog("Wrong AVL drag - alarm +2");
				}
				if (!controller.isCompleted() && controller.getAlarm() >= controller.getAlarmLimit())
				{
					levelFailed = true;
				}
				return;
			}
		}

		bool hintClicked = hintPressed && hintArea.contains(point);
		bool activateReset = resetPressed && resetArea.contains(point);

		hintPressed = false;
		resetPressed = false;

		if (activateReset)
		{
			reset();
		}
		else if (hintClicked)
		{
			activateHint();
		}

		updateButtonHover(point);
	}

	if ((controller.getMode() >= 2 && controller.getMode() <= 4) || controller.getMode() == 10)
	{
		if (const Event::TextEntered* typed = event.getIf<Event::TextEntered>())
		{
			numberInput.handleTextEntered(typed->unicode);
			typedValue = numberInput.getText();
		}
	}
	if (const Event::KeyPressed* key = event.getIf<Event::KeyPressed>())
	{
		if (key->code == Keyboard::Key::H)
		{
			activateHint();
			return;
		}
		if (controller.getMode() >= 16 && key->code == Keyboard::Key::Space)
		{
			feedback = "Extract manually: click the ROOT and LAST active chest.";
			return;
		}
		if (controller.getMode() == 1 &&
			(key->code == Keyboard::Key::Num1 || key->code == Keyboard::Key::Num2 ||
				key->code == Keyboard::Key::Num3 || key->code == Keyboard::Key::Num4))
		{
			int choice = key->code == Keyboard::Key::Num1 ? 1 :
				(key->code == Keyboard::Key::Num2 ? 2 : (key->code == Keyboard::Key::Num3 ? 3 : 4));
			controller.setTraversalChoice(choice);
			controller.startChallenge(manager);
			renderer.resetChestStates();
			feedback = "Traversal changed. Follow the selected order.";
			logCount = 0;
			return;
		}
		if (controller.getMode() == 2 && (key->code == Keyboard::Key::P || key->code == Keyboard::Key::O))
		{
			controller.setReconstructionPostorder(key->code == Keyboard::Key::O);
			controller.startChallenge(manager);
			renderer.setTree(manager.getBinaryTree()->getRoot());
			renderer.setHideUnopenedValues(true);
			for (int i = 0; i < 100; i++) reconstructionUsed[i] = false;
			draggedToken = -1;
			selectedNode = -1;
			typedValue = "";
			numberInput.clear();
			logCount = 0;
			feedback = controller.usesReconstructionPostorder() ? "POST+IN selected: drag tokens into slots." : "PRE+IN selected: drag tokens into slots.";
			return;
		}
		if (controller.getMode() == 5 && manager.getLevel().allowAuto && key->code == Keyboard::Key::A)
		{
			while (controller.isActive())
			{
				int id = controller.getNextExpectedNodeId();
				if (id < 0) break;
				int result = controller.selectNode(id);
				if (result != 1 && result != 3) break;
			}
			renderer.setTree(manager.getBinaryTree()->getRoot());
			feedback = "Auto mirror applied bottom-up.";
			addLog("Automatic inversion completed.");
			return;
		}
		if ((controller.getMode() == 12 || controller.getMode() == 13) && key->code == Keyboard::Key::Space)
		{
			int result = controller.advanceAVLInsert();
			if (result == 1 || result == 3)
			{
				renderer.setTree(manager.getAVL()->getRoot());
				renderer.setSelectedNode(-1);
				feedback = result == 3 ? "All AVL repairs complete!" :
					(controller.isAVLAwaitingCase() ? "Identify the double rotation: press 3 LR or 4 RL." :
						(controller.isAVLAwaitingRotation() ? "Click rotation pivot, then press L or R." : "Insertion complete. SPACE for next key."));
				addLog("AVL insertion / reset applied.");
			}
			else
			{
				feedback = "Finish the current rotation before inserting again.";
			}
			return;
		}
		if ((controller.getMode() == 13 || controller.getMode() == 14) && controller.isAVLAwaitingCase() &&
			(key->code == Keyboard::Key::Num0 || key->code == Keyboard::Key::Num1 || key->code == Keyboard::Key::Num2 || key->code == Keyboard::Key::Num3 || key->code == Keyboard::Key::Num4))
		{
			int choice = 0;
			if (key->code == Keyboard::Key::Num1)
			{
				choice = 1;
			}
			else if (key->code == Keyboard::Key::Num2)
			{
				choice = 2;
			}
			else if (key->code == Keyboard::Key::Num3)
			{
				choice = 3;
			}
			else if (key->code == Keyboard::Key::Num4)
			{
				choice = 4;
			}
			int result = controller.confirmAVLCase(choice);
			if (result == 2)
			{
				feedback = "Wrong rotation prediction. Alarm +2.";
				addLog("Wrong AVL case - alarm +2");
			}
			else if (result == 1 || result == 3)
			{
				renderer.setTree(manager.getAVL()->getRoot());
				feedback = result == 3 ? "AVL prediction campaign complete!" :
					(controller.getMode() == 14 ? "Prediction correct. Auto-balancing applied; predict next." : "Case correct. Drag pivot left/right.");
				addLog("AVL rotation case correct.");
			}
			if (!controller.isCompleted() && controller.getAlarm() >= controller.getAlarmLimit())
			{
				levelFailed = true;
			}
			return;
		}
		if ((controller.getMode() == 12 || controller.getMode() == 13) && controller.isAVLAwaitingRotation() &&
			(key->code == Keyboard::Key::L || key->code == Keyboard::Key::R))
		{
			int result = controller.confirmAVLRotation(key->code == Keyboard::Key::L);
			if (result == 1 || result == 3)
			{
				renderer.setTree(manager.getAVL()->getRoot());
				renderer.setSelectedNode(-1);
				feedback = result == 3 ? "AVL vault repaired!" :
					(controller.isAVLAwaitingRotation() ? "First rotation done. Drag next pivot." : "Tree balanced! SPACE for next insertion.");
				addLog("AVL rotation performed.");
			}
			else if (result == 2)
			{
				feedback = "Wrong rotation direction. Alarm +2.";
				addLog("Wrong AVL rotation - alarm +2");
			}
			else
			{
				feedback = "First click the correct pivot chest.";
			}
			if (!controller.isCompleted() && controller.getAlarm() >= controller.getAlarmLimit())
			{
				levelFailed = true;
			}
			return;
		}
		if (controller.getMode() == 11 && key->code == Keyboard::Key::Space)
		{
			int result = controller.advanceAVLStage();
			if (result == 1 || result == 3)
			{
				renderer.setTree(manager.getAVL()->getRoot());
				feedback = result == 3 ? "All AVL violations identified!" :
					"Deletion applied. Click RED badges; SPACE for next stage.";
				addLog("AVL staged deletion applied.");
			}
			else
			{
				feedback = "Identify every RED badge before the next deletion.";
			}
			return;
		}
		if (controller.getMode() == 10 && controller.isBSTDelivering() && key->code == Keyboard::Key::Space)
		{
			int result = controller.deliverNextBSTKey();
			if (result == 1)
			{
				renderer.setTree(manager.getBST()->getRoot());
				feedback = controller.isBSTDelivering() ? "Sorted delivery added. Press SPACE again." :
					"Corridor complete! Click each chest from root to target.";
				addLog("Sorted delivery inserted.");
			}
			return;
		}
		if (controller.getMode() == 8 && controller.isBSTAwaitingCase() &&
			(key->code == Keyboard::Key::Num1 || key->code == Keyboard::Key::Num2 || key->code == Keyboard::Key::Num3))
		{
			int chosen = key->code == Keyboard::Key::Num1 ? 1 : (key->code == Keyboard::Key::Num2 ? 2 : 3);
			int result = controller.confirmBSTDeleteCase(chosen);
			if (result == 2)
			{
				feedback = "Incorrect deletion case. Alarm +1.";
				addLog("Wrong deletion case - alarm +1");
			}
			else if (controller.isBSTAwaitingSuccessor())
			{
				feedback = "Two children: click the inorder successor (minimum in RIGHT subtree).";
			}
			else
			{
				controller.advanceBSTDelete(manager.getLevel());
				renderer.setTree(manager.getBST()->getRoot());
				feedback = "Deletion complete. Click next target.";
			}
			if (!controller.isCompleted() && controller.getAlarm() >= controller.getAlarmLimit()) levelFailed = true;
			return;
		}
		if (controller.getMode() == 7 && controller.isBSTAwaitingDirection() &&
			(key->code == Keyboard::Key::L || key->code == Keyboard::Key::R))
		{
			int result = controller.confirmBSTInsert(key->code == Keyboard::Key::L);
			if (result == 3 || result == 1)
			{
				renderer.setTree(manager.getBST()->getRoot());
				feedback = "Inserted successfully!";
				addLog("Key inserted correctly.");
			}
			else if (result == 2)
			{
				feedback = "Wrong direction! Alarm increased. Press L or R.";
				addLog("Wrong insertion direction - alarm +1");
				if (controller.getAlarm() >= controller.getAlarmLimit()) levelFailed = true;
			}
			return;
		}
		if (key->code == Keyboard::Key::Enter && (controller.getMode() == 3 || controller.getMode() == 10))
		{
			submitTypedValue();
		}
		if (key->code == Keyboard::Key::R && controller.getMode() == 1)
		{
			reset();
		}
	}
}

// Scale a texture to the requested UI rectangle.
void GameplayScreen::drawImage(RenderWindow& window, const Texture& texture,
	Vector2f pos, Vector2f size)
{
	Sprite sprite(texture);
	Vector2u original = texture.getSize();

	if (original.x == 0 || original.y == 0)
	{
		return;
	}

	sprite.setPosition(pos);

	sprite.setScale({
		size.x / original.x,
		size.y / original.y
		});

	window.draw(sprite);
}

// Draw left-aligned text using the loaded game font.
void GameplayScreen::drawText(RenderWindow& window, const string& message,
	unsigned int size, Vector2f position, Color color)
{
	if (!fontLoaded)
	{
		return;
	}

	Text text(font, message, size);
	text.setFillColor(color);
	text.setPosition(position);

	window.draw(text);
}

// Center text using its actual glyph bounds, not just its starting position.
void GameplayScreen::drawCenteredText(RenderWindow& window, const string& value,
	unsigned int size, Vector2f center, Color color, bool bold)
{
	if (!fontLoaded)
	{
		return;
	}

	Text text(font, value, size);

	if (bold)
	{
		text.setStyle(Text::Bold);
	}

	text.setFillColor(color);

	FloatRect bounds = text.getLocalBounds();

	text.setOrigin({
		bounds.position.x + bounds.size.x / 2.0f,
		bounds.position.y + bounds.size.y / 2.0f
		});

	text.setPosition(center);
	window.draw(text);
}

// Draw a button with disabled, hover, and pressed visual states.
void GameplayScreen::drawButton(RenderWindow& window, const string& label,
	FloatRect area, bool hovered, bool pressed, bool enabled)
{
	bool isHint = label.find("Hint") == 0;

	float offset = 0.0f;

	if (pressed && enabled)
	{
		offset = 3.0f;
	}
	else if (hovered && enabled)
	{
		offset = -3.0f;
	}

	Vector2f position = {
		area.position.x,
		area.position.y + offset
	};

	// Golden glow when hovered
	if (hovered && enabled)
	{
		RectangleShape glow({
			area.size.x + 12.0f,
			area.size.y + 12.0f
			});

		glow.setPosition({
			position.x - 6.0f,
			position.y - 6.0f
			});

		glow.setFillColor(Color(255, 190, 65, 35));
		glow.setOutlineThickness(3.0f);
		glow.setOutlineColor(Color(255, 208, 90, 130));

		window.draw(glow);
	}

	// Shadow
	RectangleShape shadow(area.size);

	shadow.setPosition({
		position.x + 4.0f,
		position.y + (pressed ? 2.0f : 7.0f)
		});

	shadow.setFillColor(Color(8, 5, 18, 180));
	window.draw(shadow);

	// Main button
	RectangleShape outer(area.size);
	outer.setPosition(position);

	if (!enabled)
	{
		outer.setFillColor(Color(50, 44, 55));
	}
	else if (hovered)
	{
		if (isHint)
		{
			outer.setFillColor(Color(185, 115, 30));
		}
		else
		{
			outer.setFillColor(Color(95, 58, 125));
		}
	}
	else
	{
		if (isHint)
		{
			outer.setFillColor(Color(105, 61, 22));
		}
		else
		{
			outer.setFillColor(Color(43, 30, 66));
		}
	}

	outer.setOutlineThickness(3.0f);

	if (hovered && enabled)
	{
		outer.setOutlineColor(Color(255, 234, 135));
	}
	else if (!enabled)
	{
		outer.setOutlineColor(Color(115, 105, 100));
	}
	else
	{
		outer.setOutlineColor(Color(240, 184, 80));
	}

	window.draw(outer);

	// Inner button surface
	RectangleShape inner({
		area.size.x - 12.0f,
		area.size.y - 12.0f
		});

	inner.setPosition({
		position.x + 6.0f,
		position.y + 6.0f
		});

	if (!enabled)
	{
		inner.setFillColor(Color(65, 58, 70));
	}
	else if (hovered)
	{
		if (isHint)
		{
			inner.setFillColor(Color(225, 151, 45));
		}
		else
		{
			inner.setFillColor(Color(115, 75, 145));
		}
	}
	else
	{
		if (isHint)
		{
			inner.setFillColor(Color(151, 91, 27));
		}
		else
		{
			inner.setFillColor(Color(65, 43, 88));
		}
	}

	inner.setOutlineThickness(1.0f);
	inner.setOutlineColor(Color(255, 217, 135, 150));

	window.draw(inner);

	// Decorative gold accents
	CircleShape accent(3.0f);

	if (enabled)
	{
		accent.setFillColor(Color(255, 215, 118));
	}
	else
	{
		accent.setFillColor(Color(130, 120, 110));
	}

	accent.setPosition({
		position.x + 12.0f,
		position.y + 12.0f
		});

	window.draw(accent);

	accent.setPosition({
		position.x + area.size.x - 18.0f,
		position.y + area.size.y - 18.0f
		});

	window.draw(accent);

	// Centered button label
	Color textColor(255, 229, 171);

	if (!enabled)
	{
		textColor = Color(160, 150, 145);
	}
	else if (hovered)
	{
		textColor = Color::White;
	}

	drawCenteredText(
		window,
		label,
		24,
		{
			position.x + area.size.x / 2.0f,
			position.y + area.size.y / 2.0f
		},
		textColor,
		true
	);
}

// Render the current level, its structure, and all gameplay overlays.
void GameplayScreen::draw(RenderWindow& window)
{
	// Advance replay one checkpoint at a time so the player can follow each action.
	if (replayMode && replayPlaying && replayClock.getElapsedTime().asSeconds() >= 0.65f)
	{
		if (replayStep < checkpointCount) replayTo(replayStep + 1, window);
		else replayPlaying = false;
		replayClock.restart();
	}
	if (backgroundLoaded)
	{
		drawImage(window, backgroundTexture,
			{ 0.0f, 0.0f }, { 1600.0f, 900.0f });
	}
	else
	{
		RectangleShape background({ 1600.0f, 900.0f });
		background.setFillColor(Color(30, 21, 53));
		window.draw(background);
	}

	if (!loaded)
	{
		drawText(window, feedback, 30,
			{ 440.0f, 420.0f }, Color::White);
		return;
	}

	if (missionLoaded)
	{
		drawImage(window, missionTexture,
			{ 18.0f, 185.0f }, { 390.0f, 425.0f });
	}

	if (logLoaded)
	{
		drawImage(window, logTexture,
			{ 1195.0f, 185.0f }, { 390.0f, 425.0f });
	}

	if (alarmLoaded)
	{
		drawImage(window, alarmTexture,
			{ 505.0f, 100.0f }, { 590.0f, 100.0f });
	}

	// Matching header plaques keep both titles readable on every act background.
	RectangleShape gameTitleBox({ 345.0f, 76.0f });
	gameTitleBox.setPosition({ 22.0f, 16.0f });
	gameTitleBox.setFillColor(Color(29, 17, 49, 235));
	gameTitleBox.setOutlineColor(Color(230, 174, 70));
	gameTitleBox.setOutlineThickness(3.0f);
	window.draw(gameTitleBox);

	drawCenteredText(window, "VAULT HEIST", 35,
		{ 194.5f, 54.0f }, Color(255, 220, 146), true);

	RectangleShape levelTitleBox({ 570.0f, 76.0f });
	levelTitleBox.setPosition({ 1008.0f, 16.0f });
	levelTitleBox.setFillColor(Color(29, 17, 49, 235));
	levelTitleBox.setOutlineColor(Color(230, 174, 70));
	levelTitleBox.setOutlineThickness(3.0f);
	window.draw(levelTitleBox);

	if (fontLoaded)
	{
		string levelHeading = "Level " + manager.getLevel().id +
			" - " + manager.getLevel().title;
		unsigned int headingSize = 30;
		Text measure(font, levelHeading, headingSize);
		measure.setStyle(Text::Bold);
		while (headingSize > 17 && measure.getLocalBounds().size.x > 534.0f)
		{
			headingSize--;
			measure.setCharacterSize(headingSize);
		}
		drawCenteredText(window, levelHeading, headingSize,
			{ 1293.0f, 54.0f }, Color(255, 226, 165), true);
	}

	drawText(window,
		"ALARM: " + intToString(controller.getAlarm()) +
		"/" + intToString(controller.getAlarmLimit()),
		26,
		{ 660.0f, 128.0f },
		Color(255, 226, 177));

	// Mission panel
	if (fontLoaded)
	{
		drawCenteredText(window, "MISSION", 27,
			{ 208.0f, 325.0f },
			Color(255, 219, 145), true);
	}

	const LevelData& level = manager.getLevel();
	int mode = controller.getMode();
	drawText(window, level.title, level.title.size() > 24 ? 16 : 21, { 57.0f, 351.0f }, Color(255, 244, 218));
	if (mode >= 16)
	{
		drawText(window, "CLICK two chests to swap", 18, { 48.0f, 393.0f }, Color(244, 226, 202));
		drawText(window, "Swap parent with larger child", 16, { 48.0f, 425.0f }, Color(255, 219, 145));
		if (mode == 16) drawText(window, "Build bottom-up max heap", 17, { 48.0f, 459.0f }, Color(244, 226, 202));
		else if (mode == 17) drawText(window, "Repair each disturbance", 17, { 48.0f, 459.0f }, Color(244, 226, 202));
		else drawText(window, "Click ROOT + LAST to extract", 18, { 48.0f, 459.0f }, Color(244, 226, 202));
		drawText(window, "Active: " + intToString(manager.getMaxHeap()->getHeapSize()) +
			"  Sorted: " + intToString(manager.getMaxHeap()->getSize() - manager.getMaxHeap()->getHeapSize()),
			17, { 48.0f, 492.0f }, Color(255, 219, 145));
	}
	else if (mode == 11)
	{
		drawText(window, "BF = LEFT height - RIGHT height", 16, { 57.0f, 391.0f }, Color(244, 226, 202));
		drawText(window, "GREEN: -1, 0, +1", 18, { 57.0f, 420.0f }, Color(140, 235, 160));
		drawText(window, "RED: click every violation", 17, { 57.0f, 449.0f }, Color(255, 140, 140));
		drawText(window, "SPACE: next deletion", 17, { 57.0f, 478.0f }, Color(244, 226, 202));
		drawText(window, "Stage: " + intToString(controller.getAVLOperationIndex()) + "/" +
			intToString(controller.getAVLOperationCount()), 20, { 57.0f, 510.0f }, Color(255, 217, 132));
	}

	else if (mode >= 12 && mode <= 15)
	{
		if (mode == 12 || mode == 13)
		{
			drawText(window, "SPACE: insert next key", 17, { 57.0f, 393.0f }, Color(244, 226, 202));
			drawText(window, "Next key: " + intToString(controller.getAVLCurrentKey()), 17, { 57.0f, 422.0f }, Color(244, 226, 202));
			drawText(window, mode == 12 ? "LL: RIGHT / RR: LEFT" : "Case: 3 = LR / 4 = RL", 17, { 57.0f, 451.0f }, Color(255, 219, 145));
			drawText(window, "Drag pivot LEFT or RIGHT", 17, { 57.0f, 480.0f }, Color(244, 226, 202));
			if (mode == 13)
			{
				drawText(window, "Rotation step: " + intToString(controller.getAVLRotationStep() + 1) + "/2", 17, { 57.0f, 509.0f }, Color(255, 219, 145));
			}
		}
		else if (mode == 14)
		{
			drawText(window, "Predict for key: " + intToString(controller.getAVLCurrentKey()), 18, { 57.0f, 396.0f }, Color(244, 226, 202));
			drawText(window, "0 NONE  1 LL  2 RR", 17, { 57.0f, 429.0f }, Color(255, 219, 145));
			drawText(window, "3 LR       4 RL", 17, { 57.0f, 459.0f }, Color(255, 219, 145));
			drawText(window, "Auto-repair after choice", 16, { 57.0f, 492.0f }, Color(244, 226, 202));
		}
		else
		{
			drawText(window, "Find k-th LARGEST", 18, { 57.0f, 397.0f }, Color(244, 226, 202));
			drawText(window, "k = " + intToString(level.k), 20, { 57.0f, 429.0f }, Color(255, 219, 145));
			drawText(window, "Start at ROOT; use sizes", 17, { 57.0f, 460.0f }, Color(244, 226, 202));
			drawText(window, "Each visit costs 1 alarm", 16, { 57.0f, 490.0f }, Color(244, 226, 202));
		}
	}
	else if (mode == 1)
	{
		string traversal = level.traversalType;
		int choice = controller.getTraversalChoice();
		if (choice == 1) traversal = "PREORDER";
		if (choice == 2) traversal = "INORDER";
		if (choice == 3) traversal = "POSTORDER";
		if (choice == 4) traversal = "LEVEL_ORDER";
		drawText(window, "Traversal: " + traversal, 19, { 57.0f, 400.0f }, Color(244, 226, 202));
		drawText(window, "Open chests in the", 19, { 57.0f, 454.0f }, Color(244, 226, 202));
		drawText(window, "1 PRE  2 IN  3 POST  4 LEVEL", 15, { 48.0f, 480.0f }, Color(244, 226, 202));
	}
	else if (mode == 2)
	{
		drawText(window, (controller.usesReconstructionPostorder() ? "POST: " + sequenceText(level.postorder, level.postorderCount) : "PRE: " + sequenceText(level.preorder, level.preorderCount)), 15, { 48.0f, 403.0f }, Color(244, 226, 202));
		drawText(window, "IN:  " + sequenceText(level.inorder, level.inorderCount), 15, { 48.0f, 432.0f }, Color(244, 226, 202));
		drawText(window, "Drag tokens. P=PRE, O=POST", 17, { 48.0f, 477.0f }, Color(244, 226, 202));
	}
	else if (mode == 3)
	{
		drawText(window, "Click node, enter height.", 18, { 48.0f, 407.0f }, Color(244, 226, 202));
		drawText(window, "Leaf height = 1.", 18, { 48.0f, 440.0f }, Color(244, 226, 202));
		drawText(window, "Finally enter diameter", 18, { 48.0f, 473.0f }, Color(244, 226, 202));
		drawText(window, "in EDGES.", 18, { 48.0f, 500.0f }, Color(244, 226, 202));
	}
	else if (mode == 4)
	{
		drawText(window, "Targets: " + intToString(level.target) + " and " + intToString(level.target2), 18, { 48.0f, 409.0f }, Color(244, 226, 202));
		string step = "Trace path in order.";
		if (controller.getProgress() == 0) step = "Click first target.";
		else if (controller.getProgress() == 1) step = "Click second target.";
		else if (controller.getProgress() == 2) step = "Click meeting room (LCA).";
		drawText(window, step, 18, { 48.0f, 453.0f }, Color(244, 226, 202));
	}
	else if (mode >= 6 && mode <= 10)
	{
		string line1, line2;
		if (mode == 6) { line1 = "Find key: " + intToString(level.target); line2 = "Click the search path."; }
		if (mode == 7) { line1 = "Insert key: " + intToString(level.target); line2 = "Follow BST comparisons."; }
		if (mode == 8) { line1 = "Delete: " + intToString(controller.getBSTOperationKey()); line2 = "Choose case: 1 leaf / 2 one / 3 two."; }
		if (mode == 9) { line1 = "Range: " + intToString(level.rangeLow) + " to " + intToString(level.rangeHigh); line2 = "Collect in order; prune outside keys."; }
		if (mode == 10)
		{
			line1 = controller.isBSTDelivering() ? "Sorted deliveries arriving" : "Search: " + intToString(level.target);
			line2 = controller.isBSTDelivering() ? "SPACE: add next delivery" :
				"Remaining search rooms: " + intToString(controller.getBSTSearchRemaining());
		}
		drawText(window, line1, 18, { 48.0f, 409.0f }, Color(244, 226, 202));
		drawText(window, line2, 18, { 48.0f, 451.0f }, Color(244, 226, 202));
	}
	else
	{
		drawText(window, "Click nodes bottom-up.", 18, { 48.0f, 409.0f }, Color(244, 226, 202));
		drawText(window, "Click nodes bottom-up to mirror.", 18, { 48.0f, 451.0f }, Color(244, 226, 202));
	}
	if (mode != 11)
	{
		drawText(window, "Progress: " + intToString(controller.getProgress()) +
			"/" + intToString(controller.getTotalSteps()), 21,
			{ 57.0f, 539.0f }, Color(255, 217, 132));
	}

	// Action log heading: inside the dark header.
	if (fontLoaded)
	{
		drawCenteredText(window, "ACTION LOG", 25,
			{ 1390.0f, 270.0f },
			Color(255, 226, 171), true);
	}

	for (int i = 0; i < logCount; i++)
	{
		float y = 335.0f + 43.0f * i;

		if (i > 0)
		{
			RectangleShape divider({ 275.0f, 1.0f });
			divider.setPosition({ 1252.0f, y - 10.0f });
			divider.setFillColor(Color(151, 111, 74, 90));
			window.draw(divider);
		}

		bool wrong = actionLog[i].find("Wrong") != string::npos;

		CircleShape marker(5.0f);
		marker.setPosition({ 1243.0f, y + 8.0f });

		if (wrong)
		{
			marker.setFillColor(Color(170, 52, 44));
		}
		else
		{
			marker.setFillColor(Color(51, 125, 64));
		}

		window.draw(marker);

		string entry = actionLog[i];

		if (entry == "Correct chest opened.")
		{
			entry = "Chest opened correctly";
		}
		else if (entry == "Wrong chest - alarm increased.")
		{
			entry = "Wrong chest - alarm +1";
		}
		else if (entry == "Traversal completed!")
		{
			entry = "Traversal complete!";
		}

		drawText(window, entry, 18,
			{ 1263.0f, y },
			Color(65, 39, 31));
	}

	View originalView = window.getView();
	window.setView(structureView);
	if (mode >= 16) heapView.draw(window, font);
	else renderer.draw(window);
	window.setView(originalView);
	if ((controller.getMode() == 11 || controller.getMode() == 12 || controller.getMode() == 13 || controller.getMode() == 14) && fontLoaded)
	{
		window.setView(structureView);
		renderer.drawBalanceBadges(window, font);
		window.setView(originalView);
	}
	if (mode == 15 && fontLoaded)
	{
		window.setView(structureView);
		renderer.drawSizeBadges(window, font);
		window.setView(originalView);
	}
	if (mode == 2)
	{
		int count = controller.usesReconstructionPostorder() ? level.postorderCount : level.preorderCount;
		for (int i = 0; i < count; i++)
		{
			float x = 440.0f + (i % 13) * 54.0f;
			float y = 218.0f + (i / 13) * 46.0f;
			RectangleShape token({ 50.0f, 38.0f });
			token.setPosition({ x, y });
			token.setFillColor(reconstructionUsed[i] ? Color(55, 47, 70, 110) : Color(75, 40, 95));
			token.setOutlineThickness(2.0f);
			token.setOutlineColor(Color(240, 185, 85));
			window.draw(token);
			if (!reconstructionUsed[i]) drawCenteredText(window, intToString(controller.usesReconstructionPostorder() ? level.postorder[i] : level.preorder[i]), 18,
				{ x + 25.0f, y + 19.0f }, Color(255, 230, 180), true);
		}
	}

	// Footer


	if ((mode >= 2 && mode <= 4) || mode == 10)
	{
		// Input box shadow
		RectangleShape inputShadow({ 195.0f, 70.0f });
		inputShadow.setPosition({ 204.0f, 811.0f });
		inputShadow.setFillColor(Color(7, 5, 18, 170));
		window.draw(inputShadow);

		// Input box outer panel
		RectangleShape inputBox({ 195.0f, 70.0f });
		inputBox.setPosition({ 200.0f, 805.0f });
		inputBox.setFillColor(Color(33, 23, 52, 245));
		inputBox.setOutlineThickness(3.0f);
		inputBox.setOutlineColor(Color(241, 187, 87));
		window.draw(inputBox);

		// Inner surface
		RectangleShape inputInner({ 183.0f, 58.0f });
		inputInner.setPosition({ 206.0f, 811.0f });
		inputInner.setFillColor(Color(47, 32, 66, 220));
		window.draw(inputInner);

		drawCenteredText(
			window,
			"YOUR INPUT",
			15,
			{ 297.0f, 825.0f },
			Color(255, 204, 118),
			true
		);

		numberInput.draw(window, font);
	}

	FloatRect feedbackArea(
		{ 420.0f, 805.0f },
		{ 650.0f, 70.0f }
	);

	RectangleShape feedbackShadow(feedbackArea.size);
	feedbackShadow.setPosition({ 424.0f, 811.0f });
	feedbackShadow.setFillColor(Color(7, 5, 18, 170));
	window.draw(feedbackShadow);

	RectangleShape feedbackBox(feedbackArea.size);
	feedbackBox.setPosition(feedbackArea.position);
	feedbackBox.setFillColor(Color(33, 23, 52, 245));
	feedbackBox.setOutlineColor(Color(241, 187, 87));
	feedbackBox.setOutlineThickness(3.0f);
	window.draw(feedbackBox);

	RectangleShape feedbackInner({ 638.0f, 58.0f });
	feedbackInner.setPosition({ 426.0f, 811.0f });
	feedbackInner.setFillColor(Color(47, 32, 66, 220));
	feedbackInner.setOutlineThickness(1.0f);
	feedbackInner.setOutlineColor(Color(255, 218, 140, 90));
	window.draw(feedbackInner);

	if (fontLoaded)
	{
		Color messageColor(255, 235, 196);

		if (feedback.find("Wrong") != string::npos)
		{
			messageColor = Color(255, 160, 145);
		}
		else if (feedback.find("Correct") != string::npos ||
			feedback.find("cleared") != string::npos)
		{
			messageColor = Color(255, 221, 137);
		}

		drawCenteredText(
			window,
			feedback,
			21,
			{ 745.0f, 840.0f },
			messageColor,
			true
		);
	}

	bool hintEnabled = hintsUsed < manager.getLevel().maxHints && controller.isActive();

	drawButton(
		window,
		"Hint (" + intToString(manager.getLevel().maxHints - hintsUsed) + ")",
		FloatRect({ 1090.0f, 805.0f }, { 185.0f, 70.0f }),
		hintHovered,
		hintPressed,
		hintEnabled
	);

	drawButton(
		window,
		"Reset",
		FloatRect({ 1295.0f, 805.0f }, { 185.0f, 70.0f }),
		resetHovered,
		resetPressed,
		true
	);

	if (fontLoaded)
	{
		drawText(window, replayMode ?
			("REPLAY " + intToString(replayStep) + "/" + intToString(checkpointCount) +
				" | SPACE pause | LEFT/RIGHT step | F5 exit") :
			"H: Hint  |  Z: Undo  |  F5: Replay", 16, { 430.0f, 779.0f }, Color(255, 220, 150));
		if (structureView.getSize().x != 755.0f || structureView.getSize().y != 570.0f ||
			structureView.getCenter().x != 797.5f || structureView.getCenter().y != 492.0f)
		{
			drawText(window, "Press F6 to reset view", 16, { 940.0f, 779.0f }, Color(255, 220, 150));
		}
	}
	if (!replayMode) drawResultPopup(window);
}

// Report whether the screen has a playable level.
bool GameplayScreen::isLoaded() const
{
	return loaded;
}

// Let the main game know if a screen transition was requested.
int GameplayScreen::getRequestedAction() const
{
	return requestedAction;
}

// Clear a navigation request after the main game handles it.
void GameplayScreen::clearRequestedAction()
{
	requestedAction = 0;
}
// A challenge counts as completed only while a level is loaded.
bool GameplayScreen::isCompleted() const
{
	return loaded && controller.isCompleted();
}
// Report whether the current attempt reached its failure condition.
bool GameplayScreen::isFailed() const
{
	return loaded && levelFailed;
}

// Expose the controller mistake count for results and scoring.
int GameplayScreen::getMistakes() const
{
	return controller.getMistakes();
}
// Expose the target step count for scoring.
int GameplayScreen::getOptimalSteps() const
{
	return controller.getOptimalSteps();
}
// Expose how many hints the player has consumed.
int GameplayScreen::getHintsUsed() const
{
	return hintsUsed;
}

// Return the current status message, including any load error.
string GameplayScreen::getLoadError() const
{
	return feedback;
}

// Copy the heap state into its visual representation after changes.
void GameplayScreen::refreshHeapView()
{
	MaxHeap* heap = manager.getMaxHeap();
	if (heap == NULL) return;
	int values[100];
	int count = heap->getSize();
	for (int i = 0; i < count; i++) values[i] = heap->get(i);
	heapView.setState(values, count, heap->getHeapSize());
}

// Show heap-specific feedback and enforce the alarm limit.
void GameplayScreen::handleHeapResult(int result, const string& action)
{
	if (result == 2)
	{
		feedback = "Invalid heap move! Follow bottom-up order or repair the heap.";
		addLog("Wrong heap move - alarm +1");
	}
	else if (result == 3)
	{
		feedback = "Heap challenge complete!";
		addLog("Vault cleared - heap challenge complete!");
	}
	else if (result == 1)
	{
		feedback = "Correct swap! Continue repairing the heap.";
		addLog(action + " accepted.");
	}
	if (!controller.isCompleted() && controller.getAlarm() >= controller.getAlarmLimit())
	{
		levelFailed = true;
		feedback = "Vault failed! Alarm limit reached.";
	}
}

// Include mistakes in the total displayed action count.
int GameplayScreen::getStepsTaken() const
{
	return controller.getPlayerSteps() + controller.getMistakes();
}

// The alarm counts valid visits as well as penalties for incorrect actions.
int GameplayScreen::getAlarmSteps() const
{
	return controller.getAlarm();
}

int GameplayScreen::getScorePenalties() const
{
	return controller.getScorePenalties();
}

int GameplayScreen::getBonusPoints() const
{
	// Each room pruned in the BST range challenge earns 10 bonus points.
	return pruningScore * 10;
}

int GameplayScreen::getScore() const
{
	if (!loaded || levelFailed || !controller.isCompleted())
	{
		return 0;
	}
	int score = 1000 - 10 * getAlarmSteps() - getScorePenalties() + getBonusPoints();
	return score > 0 ? score : 0;
}

int GameplayScreen::getEarnedStars() const
{
	// A failed or unfinished attempt never earns campaign stars.
	if (!loaded || levelFailed || !controller.isCompleted())
	{
		return 0;
	}

	int optimal = controller.getOptimalSteps();
	if (optimal < 1) optimal = 1;
	int steps = controller.getPlayerSteps() + controller.getMistakes();
	int penalties = controller.getMistakes();
	int stars = 1;
	if (steps <= optimal && penalties == 0)
	{
		stars = 3;
	}
	// 2 stars when you take at most 25% more steps than optimal and make at most one mistake
	else if (4 * steps <= 5 * optimal && penalties <= 1)
	{
		stars = 2;
	}

	// A hint lowers the maximum available rating by one star.
	int cap = 3 - hintsUsed;
	if (cap < 1) cap = 1;
	if (stars > cap) stars = cap;
	return stars;
}
