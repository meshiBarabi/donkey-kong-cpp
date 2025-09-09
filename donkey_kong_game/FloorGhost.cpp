#include "FloorGhost.h"

void FloorGhost::move()
{
	Ghost::move();

	location.movePoint(dir.x, dir.y); // Update the ghost's current location.
}
