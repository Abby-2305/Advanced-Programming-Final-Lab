#include <iostream>
#include <fstream>
#include <iterator>
#include <cstring>
#include <cctype>
#include <unordered_set>
#include <sstream>
#include <iomanip>
#include <algorithm>

#include "WordSearch.h"

WordSearch::WordSearch(const std::string& puzzleFile, const std::string& dictionaryFile) :
	_puzzleFile(puzzleFile), _dictionaryFile(dictionaryFile)
{
}

uint32_t WordSearch::createSimplePuzzle(std::chrono::microseconds& duration)
{
	std::cout << "Creating simple puzzle..." << std::endl;
	uint32_t byteSize;
	const auto start = std::chrono::high_resolution_clock::now();

	std::ifstream in(_puzzleFile, std::ios::binary);

	char sizeChar;
	in.get(sizeChar); 

	_puzzleSize = static_cast<uint32_t>(sizeChar - '0');
	const uint32_t total = _puzzleSize * _puzzleSize;

	_grid.reset(new char[static_cast<size_t>(total)]);

	std::string data((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
	in.close();

	uint32_t filled = 0;
	for (size_t i = 0; i < data.size() && filled < total; ++i) {
		unsigned const char ch = static_cast<unsigned char>(data[i]);
		if (!std::isspace(ch)) {
			_grid[filled++] = static_cast<char>(ch);
		}
	}

	const uint64_t totalBytes = static_cast<uint64_t>(total) * sizeof(char); 	// bytes used by the character grid 
	const uint64_t uniquePtrBytes = sizeof(_grid);
	const uint64_t totalUsedBytes = totalBytes + uniquePtrBytes;
	byteSize = static_cast<uint32_t>(totalUsedBytes);

	duration = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - start);
	return byteSize;
}

uint32_t WordSearch::createAdvancedPuzzle(std::chrono::microseconds& duration)
{
	std::cout << "Creating advanced puzzle..." << std::endl;
	uint32_t byteSize;
	const auto start = std::chrono::high_resolution_clock::now();

	std::ifstream in(_puzzleFile, std::ios::binary);

	char sizeChar;
	in.get(sizeChar);

	_puzzleSize = static_cast<uint32_t>(sizeChar - '0');
	const uint32_t total = _puzzleSize * _puzzleSize;

	_nodeGrid.reset(new Node[static_cast<size_t>(total)]);

	uint32_t filled = 0;
	std::istreambuf_iterator<char> it(in);
	const std::istreambuf_iterator<char> end;
	for (; it  != end && filled < total; ++it) {
		unsigned const char ch = static_cast<unsigned char>(*it);
		if (!std::isspace(ch)) {
			_nodeGrid[filled++].ch = static_cast<char>(ch);
		}
	}
	in.close();

	// set up neighbor pointers for each node
	for (uint32_t r = 0; r < _puzzleSize; ++r) {
		for (uint32_t c = 0; c < _puzzleSize; ++c) {
			const uint32_t idx = r * _puzzleSize + c;
			Node* const cur = &_nodeGrid[idx];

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

	// Calculate byte size for data structure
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

	const uint32_t initialCap = 64;
	uint32_t cap = initialCap;
	if (in.seekg(0, std::ios::end)) {
		const std::streamoff fsize = in.tellg();
		if (fsize > 0) {
			const uint32_t est = static_cast<uint32_t>(fsize / 8) + 1;
			if (est > cap) cap = est;
		}
		in.seekg(0, std::ios::beg);
	}

	uint32_t count = 0;
	_dictionary.reset(new std::unique_ptr<char[]>[cap]);

	_dictWords.reset(new std::string[cap]);

	std::string line;
	while (std::getline(in, line)) {
		if (!line.empty() && line.back() == '\r') line.pop_back();
		const size_t len = line.size();
		if (len == 0) continue;

		std::string clean = line;
		std::transform(clean.begin(), clean.end(), clean.begin(),
			[](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });

		// grow array only when necessary
		if (count == cap) {
			const uint32_t newCap = cap * 2;
			auto tmp = std::unique_ptr<std::unique_ptr<char[]>[]>(new std::unique_ptr<char[]>[newCap]);
			for (uint32_t k = 0; k < count; ++k) tmp[k] = std::move(_dictionary[k]);
			_dictionary = std::move(tmp);

			auto tmpWords = std::unique_ptr<std::string[]>(new std::string[newCap]);
			for (uint32_t k = 0; k < count; ++k) tmpWords[k] = std::move(_dictWords[k]);
			_dictWords = std::move(tmpWords);

			cap = newCap;
		}

		auto buf = std::unique_ptr<char[]>(new char[len + 1]);
		std::memcpy(buf.get(), clean.data(), len);
		buf[len] = '\0';

		_dictionary[count] = std::move(buf);
		_dictWords[count] = std::move(clean);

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
	uint32_t byteSize;
	const auto start = std::chrono::high_resolution_clock::now();

	std::ifstream in(_dictionaryFile);

	// ensure root exists
	_trieRoot.reset(new TrieNode());


	uint32_t cap = 64;
	_dictWords.reset(new std::string[cap]);
	uint32_t countWords = 0;

	uint32_t wordCount = 0;
	uint64_t nodeCount = 1; // root exists
	std::string line;
	while (std::getline(in, line)) {
		if (!line.empty() && line.back() == '\r') line.pop_back();

		// treat empty lines as skip
		if (line.empty()) continue;

		TrieNode* cur = _trieRoot.get();
		uint32_t letters = 0;
		std::string cleanWord;
		cleanWord.reserve(line.size());

		for (size_t i = 0; i < line.size(); ++i) {
			unsigned const char ch = static_cast<unsigned char>(line[i]);
			if (!std::isalpha(ch)) continue; 
			const unsigned char lower = static_cast<unsigned char>(std::tolower(ch));
			const int idx = lower - 'a';
			if (idx < 0 || idx >= 26) continue;

			cleanWord.push_back(static_cast<char>(lower));
			++letters;
			if (!cur->children[idx]) {
				cur->children[idx].reset(new TrieNode());
				++nodeCount;
			}
			cur = cur->children[idx].get();
		}

		if (letters == 0) continue; 

		if (!cur->isWord) {
			cur->isWord = true;
			++wordCount;
		}

		// record canonical word (grow array if necessary)
		if (countWords == cap) {
			const uint32_t newCap = cap * 2;
			auto tmpWords = std::unique_ptr<std::string[]>(new std::string[newCap]);
			for (uint32_t k = 0; k < countWords; ++k) tmpWords[k] = std::move(_dictWords[k]);
			_dictWords = std::move(tmpWords);
			cap = newCap;
		}
		_dictWords[countWords++] = std::move(cleanWord);

		// update max word length (letters only)
		if (letters > _maxWordLength) _maxWordLength = letters;
	}

	in.close();

	_dictionarySize = wordCount;

	// shrink _dictWords if necessary to dictionarySize
	if (countWords != 0 && countWords != cap) {
		auto trimmed = std::unique_ptr<std::string[]>(new std::string[countWords]);
		for (uint32_t k = 0; k < countWords; ++k) trimmed[k] = std::move(_dictWords[k]);
		_dictWords = std::move(trimmed);
	}

	// calculate byte size for trie
	const uint64_t nodeBytes = nodeCount * sizeof(TrieNode);
	const uint64_t uniquePtrBytes = sizeof(_trieRoot);
	const uint64_t totalUsedBytes = nodeBytes + uniquePtrBytes;

	byteSize = static_cast<uint32_t>(totalUsedBytes);

	duration = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - start);
	return byteSize;
}

uint32_t WordSearch::createCompactDictionary(std::chrono::microseconds& duration)
{
	std::cout << "Creating compact dictionary..." << std::endl;
	uint32_t byteSize = 0;
	const auto start = std::chrono::high_resolution_clock::now();

	std::ifstream in(_dictionaryFile);
	if (!in) {
		duration = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - start);
		return 0;
	}

	// prepare storage
	_compactTrie.clear();
	_compactTrie.reserve(1024); // reasonable starting reserve to reduce growth overhead
	_compactTrie.emplace_back(); // root node at index 0

	uint32_t cap = 64;
	_dictWords.reset(new std::string[cap]);
	uint32_t countWords = 0;

	uint32_t wordCount = 0;
	uint64_t nodeCount = 1; // root exists

	std::string line;
	while (std::getline(in, line)) {
		if (!line.empty() && line.back() == '\r') line.pop_back();
		if (line.empty()) continue;

		int32_t curIndex = 0;
		uint32_t letters = 0;
		std::string cleanWord;
		cleanWord.reserve(line.size());

		for (size_t i = 0; i < line.size(); ++i) {
			unsigned const char ch = static_cast<unsigned char>(line[i]);
			if (!std::isalpha(ch)) continue;
			const unsigned char lower = static_cast<unsigned char>(std::tolower(ch));
			const int idx = lower - 'a';
			if (idx < 0 || idx >= 26) continue;

			cleanWord.push_back(static_cast<char>(lower));
			++letters;

			int32_t next = _compactTrie[curIndex].children[idx];
			if (next == -1) {
				// create new node
				next = static_cast<int32_t>(_compactTrie.size());
				_compactTrie.emplace_back();
				_compactTrie[curIndex].children[idx] = next;
				++nodeCount;
			}
			curIndex = next;
		}

		if (letters == 0) continue;

		// If this is the first time this node marks a word, mark and record its dictionary index
		if (!_compactTrie[curIndex].isWord) {
			_compactTrie[curIndex].isWord = true;
			_compactTrie[curIndex].wordIndex = static_cast<int32_t>(wordCount); // tentative index (may change if we trim)
			++wordCount;
		}

		// record canonical word (grow array if necessary)
		if (countWords == cap) {
			const uint32_t newCap = cap * 2;
			auto tmpWords = std::unique_ptr<std::string[]>(new std::string[newCap]);
			for (uint32_t k = 0; k < countWords; ++k) tmpWords[k] = std::move(_dictWords[k]);
			_dictWords = std::move(tmpWords);
			cap = newCap;
		}
		_dictWords[countWords++] = std::move(cleanWord);

		// update max word length (letters only)
		if (letters > _maxWordLength) _maxWordLength = letters;
	}

	in.close();

	_dictionarySize = wordCount;

	// shrink _dictWords if necessary to dictionarySize
	if (countWords != 0 && countWords != cap) {
		auto trimmed = std::unique_ptr<std::string[]>(new std::string[countWords]);
		for (uint32_t k = 0; k < countWords; ++k) trimmed[k] = std::move(_dictWords[k]);
		_dictWords = std::move(trimmed);
	}

	// The nodes in the compact trie already have wordIndex values assigned in insertion order.
	// If there were any duplicate words that caused the same node to be marked multiple times,
	// the first marking wins; the canonical list contains the words in insertion order.

	// calculate byte size for compact trie
	const uint64_t nodeBytes = static_cast<uint64_t>(_compactTrie.size()) * sizeof(CompactTrieNode);
	const uint64_t vectorObjectBytes = sizeof(_compactTrie);
	const uint64_t totalUsedBytes = nodeBytes + vectorObjectBytes;
	byteSize = static_cast<uint32_t>(totalUsedBytes);

	duration = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - start);
	return byteSize;
}

void WordSearch::solvePuzzle(std::chrono::microseconds& duration)
{
	std::cout << "Solving puzzle..." << std::endl;
	const auto start = std::chrono::high_resolution_clock::now();

	// reset counters & result storage
	_gridCellsVisited = 0;
	_dictionaryEntriesVisited = 0;
	_matchCount = 0;
	_unmatchedCount = 0;
	_matchedFlags.reset();
	_matchedWords.reset();
	_matchX.reset();
	_matchY.reset();
	_unmatchedWords.reset();

	if (_puzzleSize == 0) {
		duration = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - start);
		return;
	}

	// directions
	const int dirs[8][2] = {
		{-1, 0}, {1, 0}, {0, -1}, {0, 1},
		{-1, -1}, {-1, 1}, {1, -1}, {1, 1}
	};

	// prepare matched flags sized to dictionary entries (if available)
	if ((_dictionary || _compactTrie.size() > 0 || _trieRoot) && _dictionarySize > 0) {
		_matchedFlags.reset(new char[_dictionarySize]);
		for (uint32_t i = 0; i < _dictionarySize; ++i) _matchedFlags[i] = 0;
		_matchedWords.reset(new std::string[_dictionarySize]);
		_matchX.reset(new uint32_t[_dictionarySize]);
		_matchY.reset(new uint32_t[_dictionarySize]);
		_dictionaryEntriesVisited = _dictionarySize;
	}

	// Helper: normalize a character to lowercase safely
	auto norm = [](char ch) -> char { return static_cast<char>(std::tolower(static_cast<unsigned char>(ch))); };

	// Helper: advance for Node* in a given direction
	auto advanceNode = [&](Node* cur, int dir) -> Node* {
		if (!cur) return nullptr;
		switch (dir) {
		case 0: return cur->up;
		case 1: return cur->down;
		case 2: return cur->left;
		case 3: return cur->right;
		case 4: return cur->upLeft;
		case 5: return cur->upRight;
		case 6: return cur->downLeft;
		case 7: return cur->downRight;
		default: return nullptr;
		}
	};

	// If compact trie present + simple grid (fastest path)
	if (!_compactTrie.empty() && _compactTrie.size() > 0 && _grid) {
		for (uint32_t r = 0; r < _puzzleSize; ++r) {
			for (uint32_t c = 0; c < _puzzleSize; ++c) {
				for (int d = 0; d < 8; ++d) {
					int rr = static_cast<int>(r);
					int cc = static_cast<int>(c);
					int32_t cur = 0; // root index
					std::string accum;
					for (uint32_t step = 0; step < _maxWordLength; ++step) {
						if (rr < 0 || rr >= static_cast<int>(_puzzleSize) || cc < 0 || cc >= static_cast<int>(_puzzleSize)) break;
						++_gridCellsVisited;
						char const ch = norm(_grid[rr * _puzzleSize + cc]);
						if (ch < 'a' || ch > 'z') break;
						int const idx = ch - 'a';
						int32_t next = _compactTrie[cur].children[idx];
						if (next == -1) break;
						cur = next;
						accum.push_back(ch);
						if (_compactTrie[cur].isWord) {
							int32_t widx = _compactTrie[cur].wordIndex;
							if (widx >= 0 && static_cast<uint32_t>(widx) < _dictionarySize && !_matchedFlags[widx]) {
								_matchedFlags[widx] = 1;
								_matchedWords[_matchCount] = _dictWords ? _dictWords[widx] : accum;
								_matchX[_matchCount] = c;
								_matchY[_matchCount] = r;
								++_matchCount;
							} else if (widx < 0) {
								// fallback: append found word (no canonical index)
								_matchedWords[_matchCount] = accum;
								_matchX[_matchCount] = c;
								_matchY[_matchCount] = r;
								++_matchCount;
							}
						}
						rr += dirs[d][0];
						cc += dirs[d][1];
					}
				}
			}
		}
		_dictionaryEntriesVisited = _dictionarySize;
	}

	// If compact trie present + node grid
	if (!_compactTrie.empty() && _compactTrie.size() > 0 && _nodeGrid) {
		for (uint32_t r = 0; r < _puzzleSize; ++r) {
			for (uint32_t c = 0; c < _puzzleSize; ++c) {
				Node* const start = &_nodeGrid[r * _puzzleSize + c];
				for (int d = 0; d < 8; ++d) {
					Node* curNode = start;
					int32_t curTrie = 0;
					std::string accum;
					for (uint32_t step = 0; step < _maxWordLength && curNode; ++step) {
						++_gridCellsVisited;
						char const ch = norm(curNode->ch);
						if (ch < 'a' || ch > 'z') break;
						int const idx = ch - 'a';
						int32_t next = _compactTrie[curTrie].children[idx];
						if (next == -1) break;
						curTrie = next;
						accum.push_back(ch);
						if (_compactTrie[curTrie].isWord) {
							int32_t widx = _compactTrie[curTrie].wordIndex;
							if (widx >= 0 && static_cast<uint32_t>(widx) < _dictionarySize && !_matchedFlags[widx]) {
								_matchedFlags[widx] = 1;
								_matchedWords[_matchCount] = _dictWords ? _dictWords[widx] : accum;
								_matchX[_matchCount] = c;
								_matchY[_matchCount] = r;
								++_matchCount;
							} else if (widx < 0) {
								_matchedWords[_matchCount] = accum;
								_matchX[_matchCount] = c;
								_matchY[_matchCount] = r;
								++_matchCount;
							}
						}
						curNode = advanceNode(curNode, d);
					}
				}
			}
		}
		_dictionaryEntriesVisited = _dictionarySize;
	}

	// existing dictionary/trie handling continues unchanged (kept for backward compatibility)
	// If simple dictionary present: iterate dictionary entries and search for each.
	if (_dictionary && _dictionarySize > 0 && _grid) {
		for (uint32_t w = 0; w < _dictionarySize; ++w) {
			const char* const wd = _dictionary[w].get();
			if (!wd || wd[0] == '\0') continue;
			const std::string word(wd);
			const size_t len = word.size();
			if (len == 0) continue;

			bool wordFound = false;

			for (uint32_t r = 0; r < _puzzleSize && !wordFound; ++r) {
				for (uint32_t c = 0; c < _puzzleSize && !wordFound; ++c) {
					for (int d = 0; d < 8 && !wordFound; ++d) {
						int rr = static_cast<int>(r);
						int cc = static_cast<int>(c);
						size_t k = 0;
						for (; k < len; ++k) {
							if (rr < 0 || rr >= static_cast<int>(_puzzleSize) || cc < 0 || cc >= static_cast<int>(_puzzleSize)) break;
							++_gridCellsVisited;
							const char gridCh = norm(_grid[rr * _puzzleSize + cc]);
							const char targetCh = norm(word[k]);
							if (gridCh != targetCh) break;
							rr += dirs[d][0];
							cc += dirs[d][1];
						}
						if (k == len) {
							if (!_matchedFlags[w]) {
								_matchedFlags[w] = 1;
								_matchedWords[_matchCount] = _dictWords ? _dictWords[w] : word;
								_matchX[_matchCount] = c;
								_matchY[_matchCount] = r;
								++_matchCount;
							}
							wordFound = true;
						}
					}
				}
			}
		}
	}

	// If simple dictionary + node grid
	if (_dictionary && _dictionarySize > 0 && _nodeGrid) {
		for (uint32_t w = 0; w < _dictionarySize; ++w) {
			const char* const wd = _dictionary[w].get();
			if (!wd || wd[0] == '\0') continue;
			const std::string word(wd);
			const size_t len = word.size();
			if (len == 0) continue;

			bool wordFound = false;

			for (uint32_t r = 0; r < _puzzleSize && !wordFound; ++r) {
				for (uint32_t c = 0; c < _puzzleSize && !wordFound; ++c) {
					Node* const start = &_nodeGrid[r * _puzzleSize + c];
					for (int d = 0; d < 8 && !wordFound; ++d) {
						Node* cur = start;
						size_t k = 0;
						for (; k < len && cur; ++k) {
							++_gridCellsVisited;
							if (norm(cur->ch) != norm(word[k])) break;
							cur = advanceNode(cur, d);
						}
						if (k == len) {
							if (!_matchedFlags[w]) {
								_matchedFlags[w] = 1;
								_matchedWords[_matchCount] = _dictWords ? _dictWords[w] : word;
								_matchX[_matchCount] = c;
								_matchY[_matchCount] = r;
								++_matchCount;
							}
							wordFound = true;
						}
					}
				}
			}
		}
	}

	// If trie present + simple grid
	if (_trieRoot && _grid) {
		for (uint32_t r = 0; r < _puzzleSize; ++r) {
			for (uint32_t c = 0; c < _puzzleSize; ++c) {
				for (int d = 0; d < 8; ++d) {
					int rr = static_cast<int>(r);
					int cc = static_cast<int>(c);
					TrieNode* cur = _trieRoot.get();
					std::string accum;
					for (uint32_t step = 0; step < _maxWordLength; ++step) {
						if (rr < 0 || rr >= static_cast<int>(_puzzleSize) || cc < 0 || cc >= static_cast<int>(_puzzleSize)) break;
						++_gridCellsVisited;
						char const ch = norm(_grid[rr * _puzzleSize + cc]);
						if (ch < 'a' || ch > 'z') break;
						int const idx = ch - 'a';
						if (!cur->children[idx]) break;
						cur = cur->children[idx].get();
						accum.push_back(ch);
						if (cur->isWord) {
							// find index in _dictWords to mark matchedFlags (linear search, since no vectors allowed)
							if (_dictWords) {
								for (uint32_t i = 0; i < _dictionarySize; ++i) {
									if (!_matchedFlags[i] && _dictWords[i] == accum) {
										_matchedFlags[i] = 1;
										_matchedWords[_matchCount] = accum;
										_matchX[_matchCount] = c;
										_matchY[_matchCount] = r;
										++_matchCount;
										break;
									}
								}
							} else {
								// if no canonical list, store the found word without marking unmatched bookkeeping
								_matchedWords[_matchCount] = accum;
								_matchX[_matchCount] = c;
								_matchY[_matchCount] = r;
								++_matchCount;
							}
						}
						rr += dirs[d][0];
						cc += dirs[d][1];
					}
				}
			}
		}
		_dictionaryEntriesVisited = _dictionarySize;
	}

	// If trie present + node grid
	if (_trieRoot && _nodeGrid) {
		for (uint32_t r = 0; r < _puzzleSize; ++r) {
			for (uint32_t c = 0; c < _puzzleSize; ++c) {
				Node* const start = &_nodeGrid[r * _puzzleSize + c];
				for (int d = 0; d < 8; ++d) {
					Node* curNode = start;
					TrieNode* curTrie = _trieRoot.get();
					std::string accum;
					for (uint32_t step = 0; step < _maxWordLength && curNode; ++step) {
						++_gridCellsVisited;
						char const ch = norm(curNode->ch);
						if (ch < 'a' || ch > 'z') break;
						int const idx = ch - 'a';
						if (!curTrie->children[idx]) break;
						curTrie = curTrie->children[idx].get();
						accum.push_back(ch);
						if (curTrie->isWord) {
							bool isNewMatch = true;
							if (_dictWords) {
								isNewMatch = false;
								for (uint32_t i = 0; i < _dictionarySize; ++i) {
									if (!_matchedFlags[i] && _dictWords[i] == accum) {
										_matchedFlags[i] = 1;
										isNewMatch = true;
										break;
									}
								}
							}

							if (isNewMatch) {
								_matchedWords[_matchCount] = accum;
								_matchX[_matchCount] = c;
								_matchY[_matchCount] = r;
								++_matchCount;
							}
						}
						curNode = advanceNode(curNode, d);
					}
				}
			}
		}
		_dictionaryEntriesVisited = _dictionarySize;
	}

	// build unmatchedWords array from matchedFlags and _dictWords if available
	if (_dictWords && _dictionarySize > 0) {
		_unmatchedWords.reset(new std::string[_dictionarySize]);
		for (uint32_t i = 0; i < _dictionarySize; ++i) {
			if (!_matchedFlags[i]) {
				_unmatchedWords[_unmatchedCount++] = _dictWords[i];
			}
		}
	}

	// done
	duration = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - start);
}

