#include "ClimbingGhost.h"

void ClimbingGhost::move()
{
	Point nextLocation(location.getX() + dir.x, location.getY() + dir.y); // Calculate the next location of the ghost.
	char nextSymbol = boardPtr->getChar(nextLocation);
	char prevSymbol = boardPtr->getChar(location);
	char twiceAboveSymbol = boardPtr->getChar(Point(location.getX(), location.getY() + 2));

	Ghost::move();

	if (boardPtr->isLedder(twiceAboveSymbol) && isOnFloor(location)) { 
		dir = { 0,1 };
		isClimbDown = true;
	}
	else if (isClimbDown && boardPtr->isNextSymbolIsFloor(nextSymbol)) { 
		dir = prevDir;
		isClimbDown = false;
	}

	else if (boardPtr->isLedder(prevSymbol) && !isClimbDown) { 
		if (boardPtr->isNextSymbolIsFloor(nextSymbol)) {
			location.setY(location.getY() - 2); 
			dir = prevDir;
			isClimbUp = false;
		}
		else {
			dir = { 0,-1 }; // Climb up
			isClimbUp = true;
		}
	}

	location.movePoint(dir.x, dir.y); // Update the ghost's current location.
}
