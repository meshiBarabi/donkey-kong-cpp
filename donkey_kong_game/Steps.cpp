#include <fstream>

#include "Steps.h"

Steps Steps::loadSteps(const std::string& filename) {
	Steps steps;
	std::ifstream steps_file(filename);
	steps_file >> steps.randomSeed;
	size_t size;
	steps_file >> size;
	while (!steps_file.eof() && size-- != 0) {
		size_t iteration;
		char step;
		steps_file >> iteration >> step;
		steps.addStep(iteration, step);
	}
	steps_file.close();
	return steps;
}

// Saves the steps in the Steps object to a file
void Steps::saveSteps(const std::string& filename) const {
	std::ofstream steps_file(filename);
	steps_file << randomSeed << '\n' << steps.size();
	for (const auto& step : steps) {
		steps_file << '\n' << step.first << ' ' << step.second;
	}
	steps_file.close();
}

// Adds a new step to the steps list, avoiding duplicate iterations
void Steps::addStep(size_t iteration, char step)
{
	if (steps.empty()) {
		steps.push_back({ iteration, step });
	}
	else if (steps.back().first != iteration) {
		steps.push_back({ iteration, step });
	}
}

// Removes and returns the first step in the list
char Steps::popStep()
{
	char step = steps.front().second;
	steps.pop_front();
	return step;
}
