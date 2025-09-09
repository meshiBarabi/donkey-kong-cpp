#pragma once
class Point
{
	int x, y;

public:
	constexpr Point(int _x=0, int _y=0) :x(_x), y(_y) {}

	int getX() const { return x; }
	int getY() const { return y; }

	void setX(int newX) { x = newX; } 
	void setY(int newY) { y = newY; }
	void setPoint(const Point& p) {
		*this = p;
	}
	void movePoint(int moveX, int moveY) {
		x = x + moveX;
		y = y + moveY;
	}
	bool operator==(Point p1)const { return(x == p1.x && y == p1.y); }

	
};

