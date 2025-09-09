#include "FileInputGame.h"

char FileInputGame::handleManuChoice()
{
	return '1';
}


void FileInputGame::initializeGameState(Steps& steps, Results& results, long& random_seed, const std::string& stepsFilename, const std::string& resultsFilename)
{
	steps = Steps::loadSteps(stepsFilename);
	random_seed = steps.getRandomSeed();
	results = Results::loadResults(resultsFilename);
}

bool FileInputGame::handleIterationResults(size_t iteration, Results& results, const std::string& fileName, bool& unmatching_result_found, size_t& nextDeathIteration)
{
	if (results.isFinishedBy(iteration) && !isWin() && isGameOver) {
		reportResultError("Test failed: results file reached finish while game hadn't!", fileName, iteration);
		unmatching_result_found = true;
		return true;
	}
	else {
		nextDeathIteration = results.getNextDeathIteration();
		return false;
	}
}

void FileInputGame::handleUserInput(Steps& steps, size_t iteration)
{
	if (steps.isNextStepOnIteration(iteration)) {
		char c = steps.popStep();
		mario.keyPressed(c);
		if (tolower(c) == HAMMER) {
			if (mario.getIsWithHammer()) {
				killEnemy();
			}
		}
	}
}

bool FileInputGame::reportError(size_t iteration, Results& results, const std::string& filename, bool& unmatching_result_found, size_t& nextDeathIteration)
{
	if (results.popResult() != std::pair{ iteration, Results::dead }) {
		reportResultError("Test failed: results file doesn't match death event!", filename, iteration);
		unmatching_result_found = true;
	}
	nextDeathIteration = results.getNextDeathIteration();

	return unmatching_result_found;
}

bool FileInputGame::MissedDeathEvent(const std::string& filename, size_t iteration, bool& unmatching_result_found)
{
	reportResultError("Test failed: results file has a death event that didn't happen!", filename, iteration);
	unmatching_result_found = true;
	return unmatching_result_found;
}

void FileInputGame::finalizeGameResults(Results& results, Steps& steps, const size_t& iteration, bool& unmatching_result_found, const std::string& filename, const std::string& stepsFilename, const std::string& resultsFilename)
{
	if (!unmatching_result_found) {
		if (results.popResult() != std::pair{ iteration, Results::finished }) {
			reportResultError("Test failed: results file doesn't match finished event!", filename, iteration);
			unmatching_result_found = true;
		}
		auto lastResult = results.popResult().second;
		if (lastResult != Results::noResult && lastResult != Results::score) {
			reportResultError("Test failed: results file has additional events after finish event!", filename, iteration);
			unmatching_result_found = true;
		}
	}
	if (!unmatching_result_found) {
		// If no errors were found, print success message
		system("cls");
		std::cout << "Test passed for this file" << '\n';
		std::cout << "Press any key to continue to next screens (if any)" << std::endl;
		_getch();
	}
}

