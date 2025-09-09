#pragma once
#include <cstdlib>  
#include <ctime>

#include "Point.h"
#include "Enemy.h"
#include "Board.h"

class Ghost : public Enemy
{
	bool isCollosion = false;
	long random_seed; 
	void draw(char c) const; 

public:
	Ghost(char symbol) : Enemy(symbol, true) {}
	virtual ~Ghost() = default;

	void draw() const {
		draw(symbol);
	}

	Direction getDir() const { return dir; }
	bool getIsColliding() const { return isCollosion; }

	void setStartingLocation(Point p) { startingLocation = p; }
	void setIsCollosion(bool collideStatus) { isCollosion = collideStatus; }
	void setRandomSeed(long random) { random_seed = random; }
	virtual void move() = 0;
	void restartGhost();
	void applyRandomMovement();
	void reverseGhostDir() { dir.x = -dir.x; }
};

