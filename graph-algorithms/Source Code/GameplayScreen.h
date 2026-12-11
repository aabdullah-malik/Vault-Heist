#pragma once
#include "LevelManager.h"
#include "1.1-MapChallenge.h"
#include "1.2-ScoutChallenge.h"
#include "2.1-DijkstraChallenge.h"
#include "2.2-BellmanFordChallenge.h"
#include "3.1-KruskalChallenge.h"
#include "3.2-PrimChallenge.h"
#include "4.1-ScheduleChallenge.h"
#include "4.2-CrewChallenge.h"
#include "5.1-WeakPointChallenge.h"
#include "5.2-FlowChallenge.h"
#include "GraphRenderer.h"
#include "UIButton.h"
#include "AudioManager.h"

class GameplayScreen
{
private:
	// Audio handling
	AudioManager* audioManager;
	int lastAudioHoveredChest;

	// Current level and graph management
	LevelManager manager;

	// Act 1 challenges
	MapChallenge challenge;
	ScoutChallenge scout;

	// Act 2 challenges
	DijkstraChallenge dijkstraChallenge;
	BellmanFordChallenge bellmanChallenge;

	// Act 3 challenges
	KruskalChallenge kruskalChallenge;
	PrimChallenge primChallenge;

	// Kruskal edge decision buttons
	UIButton acceptEdge, rejectEdge;

	// Handle minimum spanning tree missions
	bool spanning() const;
	void mstClick(Vector2f mouse);
	void mstFeedback(bool correct);
	void drawMST(RenderWindow& window, Vector2f mouse);

	// Handle shortest path missions
	bool routing() const;
	void routeClick(Vector2f mouse);
	void routeStep(int id);
	void drawRoute(RenderWindow& window, Vector2f mouse);

	// Guided execution controls
	UIButton stepButton, runButton;

	// Handle traversal selections
	void scoutClick(Vector2f mouse);
	void scoutVisit(int vertex);

	// Automatic execution and assistance tracking
	bool autoRunning;
	int assistance;
	Clock traversalClock;

	// Advance and display traversal missions
	void scoutAdvance();
	void drawScout(RenderWindow& window, Vector2f mouse);
	bool scouting() const;

	// Act 4 challenges
	ScheduleChallenge schedule;
	CrewChallenge crew;

	// Act 5 challenges
	WeakPointChallenge weak;
	FlowChallenge flow;

	// Context-specific mission buttons
	UIButton actionButton, altButton;

	// Identify the active mission
	bool scheduling() const;
	bool crewing() const;
	bool weakPointing() const;
	bool flowing() const;

	// Handle mission-specific mouse input
	void scheduleClick(Vector2f mouse);
	void crewClick(Vector2f mouse);
	void weakClick(Vector2f mouse);
	void flowClick(Vector2f mouse);

	// Handle guided algorithm execution
	void guidedStep();
	bool guidedClick(Vector2f mouse);
	void drawGuided(RenderWindow& window, Vector2f mouse);

	// Check heat exhaustion and mission completion
	void endCheck(bool levelSolved);

	// Render Act 4 and Act 5 missions
	void drawSchedule(RenderWindow& window, Vector2f mouse);
	void drawCrew(RenderWindow& window, Vector2f mouse);
	void drawWeak(RenderWindow& window, Vector2f mouse);
	void drawFlow(RenderWindow& window, Vector2f mouse);

	// Retrieve current mission statistics
	int mistakes() const;
	int progress() const;
	int total() const;

	// Graph visualization and edge hover detection
	GraphRenderer renderer;
	int hoveredEdge(RenderWindow& window, Vector2f mouse, bool enabled, bool vertexPriority = false) const;

	// Gameplay fonts and textures
	Font font;
	Texture background, missionTexture, logTexture, alarmTexture;

	// Track the currently loaded act background
	int backgroundAct;

	// Resource loading status
	bool missionLoaded, logLoaded, alarmLoaded;
	bool fontLoaded, backgroundLoaded;

	// Selected vertices and edges
	bool vertices[50], edges[250];

	// Answer, navigation and representation controls
	UIButton answers[8], submit, restart, back, tabs[3];

	// Current answer, representation tab and mission result
	int answer, tab, result;

	// Navigation and result popup flags
	bool leaving, showResult, nextRequested;

	// Result popup resources and controls
	Texture starTexture;
	UIButton popupRetry, popupSelect, popupNext;
	bool starLoaded;

	// Render the mission result popup
	void drawResultPopup(RenderWindow& window);

	// Current player feedback message
	string feedback;

	// Reset player selections
	void clearSelection();

	// Play a gameplay sound effect
	void playSound(int effect);

	// Draw interface panels and decorative plaques
	void panel(RenderWindow& window, const Texture& texture, bool loaded, float x, float y, float w, float h);
	void plaque(RenderWindow& window, float x, float y, float w, float h);

	// Draw text with different alignment and appearance
	void centered(RenderWindow& window, const string& value, float x, float y, unsigned int size);
	void inkCentered(RenderWindow& window, const string& value, float x, float y, unsigned int size);
	void ink(RenderWindow& window, const string& value, float x, float y, unsigned int size);
	void text(RenderWindow& window, const string& value, float x, float y, unsigned int size);

public:
	// Initialize gameplay resources and controls
	GameplayScreen();

	// Connect the shared audio manager
	void setAudioManager(AudioManager* manager);

	// Load and initialize a mission
	bool open(int act, int level);

	// Process keyboard and mouse events
	void handleEvent(const Event& event, RenderWindow& window);

	// Render the current gameplay screen
	void draw(RenderWindow& window);

	// Update automatic execution and gameplay state
	void update(bool focused);

	// Retrieve and consume navigation requests
	bool takeBack();
	bool takeNext();

	// Retrieve mission results and information
	int getStars() const;
	int getAct() const;
	const string& getTitle() const;
};