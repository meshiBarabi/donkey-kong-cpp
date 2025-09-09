#pragma once

#include <list>

class Results {
public:
	enum ResultValue { dead, finished, noResult, score };
private:
	std::list<std::pair<size_t, ResultValue>> results; // pair: iteration, result
public:
	static Results loadResults(const std::string& filename);
	void saveResults(const std::string& filename) const;
	void addScoretoResults(int score){ results.push_back({ (size_t)score, Results::score }); }
	void addResult(size_t iteration, ResultValue result) {
		results.push_back({ iteration, result });
	}
	std::pair<size_t, ResultValue> popResult();

	bool isFinishedBy(size_t iteration) const {
		return results.empty() || results.back().first <= iteration;
	}
	size_t getNextDeathIteration() const;
};
