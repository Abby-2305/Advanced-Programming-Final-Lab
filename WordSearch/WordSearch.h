#pragma once

#include <chrono>
#include <string>
#include <memory>
#include <cstdint>

// Performance measurement container
struct PerformanceResult
{
	uint32_t puzzleSize;
	uint32_t dictionarySize;
	std::chrono::microseconds timeToCreatePuzzle;
	std::chrono::microseconds timeToCreateDictionary;
	std::chrono::microseconds timeToSolve;
};

// Node used by the advanced (linked) puzzle representation.
// Eight directional links (nullptr when neighbor out-of-bounds).
struct Node
{
	char ch;
	Node* up = nullptr;
	Node* down = nullptr;
	Node* left = nullptr;
	Node* right = nullptr;
	Node* upLeft = nullptr;
	Node* upRight = nullptr;
	Node* downLeft = nullptr;
	Node* downRight = nullptr;
};

// Trie node used by the advanced dictionary (prefix tree).
// Uses 26 children for ASCII letters 'a'..'z' (case-insensitive).
struct TrieNode
{
	bool isWord = false;
	std::unique_ptr<TrieNode> children[26];
};

class WordSearch
{
	const std::string _puzzleFile;
	const std::string _dictionaryFile;

	// switched to a single contiguous buffer for the grid for better locality
	// and lower allocation overhead
	std::unique_ptr<char[]> _grid;

	// advanced puzzle representation (linked nodes)
	std::unique_ptr<Node[]> _nodeGrid;

	uint32_t _puzzleSize = 0;

	// Dictionary kept as before (simple form)
	std::unique_ptr<std::unique_ptr<char[]>[]> _dictionary;
	uint32_t _dictionarySize = 0;
	uint32_t _maxWordLength = 0;

	// advanced dictionary: root of the trie
	std::unique_ptr<TrieNode> _trieRoot;

	// result storage (no std::vector)
	std::unique_ptr<std::string[]> _dictWords;     // canonical dictionary words (one per dictionary entry)
	std::unique_ptr<char[]> _matchedFlags;         // 0/1 flags per dictionary entry
	std::unique_ptr<std::string[]> _matchedWords;  // matched words (store copy)
	std::unique_ptr<uint32_t[]> _matchX;          // starting column per match
	std::unique_ptr<uint32_t[]> _matchY;          // starting row per match
	uint32_t _matchCount = 0;
	std::unique_ptr<std::string[]> _unmatchedWords;
	uint32_t _unmatchedCount = 0;

	uint64_t _gridCellsVisited = 0;
	uint64_t _dictionaryEntriesVisited = 0;

public:
	WordSearch(const std::string& puzzleFile, const std::string& dictionaryFile);

	uint32_t createSimplePuzzle(std::chrono::microseconds& duration);
	uint32_t createAdvancedPuzzle(std::chrono::microseconds& duration);
	uint32_t createSimpleDictionary(std::chrono::microseconds& duration);
	uint32_t createAdvancedDictionary(std::chrono::microseconds& duration);

	void solvePuzzle(std::chrono::microseconds& duration);

	void outputResults(const std::string& outputFile, const PerformanceResult& data);
};

