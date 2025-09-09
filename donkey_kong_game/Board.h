#pragma once
#include <string>
#include <iostream>	
#include <fstream>	
#include <vector>	

#include "GameConfig.h"
#include "Point.h"

class Board
{
	static constexpr int MAX_X = 80;
	static constexpr int MAX_Y = 25;
	static constexpr int MAX_X_BOUNDRIES = MAX_X + 2;
	static constexpr int MAX_Y_BOUNDRIES = MAX_Y + 2;
	static constexpr char WALL = 'Q';
	static constexpr char LEDDER = 'H';
	char originalBoard[MAX_Y_BOUNDRIES][MAX_X_BOUNDRIES + 1] = {};
	char currentBoard[MAX_Y_BOUNDRIES][MAX_X_BOUNDRIES + 1] = {};
	Point marioStartPos{ 0, 0 };
	Point donkeyKongPos{ 0, 0 };
	Point paulinePos{ 0, 0 };
	Point lPos{ 0, 0 };
	Point hammerPos{ 0, 0 };
	std::vector<Point> floorGhostPos;
	std::vector<Point> climbingGhostPos;
	bool gotMario = false;
	bool gotDonkeyKong = false;
	bool gotPauline = false;
	bool gotL = false;
	bool gotHammer = false;
	bool notValidMario = false;
	bool notValidDonkeyKong = false;
	bool notValidPauline = false;
	bool notValidL = false;
	bool notValidHammer = false;
	bool notValidGhost = false;
	

public:
	void load(const std::string& fileName);
	void reset();
	void print() const;
	char getChar(Point p) const {
		return currentBoard[p.getY()][p.getX()];
	}
	char getWallSymbol()const { return WALL; }
	Point getMarioPos() const {
		return marioStartPos;
	}
	Point getDonkeyPos() const {
		return donkeyKongPos;
	}
	Point getPaulinePos() const {
		return paulinePos;
	}
	Point getLPos() const {
		return lPos;
	}
	Point getHammerPos() const { return hammerPos; }
	std::vector<Point> getFloorGhostsPos() {
		return floorGhostPos;
	}
	std::vector<Point> getClimbingGhostsPos() {
		return climbingGhostPos;
	}

	void setHammerPos(Point p) { hammerPos = p; }
	void setNotValidGhost(bool ghostValid) { notValidGhost = ghostValid; }

	bool isLocationInBoard(Point p) const {  
		return(getChar(p) != WALL); 
	}
	bool isNextSymbolIsFloor(char nextSymbol) const {
		return nextSymbol == WALL || nextSymbol == static_cast<char>(symbolBoard::FLOOR) || nextSymbol == static_cast<char>(symbolBoard::RIGHT_FLOOR) || nextSymbol == static_cast<char>(symbolBoard::LEFT_FLOOR);
	}
	bool isLedder(char ch) const {
		return ch == LEDDER;
	}
	void handleNewLine(int& curr_row, int& curr_col);
	bool handleSpecialChars(char c, int curr_row, int& curr_col);
	void handleBoundaryRows(int last_row);
	void handleSideWalls();

	bool isFileOpen(const std::string& filename, std::ifstream& file);
	bool checkBoardValidation(const char* fileName) const;
	void restartCharacters();

};

