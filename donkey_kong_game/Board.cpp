#include "Board.h"

void Board::load(const std::string& fileName)
{
	std::ifstream screen_file(fileName);

	if (!isFileOpen(fileName, screen_file)) {
		std::cerr << "Failed to open file: " << fileName << std::endl;
		return;
	}

	int curr_row = 1;
	int curr_col = 1;
	char c;
	floorGhostPos.clear();  // Reinitialize the list of floor ghost positions
	climbingGhostPos.clear();  // Reinitialize the list of climbing ghost positions

	while (!screen_file.get(c).eof() && curr_row <= MAX_Y) {
		if (c == '\n') {
			// Handle new line (if there is space in the row)
			handleNewLine(curr_row, curr_col);
			curr_col = 1;  // Reset column index
			++curr_row;
			continue;
		}

		if (curr_col <= MAX_X) {
			// Handle special characters
			if (!handleSpecialChars(c, curr_row, curr_col)) {
				originalBoard[curr_row][curr_col++] = c;  // If not a special character, add it to the board
			}
		}
	}
	handleNewLine(curr_row, curr_col);

	// Handle boundary rows (top and bottom)
	handleBoundaryRows(curr_row);

	// Handle side walls (left and right)
	handleSideWalls();

}

void Board::handleNewLine(int& curr_row, int& curr_col)
{
	// If there is space, add padding (spaces) to the end of the row
	if (curr_col < MAX_X) {
#pragma warning(suppress : 4996) // to allow strcpy
		strcpy(originalBoard[curr_row] + curr_col, std::string(MAX_X_BOUNDRIES - curr_col - 1, ' ').c_str());
	}
}

bool Board::handleSpecialChars(char c, int curr_row, int& curr_col)
{
	// Handle special characters
	switch (c) {
	case '@':
		if (gotMario) {
			notValidMario = true;
			return true;
		}
		marioStartPos = { curr_col, curr_row };
		originalBoard[curr_row][curr_col++] = ' ';
		gotMario = true;
		return true;
	case '&':
		if (gotDonkeyKong) {
			notValidDonkeyKong = true;
			return true;
		}
		donkeyKongPos = { curr_col, curr_row };
		originalBoard[curr_row][curr_col++] = c;
		gotDonkeyKong = true;
		return true;
	case '$':
		if (gotPauline) {
			notValidPauline = true;
			return true;
		}
		paulinePos = { curr_col, curr_row };
		originalBoard[curr_row][curr_col++] = c;
		gotPauline = true;
		return true;
	case 'L':
		if (gotL) {
			notValidL = true;
			return true;
		}
		lPos = { curr_col, curr_row };
		originalBoard[curr_row][curr_col++] = ' ';
		gotL = true;
		return true;
	case 'x':
		floorGhostPos.push_back({ curr_col, curr_row });
		originalBoard[curr_row][curr_col++] = ' ';
		return true;
	case 'X':
		climbingGhostPos.push_back({ curr_col, curr_row });
		originalBoard[curr_row][curr_col++] = ' ';
		return true;
	case 'p':
		if (gotHammer) {
			notValidHammer = true;
			return true;
		}
		hammerPos = { curr_col, curr_row };
		originalBoard[curr_row][curr_col++] = ' ';
		gotHammer = true;
		return true;
	default:
		return false;  // If not a special character, return false
	}
}

void Board::handleBoundaryRows(int last_row)
{
	// Handle top and bottom boundary rows
	int final_row = (last_row < MAX_Y ? last_row : MAX_Y);

#pragma warning(suppress : 4996) // to allow strcpy
	strcpy(originalBoard[0], std::string(MAX_X_BOUNDRIES, WALL).c_str());  // Top boundary row

#pragma warning(suppress : 4996) // to allow strcpy
	strcpy(originalBoard[MAX_Y + 1], std::string(MAX_X + 1, static_cast<char>(symbolBoard::FLOOR)).c_str());  // Bottom boundary row

	if (final_row < MAX_Y) {
		// If the row is incomplete, fill the remaining rows with spaces
		for (int i = 1; i <= MAX_X; i++) {
			for (int j = final_row; j <= MAX_Y; j++) {
				originalBoard[j][i] = ' ';
			}
		}
	}
}

void Board::handleSideWalls()
{
	// Handle the side walls (left and right)
	for (int row = 0; row < MAX_Y_BOUNDRIES; ++row) {
		originalBoard[row][0] = WALL;  // Left wall
		originalBoard[row][MAX_X + 1] = WALL;  // Right wall
	}
}

bool Board::isFileOpen(const std::string& filename, std::ifstream& file)
{
	if (!file.is_open()) {
		std::cerr << "Error: Could not open file " << filename << std::endl;
		return false;
	}
	return true;
}

// Validates the board by checking for duplicate or missing essential elements and outputs specific error messages if the board is invalid.
bool Board::checkBoardValidation(const char* fileName) const
{
	bool valid = true;

	// Check for various invalid conditions, such as duplicate or missing characters
	if (notValidMario || notValidDonkeyKong || notValidHammer || notValidL || notValidPauline ||
		notValidGhost || !gotMario || !gotPauline || !gotDonkeyKong || !gotL) {
		valid = false; // If any condition fails, the board is invalid

		system("cls");
		gotoxy(20, 5);
		std::cout << "ERROR! " << fileName << " is Not Valid : \n";

		// Provide detailed reasons why the board is invalid
		if (notValidMario) {
			std::cout << "Mario appears twice.\n";
		}
		if (notValidHammer) {
			std::cout << "Hammer appears twice.\n";
		}
		if (notValidDonkeyKong) {
			std::cout << "Donkey Kong appears twice.\n";
		}
		if (notValidPauline) {
			std::cout << "Pauline appears twice.\n";
		}
		if (notValidL) {
			std::cout << "L appears twice.\n";
		}
		if (notValidGhost) {
			std::cout << "Ghost is not on the floor.\n";
		}
		if (!gotMario) {
			std::cout << "Mario does not appear.\n";
		}
		if (!gotPauline) {
			std::cout << "Pauline does not appear.\n";
		}
		if (!gotDonkeyKong) {
			std::cout << "Donkey Kong does not appear.\n";
		}
		if (!gotL) {
			std::cout << "L does not appear.\n";
		}

		Sleep(1500);
	}

	return valid;
}

// Resets all character-related flags to their initial states, marking that no characters have been found or validated yet.
void Board::restartCharacters()
{
	gotMario = false;
	gotDonkeyKong = false;
	gotPauline = false;
	gotL = false;
	gotHammer = false;
	notValidMario = false;
	notValidDonkeyKong = false;
	notValidPauline = false;
	notValidL = false;
	notValidHammer = false;
	notValidGhost = false;
}



// Resets the current state of the board to its original state
void Board::reset() {
	for (int i = 0; i < MAX_Y_BOUNDRIES; i++) {
		memcpy(currentBoard[i], originalBoard[i], MAX_X_BOUNDRIES);
	}
}

// Prints the current state of the board to the console
void Board::print() const {

	system("cls");
	gotoxy(0, 0);

	for (int i = 1; i < MAX_Y; i++) {
		std::cout.write(&currentBoard[i][1], MAX_X);
		std::cout << '\n';
	}
	std::cout.write(&currentBoard[MAX_Y][1], MAX_X);
}
