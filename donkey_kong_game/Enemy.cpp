#include "Enemy.h"

bool Enemy::isOnFloor(Point location) const
{
	char c = boardPtr->getChar(Point(location.getX(), location.getY() + 1));
	return c == boardPtr->getWallSymbol() || c == static_cast<char>(symbolBoard::FLOOR) || c == static_cast<char>(symbolBoard::RIGHT_FLOOR) || c == static_cast<char>(symbolBoard::LEFT_FLOOR);
}

Point Enemy::getPrevLocation()const
{
	Point prev{ location.getX() - dir.x, location.getY() - dir.y }; // Calculate the previous location.
	return prev;
}
