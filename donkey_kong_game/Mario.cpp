#include <cctype>
#include "Mario.h"

// Draws Mario at the current location with the specified character.
// If Mario is in color mode, changes the text color temporarily to blue.
void Mario::draw(char c) const
{
	gotoxyOffset(location.getX(), location.getY());

	if (isMarioWithColor) {
		HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
		SetConsoleTextAttribute(hStdOut, FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
		std::cout << c;
		SetConsoleTextAttribute(hStdOut, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
	}
	else {
		std::cout << c;
	}
}


// Handles key input to control Mario's movement and actions.
bool Mario::keyPressed(char key) 
{
	char newKey;
	newKey = tolower(key); // Convert the key to lowercase for uniformity.

	for (int i = 0; i < numKeys; i++) {
		if (newKey == keys[i]) {
			prevDir = dir;
			if (newKey == UP_KEY) {	
				upCase();
				return true;
			}
			else if (newKey == DOWN_KEY) { 
				downCase();
				return true;
			}
			else { // Handle other directions.
				dir = directions[i];
				if (newKey != STAY_KEY) {
					isClimb = false;
					isClimbDown = false;
				}
				return true;
			}
		}
	}
	return false;
}

// Handles the logic when the UP key is pressed.
void Mario::upCase()
{
	dir.y = -1; 
	char prevSymbol = boardPtr->getChar(location);
	if (boardPtr->isLedder(prevSymbol)) { // If Mario is on a ladder, enable climbing.
		isClimb = true;
	}
	else if (isOnFloor(location)) { // If Mario is on the floor, check for jumping conditions.
		Point nextLocation(location.getX() + dir.x, location.getY() + dir.y);
		char nextSymbol = boardPtr->getChar(nextLocation);
		if (!boardPtr->isNextSymbolIsFloor(nextSymbol)) {
			isJump = true; 
		}
	}
}

// Handles the logic when the DOWN key is pressed.
void Mario::downCase()
{
	dir = DOWN; // Set the direction to downward.
	char prevSymbol = boardPtr->getChar(location);
	Point nextLocation(location.getX() + dir.x, location.getY() + dir.y);
	char nextSymbol = boardPtr->getChar(nextLocation);
	char twiceBelow = boardPtr->getChar(Point(location.getX(), location.getY() + 2));
	if (boardPtr->isLedder(prevSymbol) && !boardPtr->isNextSymbolIsFloor(nextSymbol)) {
		isClimbDown = true; // Enable climbing down.
	}
	else if (isOnFloor(location) && boardPtr->isLedder(twiceBelow)) {
		isClimbDown = true; // Enable climbing down if a ladder is below.
	}
}

// Handles Mario's movement logic based on current direction and state.
void Mario::move() {

	Point nextLocation(location.getX() + dir.x, location.getY() + dir.y);
	char nextSymbol = boardPtr->getChar(nextLocation);

	if (!boardPtr->isLocationInBoard(nextLocation)) {// Stop movement if out of bounds.
		dir = STAY;
		if (isMarioAtFall())
			fallStatus = 0;

	}
	else if (boardPtr->isNextSymbolIsFloor(nextSymbol) && !isClimbDown && !isClimb) {
		dir.y = 0;
		if (isFallAfterJump || fallStatus < MAX_FALL) {
			isFallAfterJump = false;
			fallStatus = 0;
		}
		else if ((fallStatus >= MAX_FALL && isOnFloor(location))) { // If falling for too long, Mario dies.
			isDead = true;
		}
	}
	else if (isClimb) { // Handle climbing.
		climb(nextLocation, nextSymbol);
	}
	else if (isJump) { // Handle jumping.
		jump();
	}
	else if (isClimbDown) { // Handle climbing down.
		climbDown(nextSymbol);
	}
	else if (!isOnFloor(location)) { // Handle falling.
		if (isFallAfterJump && fallStatus >= 2)
			isFallAfterJump = false;
		fall();
	}

	location.movePoint(dir.x, dir.y); // Update Mario's location.
}

// Handles the logic for climbing upward.
void Mario::climb(Point nextLocation, char nextSymbol)
{
	dir.x = 0;
	if (boardPtr->isNextSymbolIsFloor(nextSymbol)) { // Stop climbing if reaching the floor.
		location.setY(nextLocation.getY() - 1);
		dir = STAY;
		isClimb = false;
	}
}

// Handles the jumping logic for Mario.
void Mario::jump()
{
	if (jumpStatus == 0) { // Starting the jump.
		if (isOnFloor(location)) {
			jumpStatus++;
		}
	}
	else if (jumpStatus == 1) { // Mid-jump.
		jumpStatus++;
	}
	else if (jumpStatus == 2) { // End of the jump.
		jumpStatus = 0;
		isJump = false;
		isFallAfterJump = true;
		dir.y = 1; // Start falling after the jump.
	}
}

// Handles the logic for climbing down a ladder.
void Mario::climbDown(char nextSymbol) {

	dir.x = 0;
	char prevSymbol = boardPtr->getChar(location);
	if (boardPtr->isNextSymbolIsFloor(nextSymbol) && boardPtr->isLedder(prevSymbol)) {
		isClimbDown = false; // Stop climbing down if reaching the floor.
		dir = STAY;
	}
}

// Handles the logic for falling.
void Mario::fall() {
	dir.y = 1; // Move downward.
	fallStatus++;
}

// Checks if Mario is within the explosion radius of a point.
bool Mario::isMarioInRadius(Point locationB, Point locationM) const
{
	int disY = locationB.getY() - locationM.getY();
	int disX = locationB.getX() - locationM.getX();
	double distance = std::sqrt(((disY) * (disY)) + ((disX) * (disX)));
	return (distance <= explodeRadius);
}

// Checks if Mario is currently falling.
bool Mario::isMarioAtFall() const
{
	return (fallStatus > 0);
}

void Mario::hammerCase()
{
	if (location == boardPtr->getHammerPos()) {
		isMarioWithHammer = true;
	}
}

// Resets Mario to the starting position and clears all states.
void Mario::resetMario()
{
	location.setPoint(startingLocation);
	dir = STAY;
	jumpStatus = 0;
	isJump = false;
	isClimb = false;
	isClimbDown = false;
	isFallAfterJump = false;
	fallStatus = 0;
	isDead = false;
}
