#include "Menu.h"
#include "FileInputGame.h"
#include "HumanInputGame.h"


// This function displays the menu options to the user
void Menu::displayMenus(bool isLoad, bool isSilent, bool isSave)
{
	char choice;

	ShowConsoleCursor(false);
	if (isLoad) {
		game = new FileInputGame;
	}
	else if (isSave || (!isSilent && !isLoad && !isSave)) {
		game = new HumanInputGame;
	}
	print(welcomeBoard);

	do {
		choice = game->handleManuChoice(); 
		switch (choice) {
		case '1':
			game->run(DEFULT_BOARD_CHOICE, isSilent,isLoad);
			print(welcomeBoard);
			continue;

		case '2':
			game->setColor(false);
			continue;
		case '3':
			game->selectBoard(isSilent,isLoad);
			print(welcomeBoard);
			continue;
		case '8':
			print(instructionsBoard);
			game->handleManuChoice();
			print(welcomeBoard);
			continue;

		case '9':
			return;

		}

	} while (choice != '9');
	delete game;
	game = nullptr;
}

// This function prints the content of the board (array of strings) to the console
void Menu::print(const char** b) const {
	gotoxy(0, 0);
	for (int i = 0; i < MAX_Y - 1; i++) {
		std::cout << b[i] << '\n';
	}
	std::cout << b[MAX_Y - 1];
}


