#include <iostream>
#include <fstream>
#include <iterator>
#include <cstring>
#include <cctype>
#include <vector>
#include "WordSearch.h"

WordSearch::WordSearch(const std::string& puzzleFile, const std::string& dictionaryFile) :
	_puzzleFile(puzzleFile), _dictionaryFile(dictionaryFile)
{
}

uint32_t WordSearch::createSimplePuzzle(std::chrono::microseconds& duration)
{
	std::cout << "Creating simple puzzle..." << std::endl;
	uint32_t byteSize = 0;
	const auto start = std::chrono::high_resolution_clock::now();

	std::ifstream in(_puzzleFile, std::ios::binary);

	char sizeChar;
	in.get(sizeChar); // FIX: Read the first character from the file

	_puzzleSize = static_cast<uint32_t>(sizeChar - '0');
	const uint32_t total = _puzzleSize * _puzzleSize;

	// single contiguous allocation for the grid -> better locality & fewer allocations
	_grid.reset(new char[static_cast<size_t>(total)]);

	// Read remainder of file into a buffer and copy non-whitespace chars into grid.
	// This avoids per-character formatted extraction overhead.
	std::string data((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
	in.close();

	uint32_t filled = 0;
	for (size_t i = 0; i < data.size() && filled < total; ++i) {
		unsigned char ch = static_cast<unsigned char>(data[i]);
		if (!std::isspace(ch)) {
			_grid[filled++] = static_cast<char>(ch);
		}
	}

	// bytes used by the character grid itself (heap allocation)
	const uint64_t totalBytes = static_cast<uint64_t>(total) * sizeof(char);

	// include the in-object storage for the smart pointer (size of the unique_ptr member)
	const uint64_t uniquePtrBytes = sizeof(_grid);

	// Note: allocator/heap metadata overhead is platform and implementation specific and not included.
	const uint64_t totalUsedBytes = totalBytes + uniquePtrBytes;

	// keep return type consistent with existing signature (may truncate on very large puzzles)
	byteSize = static_cast<uint32_t>(totalUsedBytes);

	duration = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - start);
	return byteSize;
}

uint32_t WordSearch::createAdvancedPuzzle(std::chrono::microseconds& duration)
{
	std::cout << "Creating advanced puzzle..." << std::endl;
	uint32_t byteSize = 0;
	const auto start = std::chrono::high_resolution_clock::now();

	std::ifstream in(_puzzleFile, std::ios::binary);

	char sizeChar;
	in.get(sizeChar); // FIX: Read the first character from the file

	_puzzleSize = static_cast<uint32_t>(sizeChar - '0');
	const uint32_t total = _puzzleSize * _puzzleSize;

	// allocate contiguous array of Nodes (keeps Node locality while providing links)
	_nodeGrid.reset(new Node[static_cast<size_t>(total)]);

	// Fill node characters directly from the stream to avoid an intermediate buffer.
	uint32_t filled = 0;
	std::istreambuf_iterator<char> it(in), end;
	for (; it != end && filled < total; ++it) {
		unsigned char ch = static_cast<unsigned char>(*it);
		if (!std::isspace(ch)) {
			_nodeGrid[filled++].ch = static_cast<char>(ch);
		}
	}
	in.close();

	// set up neighbor pointers for each node
	for (uint32_t r = 0; r < _puzzleSize; ++r) {
		for (uint32_t c = 0; c < _puzzleSize; ++c) {
			const uint32_t idx = r * _puzzleSize + c;
			Node* cur = &_nodeGrid[idx];

			const bool hasUp = r > 0;
			const bool hasDown = r + 1 < _puzzleSize;
			const bool hasLeft = c > 0;
			const bool hasRight = c + 1 < _puzzleSize;

			cur->up = hasUp ? &_nodeGrid[(r - 1) * _puzzleSize + c] : nullptr;
			cur->down = hasDown ? &_nodeGrid[(r + 1) * _puzzleSize + c] : nullptr;
			cur->left = hasLeft ? &_nodeGrid[r * _puzzleSize + (c - 1)] : nullptr;
			cur->right = hasRight ? &_nodeGrid[r * _puzzleSize + (c + 1)] : nullptr;

			cur->upLeft = (hasUp && hasLeft) ? &_nodeGrid[(r - 1) * _puzzleSize + (c - 1)] : nullptr;
			cur->upRight = (hasUp && hasRight) ? &_nodeGrid[(r - 1) * _puzzleSize + (c + 1)] : nullptr;
			cur->downLeft = (hasDown && hasLeft) ? &_nodeGrid[(r + 1) * _puzzleSize + (c - 1)] : nullptr;
			cur->downRight = (hasDown && hasRight) ? &_nodeGrid[(r + 1) * _puzzleSize + (c + 1)] : nullptr;
		}
	}

	// Calculate approximate memory usage for the advanced structure:
	const uint64_t nodeBytes = static_cast<uint64_t>(total) * sizeof(Node);
	const uint64_t uniquePtrBytes = sizeof(_nodeGrid);
	const uint64_t totalUsedBytes = nodeBytes + uniquePtrBytes;

	byteSize = static_cast<uint32_t>(totalUsedBytes);

	duration = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - start);
	return byteSize;
}

