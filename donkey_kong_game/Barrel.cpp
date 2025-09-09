#include "Barrel.h"

// Draws the barrel character at its current location, optionally with color if isBarrelWithColor is true.
void Barrel::draw(char c) const
{
	gotoxyOffset(location.getX(), location.getY());

	if (isWithColor) {
		HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
		SetConsoleTextAttribute(hStdOut, FOREGROUND_RED);
		std::cout << c;
		SetConsoleTextAttribute(hStdOut, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
	}
	else {
		std::cout << c;
	}

}

// Moves the barrel based on its current direction and interactions with the board.
void Barrel::move()
{
	char floorSymbol = boardPtr->getChar(Point(location.getX(), location.getY() + 1)); // Get the symbol directly beneath the barrel.
	updateBarrelDir(floorSymbol);
	Point nextLocation(location.getX() + dir.x, location.getY() + dir.y); // Calculate the next location of the barrel.
	char nextSymbol = boardPtr->getChar(nextLocation);

	if (!boardPtr->isLocationInBoard(nextLocation)) {
		dir = STAY;
		isRunning = false;
	}
	else if (isOnFloor(location) && fallStatus > 0) {
		dir.y = 0;
		if (fallStatus < MAX_FALL) {
			fallStatus = 0;
		}
		else {
			isExploding = true; // Trigger explosion if the fall status exceeds the threshold.
			dir = STAY; // Stop movement.
		}
	}
	else if (!isOnFloor(location)) {
		fall(); // If not on the floor, continue falling.
	}
	location.movePoint(dir.x, dir.y); // Update the barrel's current location.
}

// Increments the barrel's fall status and sets the direction to downward.
void Barrel::fall() {
	dir.y = 1;
	fallStatus++;
}

// Updates the barrel's direction based on the symbol beneath it.
void Barrel::updateBarrelDir(char floorSymbol)
{
	if (floorSymbol == static_cast<char>(symbolBoard::RIGHT_FLOOR)) {
		dir = RIGHT;
		prevDir = RIGHT;
	}
	else if (floorSymbol == static_cast<char>(symbolBoard::LEFT_FLOOR)) {
		dir = LEFT;
		prevDir = LEFT;
	}
	else if (floorSymbol == static_cast<char>(symbolBoard::FLOOR)) {
		dir = prevDir; // Continue moving in the previous direction if it's a regular floor.
	}
	else {
		dir = DOWN;
	}
}

// Resets the barrel to its initial state and location.
void Barrel::restartBarrel()
{
	location = startingLocation;
	isRunning = false;
	fallStatus = 0;
	isExploding = false;
}




