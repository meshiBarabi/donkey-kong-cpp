#pragma once

#include <windows.h>
#include <iostream>
#include <conio.h>


enum class symbolBoard : char { FLOOR = '=', RIGHT_FLOOR = '>', LEFT_FLOOR = '<' }; 
//struct Direction { int x, y; };
//static constexpr Direction RIGHT = { 1,0 };
//static constexpr Direction LEFT = { -1,0 };
//static constexpr Direction DOWN = { 0,1 };
//static constexpr Direction STAY = { 0,0 }; 
//static constexpr Direction UP = { 0,-1 }; 
//static constexpr Direction directions[] = { LEFT, UP,RIGHT,DOWN, STAY };

void gotoxyOffset(int x, int y);
void gotoxy(int x, int y);
void ShowConsoleCursor(bool showFlag);





