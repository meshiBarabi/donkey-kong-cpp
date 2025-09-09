#pragma once
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include "GameConfig.h"
#include "Point.h"
#include "Board.h"
#include "Enemy.h"

class Barrel : public Enemy 
{
	static constexpr int MAX_FALL = 8;
	int fallStatus = 0;
	bool isExploding = false;
	void draw(char c) const;

public:
	Barrel() : Enemy('O', false) {}
	void draw() const {
		draw(symbol);
	}
	void move();
	void fall();
	void updateBarrelDir(char floorSymbol);
	bool getIsExploding() const { return isExploding; }
	void setBoard(Board& board) {
		Enemy::setBoard(board);
		startingLocation = board.getDonkeyPos();
	}
	void restartBarrel();

};


