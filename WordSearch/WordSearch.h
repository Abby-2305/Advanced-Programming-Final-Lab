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

// Node for advanced puzzle that contains eight pointers one for each neighbour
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

	Node() = default;

	// Prevent copying
	Node(const Node&) = delete;
	Node& operator=(const Node&) = delete;
};

// Trie node for advanced dictionary
struct TrieNode
{
	bool isWord = false;
	std::unique_ptr<TrieNode> children[26];
};

class WordSearch final
{
	// file names
	const std::string _puzzleFile;
	const std::string _dictionaryFile;
	// simple and advanced grids
	std::unique_ptr<char[]> _grid;
	std::unique_ptr<Node[]> _nodeGrid;

	uint32_t _puzzleSize = 0;

	// Dictionary data structures
	std::unique_ptr<std::unique_ptr<char[]>[]> _dictionary;
	std::unique_ptr<TrieNode> _trieRoot;

	uint32_t _dictionarySize = 0;
	uint32_t _maxWordLength = 0;

	// result storage for output file
	std::unique_ptr<std::string[]> _dictWords;     
	std::unique_ptr<char[]> _matchedFlags;         
	std::unique_ptr<std::string[]> _matchedWords;  
	std::unique_ptr<uint32_t[]> _matchX;          
	std::unique_ptr<uint32_t[]> _matchY;        
	uint32_t _matchCount = 0;
	std::unique_ptr<std::string[]> _unmatchedWords;
	uint32_t _unmatchedCount = 0;

	uint64_t _gridCellsVisited = 0;
	uint64_t _dictionaryEntriesVisited = 0;

public:
	WordSearch(const std::string& puzzleFile, const std::string& dictionaryFile);

	WordSearch(const WordSearch&) = delete;
	WordSearch& operator=(const WordSearch&) = delete;

	WordSearch(WordSearch&&) = default;
	WordSearch& operator=(WordSearch&&) = default;

	uint32_t createSimplePuzzle(std::chrono::microseconds& duration);
	uint32_t createAdvancedPuzzle(std::chrono::microseconds& duration);
	uint32_t createSimpleDictionary(std::chrono::microseconds& duration);
	uint32_t createAdvancedDictionary(std::chrono::microseconds& duration);

	void solvePuzzle(std::chrono::microseconds& duration);

	void outputResults(const std::string& outputFile, const PerformanceResult& data);
};

