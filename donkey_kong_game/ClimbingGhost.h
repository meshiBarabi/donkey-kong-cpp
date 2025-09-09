#pragma once
#include "Ghost.h"

class ClimbingGhost : public Ghost
{
	char symbol = 'X';
	bool isClimbDown = false;
	bool isClimbUp = false;

public:
	ClimbingGhost() : Ghost('X') {}
	void virtual move();
};