uint32_t WordSearch::createSimpleDictionary(std::chrono::microseconds& duration)
{
	std::cout << "Creating simple dictionary..." << std::endl;
	uint32_t byteSize = 0;
	const auto start = std::chrono::high_resolution_clock::now();

	std::ifstream in(_dictionaryFile);

	// Estimate a good initial capacity from file size to reduce reallocations.
	const uint32_t initialCap = 64;
	uint32_t cap = initialCap;
	if (in.seekg(0, std::ios::end)) {
		std::streamoff fsize = in.tellg();
		if (fsize > 0) {
			// assume average word length ~8 (including newline); tune as needed
			uint32_t est = static_cast<uint32_t>(fsize / 8) + 1;
			if (est > cap) cap = est;
		}
		in.seekg(0, std::ios::beg);
	}

	uint32_t count = 0;
	_dictionary.reset(new std::unique_ptr<char[]>[cap]);

	std::string line;
	while (std::getline(in, line)) {
		// trim CR if present (handles Windows line endings when file opened in text mode)
		if (!line.empty() && line.back() == '\r') line.pop_back();
		const size_t len = line.size();
		if (len == 0) continue;

		// grow array only when necessary (doubling)
		if (count == cap) {
			const uint32_t newCap = cap * 2;
			auto tmp = std::unique_ptr<std::unique_ptr<char[]>[]>(new std::unique_ptr<char[]>[newCap]);
			for (uint32_t k = 0; k < count; ++k) tmp[k] = std::move(_dictionary[k]);
			_dictionary = std::move(tmp);
			cap = newCap;
		}

		// allocate exact-sized buffer for the word + null terminator
		auto buf = std::unique_ptr<char[]>(new char[len + 1]);
		std::memcpy(buf.get(), line.data(), len);
		buf[len] = '\0';

		// move into dictionary array
		_dictionary[count] = std::move(buf);

		// update stats incrementally to avoid a second pass
		byteSize += static_cast<uint32_t>(len + 1); // include null terminator
		if (len > _maxWordLength) _maxWordLength = static_cast<uint32_t>(len);

		++count;
	}

	in.close();

	_dictionarySize = count;

	const uint64_t charBytes = static_cast<uint64_t>(byteSize);
	const uint64_t pointerArrayBytes = static_cast<uint64_t>(cap) * sizeof(std::unique_ptr<char[]>);
	byteSize = charBytes + pointerArrayBytes;

	duration = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - start);
	return byteSize;
}

uint32_t WordSearch::createAdvancedDictionary(std::chrono::microseconds& duration)
{
	std::cout << "Creating advanced dictionary..." << std::endl;
	uint32_t byteSize = 0;
	const auto start = std::chrono::high_resolution_clock::now();

	std::ifstream in(_dictionaryFile);

	// ensure root exists
	_trieRoot.reset(new TrieNode());

	uint32_t wordCount = 0;
	uint64_t nodeCount = 1; // root exists
	std::string line;
	while (std::getline(in, line)) {
		// trim CR if present
		if (!line.empty() && line.back() == '\r') line.pop_back();

		// treat empty lines as skip
		if (line.empty()) continue;

		TrieNode* cur = _trieRoot.get();
		uint32_t letters = 0;

		for (size_t i = 0; i < line.size(); ++i) {
			unsigned char ch = static_cast<unsigned char>(line[i]);
			if (!std::isalpha(ch)) continue; // ignore non-letter characters
			const unsigned char lower = static_cast<unsigned char>(std::tolower(ch));
			const int idx = lower - 'a';
			if (idx < 0 || idx >= 26) continue;

			++letters;
			if (!cur->children[idx]) {
				cur->children[idx].reset(new TrieNode());
				++nodeCount;
			}
			cur = cur->children[idx].get();
		}

		if (letters == 0) continue; // no valid letters in the line

		// mark word termination if not already marked
		if (!cur->isWord) {
			cur->isWord = true;
			++wordCount;
		}

		// update max word length (letters only)
		if (letters > _maxWordLength) _maxWordLength = letters;
	}

	in.close();

	_dictionarySize = wordCount;

	// approximate memory usage: nodes + unique_ptr member for root
	const uint64_t nodeBytes = nodeCount * sizeof(TrieNode);
	const uint64_t uniquePtrBytes = sizeof(_trieRoot);
	const uint64_t totalUsedBytes = nodeBytes + uniquePtrBytes;

	byteSize = static_cast<uint32_t>(totalUsedBytes);

	duration = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - start);
	return byteSize;
}

void WordSearch::solvePuzzle(std::chrono::microseconds& duration)
{
	std::cout << "Solving puzzle..." << std::endl;
	const auto start = std::chrono::high_resolution_clock::now();

	// Add code here

	duration = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - start);
}

void WordSearch::outputResults(const std::string& outputFile, const PerformanceResult& data)
{
	std::cout << "Outputting results...\n" << std::endl;

	// Add code here
}
