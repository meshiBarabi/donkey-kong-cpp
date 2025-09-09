#pragma once
#include "GameConfig.h"
#include "Game.h"

class Menu
{
	static constexpr int MAX_X = 80;
	static constexpr int MAX_Y = 25;
	static constexpr int DEFULT_BOARD_CHOICE = 0;
	Game* game = nullptr;
	const char* welcomeBoard[MAX_Y] = {
	"                                                                                ",
	"                                                                                ",
	"                                                                                ",
	"                           WELCOME TO DONKEY KONG GAME                          ",
	"                                                                                ",
	"                                                                                ",
	"                                 MAIN MENU                                      ",
	"                                                                                ",
	"                             (1) Start a new game                               ",
	"                             (2) Turn off colors in game                        ",
	"                             (3) Choose board and start                         ",
	"                             (8) Instructions and keys                          ",
	"                             (9) EXIT                                           ",
	"                                                                                ",
	"                                                                                ",
	"                                                                                ",
	"                      Use the keys to navigate through the menu                 ",
	"                                                                                ",
	"                                                                                ",
	"                                                                                ",
	"                                                                                ",
	"                                                                                ",
	"                                                                                ",
	"                                                                                ",
	"                                                                                ",
	};

	const char* instructionsBoard[MAX_Y] = {
		 "                                                                                ",
		 "                                                                                ",
		 "                                                                                ",
		 "                                                                                ",
		 "                                                                                ",
		 "                                                                                ",
		 "                                                                                ",
		 "                                 Instructions:                                  ",
		 "                        Move Mario with the following keys:                     ",
		 "                                 LEFT:  a or A                                  ",
		 "                                 RIGHT: d or D                                  ",
		 "                                 UP:    w or W                                  ",
		 "                                 DOWN:  x or X                                  ",
		 "                                 STAY:  s or S                                  ",
		 "                                 HAMMER:  p or P                                ",
		 "                 Your goal is to save Pauline. Be carful from ghosts            ",
		 "                 and barrels. By collect Hammer (p) you can kill them.          ",
		 "                Press ESC during the game to pause or return to the menu.       ",
		 "                       Press any key to return to the menu.                     ",
		 "                                                                                ",
		 "                                                                                ",
		 "                                                                                ",
		 "                                                                                ",
		 "                                                                                ",
		 "                                                                                ",
	};

public:
	void displayMenus(bool isLoad, bool isSilent, bool isSave);
	void print(const char** b) const;
};

