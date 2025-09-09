#include <iostream>
#include <cmath>

#include "Board.h"
#include "GameConfig.h"
#include "Point.h"
#include "Barrel.h"

class Mario
{
	static constexpr char keys[] = { 'a' , 'w' , 'd' , 'x' , 's' };
	enum letterKey { UP_KEY = 'w', DOWN_KEY = 'x', STAY_KEY = 's' };
	static constexpr size_t numKeys = sizeof(keys) / sizeof(keys[0]);
	static constexpr int MAX_FALL = 5;
	static constexpr char symbol = '@';
	static constexpr double explodeRadius = 2;
	Point startingLocation;
	Point location;
	struct Direction { int x, y; };
	static constexpr Direction RIGHT = { 1,0 };
	static constexpr Direction LEFT = { -1,0 };
	static constexpr Direction DOWN = { 0,1 };
	static constexpr Direction STAY = { 0,0 };
	static constexpr Direction UP = { 0,-1 };
	static constexpr Direction directions[] = { LEFT, UP,RIGHT,DOWN, STAY };
	Direction dir = STAY;
	Direction prevDir = STAY;
	Board* boardPtr = nullptr;
	int jumpStatus = 0;
	int fallStatus = 0;
	bool isJump = false;
	bool isClimb = false;
	bool isClimbDown = false;
	bool isDead = false;
	bool isFallAfterJump = false;
	bool isMarioWithHammer = false;
	bool isMarioWithColor = true;

	void draw(char c) const;
public:
	Mario() {}

	void draw() const {
		draw(symbol);
	}
	void erase() const {
		gotoxyOffset(location.getX(), location.getY());
		std::cout << boardPtr->getChar(location);
	}
	bool keyPressed(char key);
	void upCase();
	void downCase();

	void move();
	void climb(Point nextLocation, char nextSymbol);
	void jump();
	void climbDown(char nextSymbol);
	void fall();

	bool isOnFloor(Point location)const {
		char c = boardPtr->getChar(Point(location.getX(), location.getY() + 1));
		return c==boardPtr->getWallSymbol()||c == static_cast<char>(symbolBoard::FLOOR) || c == static_cast<char>(symbolBoard::RIGHT_FLOOR) || c == static_cast<char>(symbolBoard::LEFT_FLOOR);
	}
	bool isMarioInRadius(Point locationB, Point locationM) const;
	bool isMarioDead() const { return isDead; };
	bool isMarioAtFall() const;
	void hammerCase();

	Point getLocation() const { return location; }
	bool getIsWithHammer() const { return isMarioWithHammer; }
	int getDirX() const { return dir.x; }
	int getPrevX() const { return prevDir.x; }

	void setColor(bool color) { isMarioWithColor = color; }
	void setDead(bool status) { isDead = status; }
	void setIsWithHammer(bool status) { isMarioWithHammer = status; }
	void setBoard(Board& board) {
		boardPtr = &board;
		startingLocation = board.getMarioPos();
	}
	void resetMario();

};

