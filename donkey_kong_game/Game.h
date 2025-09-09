#pragma once
#include <iostream>
#include <windows.h>
#include <thread>
#include <chrono>
#include <cmath>
#include <vector>
#include <filesystem>
#include <io.h>
#include <fcntl.h>

#include "Board.h"
#include "GameConfig.h"
#include "Mario.h"
#include "Barrel.h"
#include "Point.h"
#include "Ghost.h"
#include "FloorGhost.h"
#include "ClimbingGhost.h"
#include "Steps.h"
#include "Results.h"

constexpr int ESC = 27;

class Game {
	Board board;
	std::vector<Barrel> barrels;
	std::vector<Ghost*> ghosts;
	Point winningLocation;
	Point hammerLocation;
	static constexpr int winScoreIncrease = 5;
	static constexpr int MAX_LIVES = 3;
	enum deathMessageLocation { DML_X = 27, DML_Y = 9 };
	std::vector<std::string> fileNames;
	int numBarrels = 0;
	int lives = MAX_LIVES;
	bool isWithColor = true;
	bool isBoardSelected = false;
	bool errorReported = false;

	//std::chrono::steady_clock::time_point lastBarrelTime;

	void addNewBarrel(size_t iteration);
	void drawEntities() const;
	void eraseEntities() const;
	void moveEntities();
	void checkCollisions();
	void checkCollisionWithBarrel(Point marioLocation);
	void checkCollisionWithGhost(Point marioLocation);
	void checkCollisionGhostWithGhost();
	bool isInSameLocation(Point barrelP, Point marioP, Point prevBarrelP) const;
	bool isAboutToCollide(const Ghost* g1, const Ghost* g2) const;
	void GameOverMsg() const;
	void WinMsg() const;
	double calculateDistance(Point marioPos, Point paulinePos) const;
	void drawHeartIcon() const;
	void printLives() const;

protected:
	Mario mario;
	static constexpr char HAMMER = 'p';
	bool isGameOver = false;
	int score = 0;

public:
	virtual ~Game() = default;
	void getAllBoardFileNames(std::vector<std::string>& vec_to_fill);
	void run(int boardChoice, bool isSilent, bool isLoad);
	virtual void initializeGameState(Steps& steps, Results& results, long& random_seed,
		const std::string& stepsFilename, const std::string& resultsFilename) = 0;
	virtual char handleManuChoice() = 0;
	virtual bool handleIterationResults(size_t iteration, Results& results, const std::string& fileName, 
		bool& unmatching_result_found, size_t& nextDeathIteration) = 0;
	virtual void handleUserInput(Steps& steps, size_t iteration) = 0;
	virtual bool MissedDeathEvent(const std::string& filename, size_t iteration, bool& unmatching_result_found) = 0;
	virtual void finalizeGameResults(Results& results, Steps& steps, const size_t& iteration, bool& unmatching_result_found,
		const std::string& filename, const std::string& stepsFilename, const std::string& resultsFilename)=0;

	void pause()const;
	bool isWin()const;
	void gameOver(bool isLoad, bool isSilent);
	void marioWins(bool isLoad, bool isSilent);
	void killEnemy();
	bool isMariokilledEnemy(Point enemyP)const;
	void reportResultError(const std::string& message, const std::string& filename, size_t iteration);

	void setColor(bool color);
	void setGhosts(long random_seed);
	void initializeAfterDeath();
	void restartAllBarels();
	void restartGhostsBeforeNewStage();
	void restartAllGhosts();
	void resetGame();
	void endOfFilesVec();
	bool loadBoard(const std::string& filename, long random_seed);
	void handleGameLoop(size_t iteration);
	void checkGameStatus(size_t iteration, Results& results, const std::string& filename,
		bool& unmatching_result_found, size_t& nextDeathIteration, bool isLoad, bool isSilent);
	virtual bool reportError(size_t iteration, Results& results, const std::string& filename, 
		bool& unmatching_result_found, size_t& nextDeathIteration) = 0;

	void drawLives() const;
	void printDeathMessage(bool isLoad, bool isSilent) const;
	void printGameOver(bool isLoad, bool isSilent) const;
	void printWinMessage(bool isLoad, bool isSilent) const;

	void ghostsValidation();
	void selectBoard(bool isSilent, bool isLoad);
	void setFilesVector();
};