void WordSearch::outputResults(const std::string& outputFile, const PerformanceResult& data)
{
	std::cout << "Outputting results...\n" << std::endl;

	std::ofstream out(outputFile);
	if (!out) {
		std::cerr << "Failed to open output file: " << outputFile << std::endl;
		return;
	}

	// Number of words matched: n
	out << "Number of words matched: " << _matchCount << "\n";
	out << "\n";

	// Words matched in grid:
	out << "Words matched in grid:\n";
	for (uint32_t i = 0; i < _matchCount; ++i) {
		std::string w = _matchedWords[i];
		std::transform(w.begin(), w.end(), w.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
		out << _matchX[i] << " " << _matchY[i] << " " << w << "\n";
	}
	out << "\n";

	// Words unmatched in grid:
	out << "Words unmatched in grid:\n";
	for (uint32_t i = 0; i < _unmatchedCount; ++i) {
		std::string w = _unmatchedWords[i];
		std::transform(w.begin(), w.end(), w.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
		out << w << "\n";
	}
	out << "\n";

	// Number of grid cells visited: n
	out << "Number of grid cells visited: " << _gridCellsVisited << "\n";
	out << "\n";

	// Number of dictionary entries visited: n
	out << "Number of dictionary entries visited: " << _dictionaryEntriesVisited << "\n";
	out << "\n";

	// Times in seconds (floating point)
	auto toSeconds = [](const std::chrono::microseconds& u) -> double {
		return static_cast<double>(u.count()) / 1e6;
	};

	out << "Time to populate grid: " << std::fixed << std::setprecision(6) << toSeconds(data.timeToCreatePuzzle) << "\n";
	out << "\n";
	out << "Time to populate dictionary: " << std::fixed << std::setprecision(6) << toSeconds(data.timeToCreateDictionary) << "\n";
	out << "\n";
	out << "Time to solve puzzle: " << std::fixed << std::setprecision(6) << toSeconds(data.timeToSolve) << "\n";
	out << "\n";

	// Size of structures (bytes). Main stores returned sizes in PerformanceResult
	out << "Size of the grid data structure: " << data.puzzleSize << "\n";
	out << "\n";
	out << "Size of the dictionary data structure: " << data.dictionarySize << "\n";

	out.close();
}
