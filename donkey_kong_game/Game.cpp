#include "Game.h"


//Adds a new barrel to the game if conditions are met (time and maximum barrels).
void Game::addNewBarrel(size_t iteration) {

	if (iteration % 10 == 0) {
		Barrel b;
		barrels.push_back(b);
		barrels[numBarrels].setBoard(board);
		barrels[numBarrels].setLocation(board.getDonkeyPos());
		barrels[numBarrels].setRunning(true);
		barrels[numBarrels].setColor(isWithColor);

		// Sets the initial direction of the barrel based on its index.
		if (numBarrels % 2 == 0) {
			barrels[numBarrels].setInitialDirection(Barrel::getRight());
		}
		else {
			barrels[numBarrels].setInitialDirection(Barrel::getLeft());
		}
		numBarrels++; // Increases the number of barrels in play.
	}
}

// Draws Mario, barrels, and the lives counter on the console.
void Game::drawEntities() const
{
	mario.draw();

	if (!mario.getIsWithHammer() && board.getHammerPos().getX() != 0 && board.getHammerPos().getY() != 0) {
		if (isWithColor) {
			HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
			SetConsoleTextAttribute(hStdOut, FOREGROUND_GREEN | FOREGROUND_RED);
			gotoxyOffset(board.getHammerPos().getX(), board.getHammerPos().getY());
			std::cout << 'p';
			SetConsoleTextAttribute(hStdOut, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
		}
		else {
			gotoxyOffset(board.getHammerPos().getX(), board.getHammerPos().getY());
			std::cout << 'p';
		}
	}

	for (int i = 0; i < barrels.size(); i++) {
		if (barrels[i].getIsRunning()) {
			barrels[i].draw();
		}
	}
	for (int i = 0; i < ghosts.size(); i++) {
		if (ghosts[i]->getIsRunning()) {
			ghosts[i]->draw();
		}
	}
	drawLives(); // Displays the number of lives remaining.
}

// Erases Mario and barrels from the console to prepare for their next position.
void Game::eraseEntities()const {
	mario.erase();
	for (int i = 0; i < barrels.size(); i++) {
		if (barrels[i].getIsRunning()) {
			barrels[i].erase();
		}
	}
	for (int i = 0; i < ghosts.size(); i++) {
		if (ghosts[i]->getIsRunning()) {
			ghosts[i]->erase();
		}
	}
}

// Moves Mario and barrels based on their current state and direction.
void Game::moveEntities() {

	mario.move(); // Moves Mario based on user input.

	for (int i = 0; i < barrels.size(); i++) {
		if (barrels[i].getIsRunning()) {
			barrels[i].move();
		}
	}

	for (int i = 0; i < ghosts.size(); i++) {
		if (ghosts[i]->getIsRunning()) {
			ghosts[i]->move();
		}
	}
}

// Checks for collisions between Mario and barrels.
void Game::checkCollisions() {
	Point marioLocation = mario.getLocation();

	checkCollisionWithBarrel(marioLocation);
	checkCollisionWithGhost(marioLocation);
	checkCollisionGhostWithGhost();
}

void Game::checkCollisionWithBarrel(Point marioLocation)
{
	for (int i = 0; i < barrels.size(); i++) {
		Point barrelLocation = barrels[i].getLocation();
		Point prevBarrelLocation = barrels[i].getPrevLocation();

		if (barrels[i].getIsRunning()) {
			// If Mario and a barrel are in the same location, Mario dies.
			if (isInSameLocation(barrelLocation, marioLocation, prevBarrelLocation)) {
				mario.setDead(true);
				break;
			}
			else if (barrels[i].getIsExploding()) {
				// Checks if Mario is within the explosion radius of a barrel.
				if (mario.isMarioInRadius(barrels[i].getLocation(), mario.getLocation())) {
					mario.setDead(true);
				}
				barrels[i].setRunning(false);
			}
		}
	}
}

void Game::checkCollisionWithGhost(Point marioLocation)
{
	for (int i = 0; i < ghosts.size(); i++) {
		Point ghostLocation = ghosts[i]->getLocation();
		Point prevGhostLocation = ghosts[i]->getPrevLocation();
		if (ghosts[i]->getIsRunning()) {
			// If Mario and ghost are in the same location, Mario dies.
			if (isInSameLocation(ghostLocation, marioLocation, prevGhostLocation)) {
				mario.setDead(true);
				break;
			}
		}
	}
}

void Game::checkCollisionGhostWithGhost()
{
	for (int i = 0; i < ghosts.size(); i++) {

		for (int j = 0; j < ghosts.size(); j++) {

			if (isAboutToCollide(ghosts[i], ghosts[j])) {
				ghosts[i]->setIsCollosion(true);
				ghosts[j]->setIsCollosion(true);
			}
		}
	}
}

bool Game::isAboutToCollide(const Ghost* g1, const Ghost* g2)const {
	return ((g1->getLocation().getX() + g1->getDir().x == g2->getLocation().getX()) && (g1->getLocation().getY() == g2->getLocation().getY()));
}

// Helper function to check if two points (barrel and Mario) are in the same location.
bool Game::isInSameLocation(Point enemyP, Point marioP, Point prevEnemyP)const {
	return (enemyP == marioP || prevEnemyP == marioP);
}

void Game::GameOverMsg() const
{
	std::cout << "\n";
	std::cout << "\n";
	std::cout << "\n";
	std::cout << "\n";
	std::cout << "\n";
	std::cout << "\n";
	std::cout << "\n";
	std::cout << "\n";
	std::cout << "      GGGGG     AAAAA   M     M  EEEEE        OOOOO  V     V  EEEEE  RRRRR      \n";
	std::cout << "     G         A     A  MM   MM  E           O     O  V   V   E      R    R     \n";
	std::cout << "     G  GGGG   AAAAAAA  M M M M  EEEE        O     O   V V    EEEE   RRRRR      \n";
	std::cout << "     G     G   A     A  M  M  M  E           O     O    V     E      R   R      \n";
	std::cout << "      GGGGG    A     A  M     M  EEEEE        OOOOO     V     EEEEE  R    R     \n";

}

void Game::WinMsg() const
{
	std::cout << "\n";
	std::cout << "\n";
	std::cout << "\n";
	std::cout << "\n";
	std::cout << "        Y   Y  OOOOO  U   U       SSSSS   AAAAA  V     V EEEEE DDDDD     \n";
	std::cout << "         Y Y  O     O U   U      S       A     A V     V E     D    D    \n";
	std::cout << "          Y   O     O U   U       SSS    AAAAAAA  V   V  EEEE  D    D    \n";
	std::cout << "          Y   O     O U   U          S   A     A   V V   E     D    D    \n";
	std::cout << "          Y    OOOOO   UUU       SSSSS   A     A    V    EEEEE DDDDD     \n";
	std::cout << "\n";
	std::cout << "\n";
	std::cout << "              PPPPP   AAAAA  U   U  L      IIIII  N   N  EEEEE           \n";
	std::cout << "              P    P A     A U   U  L        I    NN  N  E               \n";
	std::cout << "              PPPPP  AAAAAAA U   U  L        I    N N N  EEEE            \n";
	std::cout << "              P      A     A U   U  L        I    N  NN  E               \n";
	std::cout << "              P      A     A  UUU   LLLLL  IIIII  N   N  EEEEE           \n";
	std::cout << "\n";
	std::cout << "                              CONGRADULATIONS!        ";
}

void Game::getAllBoardFileNames(std::vector<std::string>& vec_to_fill)
{
	namespace fs = std::filesystem;
	for (const auto& entry : fs::directory_iterator(fs::current_path())) {
		auto filename = entry.path().filename();
		auto filenameStr = filename.string();
		if (filenameStr.substr(0, 6) == "dkong_" && filename.extension() == ".screen") {
			vec_to_fill.push_back(filenameStr);
		}
	}
	std::sort(vec_to_fill.begin(), vec_to_fill.end());
}

// Main game loop: handles game logic, input, and rendering.
void Game::run(int boardChoice, bool isSilent, bool isLoad)
{
	ShowConsoleCursor(false);

	// If no board is selected, initialize the files vector
	if (!isBoardSelected) {
		setFilesVector();
	}

	// Loop through the available boards, starting from the chosen board
	for (size_t i = boardChoice; i < fileNames.size(); i++) {

		const auto& filename = fileNames[i];
		long random_seed;
		bool unmatching_result_found = false;
		Steps steps;
		Results results;
		std::string filename_prefix = filename.substr(0, filename.find_last_of('.'));
		std::string stepsFilename = filename_prefix + ".steps";
		std::string resultsFilename = filename_prefix + ".result";

		// Initialize the game state (e.g., load or save steps/results and set up the random seed)
		initializeGameState(steps, results, random_seed, stepsFilename, resultsFilename);

		srand(random_seed);
		size_t iteration = 0;

		// Initialize the board and related settings
		if (!loadBoard(filename, random_seed)) continue;

		// Reset the game if it's over
		if (isGameOver) {
			resetGame();
			break;
		}

		// Main game loop
		while (++iteration, lives >= 0 || isWin()||!unmatching_result_found) {

			size_t nextDeathIteration = 0;

			// Handle iteration-specific results (e.g., death events or mismatches)
			if (handleIterationResults(iteration, results, filename, unmatching_result_found, nextDeathIteration)) {
				break;
			}
			handleGameLoop(iteration);

			// Check the current game status (e.g., life count, win state, death events)
			checkGameStatus(iteration, results, filename, unmatching_result_found, nextDeathIteration, isLoad, isSilent);
			if (isGameOver || isWin() || errorReported) {
				isGameOver = false;
				errorReported = false;
				break;
			}
			// Check collisions and draw entities
			checkCollisions();
			drawEntities();

			// Handle user input or steps from the file
			handleUserInput(steps, iteration);

			// Game timing settings
			Sleep(!isLoad ? 50 : isSilent ? 0 : 10);

			eraseEntities();
			moveEntities();
		}
		// Finalize and save results and steps at the end of the loop
		finalizeGameResults(results, steps, iteration, unmatching_result_found, filename, stepsFilename, resultsFilename);
		iteration = 0;
	}
	// Reset game-related variables at the end
	endOfFilesVec();
	
}

void Game::endOfFilesVec()
{
	score = 0;
	isBoardSelected = false;
	fileNames.clear();
	setColor(true);
	resetGame();
}

// Function to reset the game after game over
void Game::resetGame() {
	isGameOver = false;
	lives = MAX_LIVES;
}

// Function to load the board and initialize enemies
bool Game::loadBoard(const std::string& filename, long random_seed)
{
	board.restartCharacters();
	board.load(filename);
	setGhosts(random_seed);
	board.reset();

	ghostsValidation();
	if (!board.checkBoardValidation(filename.c_str())) {
		board.restartCharacters();
		return false;  // If the board is invalid, move to the next one
	}

	mario.setBoard(board);
	winningLocation = board.getPaulinePos();  // Set the winning location (Pauline's position)
	mario.resetMario();
	board.print();

	return true;
}

// Function to handle game loop actions such as barrel addition and hammer case
void Game::handleGameLoop(size_t iteration)
{
	addNewBarrel(iteration);
	mario.hammerCase();
}

// Function to check the game status (life, win, death)
void Game::checkGameStatus(size_t iteration, Results& results, const std::string& filename,
	bool& unmatching_result_found, size_t& nextDeathIteration, bool isLoad, bool isSilent)
{
	if (mario.isMarioDead()) {
		lives--;
		if (lives > 0) {
			initializeAfterDeath();
			if (reportError(iteration, results, filename, unmatching_result_found, nextDeathIteration)) {
				errorReported = true;
			}
			printDeathMessage(isLoad, isSilent);
		}
		else {
			gameOver(isLoad, isSilent);
			isGameOver = true;
		}

	}
	else if (isWin()) {
		marioWins(isLoad, isSilent);
	}

	if (!mario.isMarioDead() && nextDeathIteration == iteration) {
		if (MissedDeathEvent(filename, iteration, unmatching_result_found)) {
			errorReported = true;
		}
	}
}

// Pauses the game until the player presses ESC again.
void Game::pause()const
{
	while (true) {
		if (_kbhit()) {
			char key = _getch();
			if (key == ESC) {
				return;
			}
		}
		Sleep(50);
	}
}

// Checks if Mario has reached the winning location.
bool Game::isWin()const
{
	Point marioLocation = mario.getLocation();
	return (winningLocation == marioLocation);
}

// Handles the game-over state.
void Game::gameOver(bool isLoad, bool isSilent)
{
	mario.setIsWithHammer(false);
	score = 0;
	isBoardSelected = false;
	board.restartCharacters();
	restartAllBarels();
	restartGhostsBeforeNewStage();
	printGameOver(isLoad, isSilent);
	setColor(true);
	fileNames.clear();

}
// Function to calculate the Euclidean distance between Mario and Pauline
double Game::calculateDistance(Point marioPos, Point paulinePos) const {
	int dx = marioPos.getX() - paulinePos.getX();
	int dy = marioPos.getY() - paulinePos.getY();
	return std::sqrt(dx * dx + dy * dy);  // Using the Euclidean distance formula
}

// Handles the state where Mario wins the game.
void Game::marioWins(bool isLoad, bool isSilent)
{
	// Calculate the distance between Mario and Pauline
	double distance = calculateDistance(board.getMarioPos(), board.getPaulinePos());
	int bonus = 0;
	if (lives == MAX_LIVES) {
		bonus = 30;
	}
	// Score will increase based on distance (the further away, the higher the score)
	score += static_cast<int>((distance * winScoreIncrease) + bonus);
	board.setHammerPos({ 0, 0 });
	mario.setIsWithHammer(false);
	board.restartCharacters();
	restartAllBarels();
	restartGhostsBeforeNewStage();
	printWinMessage(isLoad, isSilent);
	setColor(isWithColor);
}

// This function handles the action of "killing" enemies (barrels and ghosts) in the game.
void Game::killEnemy()
{
	for (int i = 0; i < barrels.size(); i++) {
		if (isMariokilledEnemy(barrels[i].getLocation())) {
			barrels[i].setRunning(false);
			barrels[i].erase();
		}
	}
	for (int i = 0; i < ghosts.size(); i++) {
		if (isMariokilledEnemy(ghosts[i]->getLocation())) {
			ghosts[i]->setRunning(false);
			ghosts[i]->erase();
		}
	}
}

// This function checks if Mario has "killed" an enemy by determining whether
bool Game::isMariokilledEnemy(Point enemyP)const
{
	int killDistance1, killDistance2;

	if (mario.getDirX() == 0) {
		// Calculate the "kill range" based on Mario's previous horizontal direction
		killDistance1 = (mario.getLocation().getX() + mario.getPrevX());
		killDistance2 = (mario.getLocation().getX() + (mario.getPrevX() * 2));
	}
	else {
		// Calculate the "kill range" based on Mario's current horizontal direction
		killDistance1 = (mario.getLocation().getX() + mario.getDirX());
		killDistance2 = (mario.getLocation().getX() + (mario.getDirX() * 2));
	}
	Point killPoint1 = { killDistance1, mario.getLocation().getY() };
	Point killPoint2 = { killDistance2, mario.getLocation().getY() };

	return (killPoint1 == enemyP || killPoint2 == enemyP);
}

// Toggles color rendering for Mario and barrels.
void Game::setColor(bool color)
{
	isWithColor = color;
	mario.setColor(color);
	for (int i = 0; i < barrels.size(); i++) {
		barrels[i].setColor(color);
	}
	for (int i = 0; i < ghosts.size(); i++) {
		ghosts[i]->setColor(color);
	}
}

// Resets the board and entities after Mario dies.
void Game::initializeAfterDeath() {
	board.reset();
	mario.resetMario();
	eraseEntities();
	restartAllBarels();
	restartAllGhosts();
	board.print();
}

// Resets all barrels to their initial state.
void Game::restartAllBarels() {
	for (int i = 0; i < barrels.size(); i++) {
		barrels[i].restartBarrel();
	}
	numBarrels = 0;
}

void Game::restartAllGhosts()
{
	for (int i = 0; i < ghosts.size(); i++) {
		ghosts[i]->restartGhost();
		if (i % 2 == 0) {
			ghosts[i]->setInitialDirection(Ghost::getRight());
		}
		else {
			ghosts[i]->setInitialDirection(Ghost::getLeft());
		}
	}
}

void Game::restartGhostsBeforeNewStage()
{
	ghosts.clear();
	for (int i = 0; i < ghosts.size(); i++) {
		ghosts[i]->restartGhost();
	}
}

void Game::setGhosts(long random_seed)
{
	std::vector<Point> floorGhostsPos = board.getFloorGhostsPos();
	std::vector<Point> climbingGhostsPos = board.getClimbingGhostsPos();
	ghosts.clear();

	for (const auto& pos : floorGhostsPos) {
		Ghost* ghost = new FloorGhost();
		ghost->setStartingLocation(pos);
		ghost->setLocation(pos);
		ghost->setBoard(board);
		ghost->setRunning(true);
		ghost->setColor(isWithColor);
		ghost->setRandomSeed(random_seed); 
		if (ghosts.size() % 2 == 0) {
			ghost->setInitialDirection(Ghost::getRight());
		}
		else {
			ghost->setInitialDirection(Ghost::getLeft());
		}
		ghosts.push_back(ghost);
	}

	for (const auto& pos : climbingGhostsPos) {
		Ghost* ghost = new ClimbingGhost();
		ghost->setStartingLocation(pos);
		ghost->setLocation(pos);
		ghost->setBoard(board);
		ghost->setRunning(true);
		ghost->setColor(isWithColor);
		if (ghosts.size() % 2 == 0) {
			ghost->setInitialDirection(Ghost::getRight());
		}
		else {
			ghost->setInitialDirection(Ghost::getLeft());
		}
		ghosts.push_back(ghost);
	}
}

// Displays the remaining lives on the console.
void Game::drawLives() const {

	int xlPos = board.getLPos().getX();
	int ylPos = board.getLPos().getY();

	if (isWithColor) {
		HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
		SetConsoleTextAttribute(hStdOut, FOREGROUND_BLUE);
		gotoxyOffset(xlPos, ylPos);
		std::cout << " SCORE: " << score << " ";
		std::cout << "LIVES: ";
		printLives();
		if (mario.getIsWithHammer()) {
			gotoxy(xlPos, ylPos);
			SetConsoleTextAttribute(hStdOut, FOREGROUND_GREEN | FOREGROUND_RED);
			std::cout << "MARIO WITH HAMMER ";
		}

		SetConsoleTextAttribute(hStdOut, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
	}
	else {
		gotoxyOffset(xlPos, ylPos);
		std::cout << "SCORE: " << score << " ";
		std::cout << "LIVES: " << lives << " ";
		if (mario.getIsWithHammer()) {
			gotoxy(xlPos, ylPos);
			std::cout << "MARIO WITH HAMMER ";
		}
	}
}

// Displays a death message when Mario dies.
void Game::printDeathMessage(bool isLoad, bool isSilent) const {
	gotoxy(DML_X, DML_Y);
	if (isWithColor) {
		HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
		SetConsoleTextAttribute(hStdOut, FOREGROUND_RED);
		std::cout << "Mario died! Restarting stage...";
		std::this_thread::sleep_for(std::chrono::seconds(2));
		SetConsoleTextAttribute(hStdOut, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
	}
	else {
		std::cout << "Mario died! Restarting stage...";
		std::this_thread::sleep_for(std::chrono::seconds(2));
	}
	gotoxy(DML_X, DML_Y);
	std::cout << std::string(40, ' '); // Clears the message.
}

// Displays a game-over message when Mario loses all lives.
void Game::printGameOver(bool isLoad,bool isSilent) const
{
	system("cls");
	if (isWithColor) {
		HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
		SetConsoleTextAttribute(hStdOut, FOREGROUND_RED);
		GameOverMsg();
		SetConsoleTextAttribute(hStdOut, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
	}
	else {
		GameOverMsg();
	}
	Sleep(!isLoad ? 1000 : isSilent ? 0 : 10);
}

// Displays a victory message when Mario wins.
void Game::printWinMessage(bool isLoad, bool isSilent) const
{
	system("cls");
	if (isWithColor) {
		HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
		SetConsoleTextAttribute(hStdOut, FOREGROUND_GREEN);
		WinMsg();
		SetConsoleTextAttribute(hStdOut, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
	}
	else {
		WinMsg();
	}
	Sleep(!isLoad ? 1000 : isSilent ? 0 : 10);
}

void Game::ghostsValidation()
{
	for (int i = 0; i < ghosts.size(); i++) {
		if (!ghosts[i]->isOnFloor(ghosts[i]->getLocation())) {
			board.setNotValidGhost(true);
		}
	}
}

void Game::selectBoard(bool isSilent, bool isLoad)
{
	setFilesVector();
	if (fileNames.empty()) {
		return;
	}

	system("cls");
	gotoxy(0, 6);
	std::cout << "Available boards: " << std::endl;
	std::cout << "Please select a board (1-" << fileNames.size() << ") \nand after press enter: \n";

	for (size_t i = 0; i < fileNames.size(); ++i) {
		std::cout << i + 1 << ". " << fileNames[i] << std::endl;
	}

	int choice = 0;
	std::cin >> choice;
	if (choice < 1 || choice > fileNames.size()) {
		system("cls");
		gotoxy(15, 6);
		std::cout << "Invalid choice. Returning to main menu." << std::endl;
		Sleep(1000);
		return;
	}
	isBoardSelected = true;
	run(choice - 1, isSilent, isLoad);
}

void Game::setFilesVector()
{
	getAllBoardFileNames(fileNames);

	if (fileNames.empty()) {
		system("cls");
		gotoxy(15, 6);
		std::cout << "ERROR! No board files found!";
		Sleep(1500);
		return;
	}
}

void Game::drawHeartIcon() const
{
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	CONSOLE_SCREEN_BUFFER_INFO csbi;
	GetConsoleScreenBufferInfo(hConsole, &csbi);
	WORD originalAttributes = csbi.wAttributes;

	SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_INTENSITY);

	_setmode(_fileno(stdout), _O_U16TEXT);

	std::wcout << L"\u2665";

	_setmode(_fileno(stdout), _O_TEXT);

	SetConsoleTextAttribute(hConsole, originalAttributes);
}

void Game::printLives() const
{
	for (int i = 0; i < lives; i++) {
		drawHeartIcon();
	}
}

void Game::reportResultError(const std::string& message, const std::string& filename, size_t iteration) {
	system("cls");
	std::cout << "Screen " << filename << " - " << message << '\n';
	std::cout << "Iteration: " << iteration << '\n';
	std::cout << "Press any key to continue to next screens (if any)" << std::endl;
	_getch();
}