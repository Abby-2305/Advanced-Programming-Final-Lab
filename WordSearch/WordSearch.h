#pragma once

#include <chrono>
#include <string>
#include <memory>

struct PerformanceResult
{
	uint32_t puzzleSize;
	uint32_t dictionarySize;
	std::chrono::microseconds timeToCreatePuzzle;
	std::chrono::microseconds timeToCreateDictionary;
	std::chrono::microseconds timeToSolve;
};

class WordSearch
{
	const std::string _puzzleFile;
	const std::string _dictionaryFile;

	// switched to a single contiguous buffer for the grid for better locality
	// and lower allocation overhead
	std::unique_ptr<char[]> _grid;
	uint32_t _puzzleSize = 0;

	// Dictionary kept as before
	std::unique_ptr<std::unique_ptr<char[]>[]> _dictionary;
	uint32_t _dictionarySize = 0;
	uint32_t _maxWordLength = 0;

public:
	WordSearch(const std::string& puzzleFile, const std::string& dictionaryFile);

	uint32_t createSimplePuzzle(std::chrono::microseconds& duration);
	uint32_t createAdvancedPuzzle(std::chrono::microseconds& duration);
	uint32_t createSimpleDictionary(std::chrono::microseconds& duration);
	uint32_t createAdvancedDictionary(std::chrono::microseconds& duration);

	void solvePuzzle(std::chrono::microseconds& duration);

	void outputResults(const std::string& outputFile, const PerformanceResult& data);
};

