#include <iostream>
#include "GameConfig.h"

void gotoxyOffset(int x, int y)
{
	gotoxy(x - 1, y - 1);
}

//This function moves the console cursor to the specified (x, y) coordinates.
void gotoxy(int x, int y) {
	std::cout.flush();
	COORD coord;
	coord.X = x;
	coord.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

//This function toggles the visibility of the console cursor based on the given flag.
void ShowConsoleCursor(bool showFlag) {
	HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO     cursorInfo;
	GetConsoleCursorInfo(out, &cursorInfo);
	cursorInfo.bVisible = showFlag;
	SetConsoleCursorInfo(out, &cursorInfo);
}



