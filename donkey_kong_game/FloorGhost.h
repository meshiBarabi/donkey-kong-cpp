#pragma once
#include "Ghost.h"

class FloorGhost : public Ghost
{
	char symbol = 'x';

public:
	FloorGhost() : Ghost('x') {}
	void move() override;
};

