#include "HumanInputGame.h"

char HumanInputGame::handleManuChoice()
{
	char choice = _getch();
	return choice;
}

bool HumanInputGame::handleIterationResults(size_t iteration, Results& results, const std::string& fileName, bool& unmatching_result_found, size_t& nextDeathIteration)
{
	return false;
}

void HumanInputGame::handleUserInput(Steps& steps, size_t iteration)
{
	for (int i = 0; i < 5; i++) {
		Sleep(12);
		if (_kbhit() && !(mario.isMarioAtFall())) {
			char key = _getch();
			if (key == ESC) {
				pause();
				continue;
			}
			if (HAMMER == tolower(key)) {
				if (mario.getIsWithHammer()) {
					killEnemy();
					steps.addStep(iteration, key);	
				}
			}
			if (mario.keyPressed(key)) {
				steps.addStep(iteration, key);
			}
		}
	}
}

bool HumanInputGame::reportError(size_t iteration, Results& results, const std::string& filename, bool& unmatching_result_found, size_t& nextDeathIteration)
{
	results.addResult(iteration, Results::dead);
	return false;
}

bool HumanInputGame::MissedDeathEvent(const std::string& filename, size_t iteration, bool& unmatching_result_found)
{
	return false;
}

void HumanInputGame::finalizeGameResults(Results& results, Steps& steps, const size_t& iteration, bool& unmatching_result_found, const std::string& filename, const std::string& stepsFilename, const std::string& resultsFilename)
{
	results.addResult(iteration, Results::finished);
	results.addScoretoResults(score);
	steps.saveSteps(stepsFilename);
	results.saveResults(resultsFilename);
}
