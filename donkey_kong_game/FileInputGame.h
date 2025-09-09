#pragma once
#include"Game.h"

class FileInputGame:public Game
{
public:
	char handleManuChoice() override;

    void initializeGameState(Steps& steps, Results& results, long& random_seed,
        const std::string& stepsFilename, const std::string& resultsFilename) override;

    bool handleIterationResults(size_t iteration, Results& results, const std::string& fileName,
        bool& unmatching_result_found, size_t& nextDeathIteration) override;

    void handleUserInput(Steps& steps, size_t iteration) override;

    bool reportError(size_t iteration, Results& results, const std::string& filename,
        bool& unmatching_result_found, size_t& nextDeathIteration) override;

    bool MissedDeathEvent(const std::string& filename, size_t iteration, bool& unmatching_result_found) override;

    void finalizeGameResults(Results& results, Steps& steps, const size_t& iteration, bool& unmatching_result_found,
        const std::string& filename, const std::string& stepsFilename, const std::string& resultsFilename) override;
};

