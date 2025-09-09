#pragma once
#include "GameConfig.h"
#include "Point.h"
#include "Board.h"

class Enemy
{
protected:
	char symbol;
	Point startingLocation = { 0,0 };
	Point location = { 0,0 };
	Board* boardPtr = nullptr;
	struct Direction { int x, y; };
	static constexpr Direction RIGHT = { 1,0 };
	static constexpr Direction LEFT = { -1,0 };
	static constexpr Direction DOWN = { 0,1 };
	static constexpr Direction STAY = { 0,0 };
	Direction dir = STAY;
	Direction prevDir = STAY;
	bool isRunning;
	bool isWithColor = true;

public:

	Enemy(char _symbol, bool _isRunning)
		: symbol(_symbol), isRunning(_isRunning) {
	}

	void erase() const {
		gotoxyOffset(location.getX(), location.getY());
		std::cout << boardPtr->getChar(location);
	}
	bool isOnFloor(Point location)  const;

	static Direction getRight() { return RIGHT; }
	static Direction getLeft() { return LEFT; }
	bool getIsRunning() const { return isRunning; }
	Point getLocation() const { return location; }
	Point getPrevLocation() const;

	void setLocation(Point p) { location = p; }
	void setInitialDirection(const Direction& initialDir) {
		dir = initialDir;
		prevDir = initialDir;
	}
	void setRunning(bool status) { isRunning = status; }
	void setColor(bool color) { isWithColor = color; }
	void setBoard(Board& board) {
		boardPtr = &board;
	}

};

