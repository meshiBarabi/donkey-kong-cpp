#include "Ghost.h"

void Ghost::draw(char c) const
{
	gotoxyOffset(location.getX(), location.getY());

	if (isWithColor) {
		HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
		SetConsoleTextAttribute(hStdOut, FOREGROUND_GREEN);
		std::cout << c;
		SetConsoleTextAttribute(hStdOut, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
	}
	else {
		std::cout << c;
	}
}

void Ghost::move()
{
	Point nextLocation(location.getX() + dir.x, location.getY() + dir.y); // Calculate the next location of the ghost.
	char nextSymbol = boardPtr->getChar(nextLocation);

	if(!isCollosion) {
		applyRandomMovement();
	}

	if (!boardPtr->isLocationInBoard(nextLocation) || !isOnFloor(nextLocation)) { 
		dir.x = -dir.x;
	}

	if (isCollosion) {
		dir.x = -dir.x;
		isCollosion = false;
	}
}

void Ghost::restartGhost()
{
	location = startingLocation;
	isRunning = true;
}

void Ghost::applyRandomMovement()
{
	static bool isSeeded = false;
	if (!isSeeded) {
		srand(random_seed);  
		isSeeded = true;
	}
	float probability = static_cast<float>(rand()) / RAND_MAX;

	
	if (probability <= 0.05) {
		dir.x = -dir.x;
	}
}



