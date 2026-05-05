# 50083 Lab Book
## Lab I
### Design
For the puzzle implementation, two different data structures were used. For the simple puzzle, an array of characters was used to store the grid. This stored the characters as contiguous data which means no pointers were used, which keeps the memory size low at a size of N * N where n is the number of rows / columns for the grid . The grid is stored in a row-major order and is accessed through row * size + column making a 1d array act as a 2d array. This structure makes it simple to access any cell including any neighbouring cells. For the advanced puzzle, an array of nodes was used to store the grid. Each node contains a character and eight pointers that point to each of the neighbouring nodes. First the characters are read from the file and stored as the node characters and then when all the characters have been read a second pass is done to define the neighbours of each node. This structure allows for direct pointer-based traversal from one cell to another without recalculating indices.

For the dictionary implementation, three different data structures were used. For the simple dictionary, an array of strings was used to store the words that are to be found in the puzzle. These words were stored as lowercase. The array grows by doubling the capacity if the array is too small. This data structure causes each word to be searched for separately in the grid which makes implementation simpler. For the advanced dictionary, a tree was used that has up to 26 children - one for each letter of the alphabet - and a flag is used to determine if a node is the end of a word. Words are put in the tree character by character creating new nodes if needed. This structure allows for efficient prefix based searching because the dictionary and the puzzle are being traversed at the same time. The compact dictionary still makes use of the trie node but each node stores 26 integer indices instead of pointers. The integer will be -1 if there isn’t a child for that letter. Each node also contains a word index for the recording of words that have been matched and these map to the words in the dictionary array.

The design for the classes is shown in this UML diagram
```mermaid
classDiagram
    class WordSearch {
        -string _puzzleFile
        -string _dictionaryFile
        -unique_ptr~char[]~ _grid
        -unique_ptr~Node[]~ _nodeGrid
        -uint32_t _puzzleSize
        -unique_ptr~TrieNode~ _trieRoot
        -vector~CompactTrieNode~ _compactTrie
        -unique_ptr~string[]~ _dictWords
        -uint32_t _dictionarySize
        -uint32_t _maxWordLength
        -unique_ptr~char[]~ _matchedFlags
        -unique_ptr~string[]~ _matchedWords
        -unique_ptr~uint32_t[]~ _matchX
        -unique_ptr~uint32_t[]~ _matchY
        -uint32_t _matchCount
        -unique_ptr~string[]~ _unmatchedWords
        -uint32_t _unmatchedCount
        -uint64_t _gridCellsVisited
        -uint64_t _dictionaryEntriesVisited
        +WordSearch(puzzleFile, dictionaryFile)
        +createSimplePuzzle(duration) uint32_t
        +createAdvancedPuzzle(duration) uint32_t
        +createSimpleDictionary(duration) uint32_t
        +createAdvancedDictionary(duration) uint32_t
        +createCompactDictionary(duration) uint32_t
        +solvePuzzle(duration) void
        +outputResults(outputFile, data) void
    }

    class Node {
        <<struct>>
        +char ch
        +Node* up
        +Node* down
        +Node* left
        +Node* right
        +Node* upLeft
        +Node* upRight
        +Node* downLeft
        +Node* downRight
    }

    class TrieNode {
        <<struct>>
        +bool isWord
        +unique_ptr~TrieNode~ children[26]
    }

    class CompactTrieNode {
        <<struct>>
        +int32_t children[26]
        +bool isWord
        +int32_t wordIndex
    }

    class PerformanceResult {
        <<struct>>
        +uint32_t puzzleSize
        +uint32_t dictionarySize
        +chrono::microseconds timeToCreatePuzzle
        +chrono::microseconds timeToCreateDictionary
        +chrono::microseconds timeToSolve
    }

    WordSearch --> Node : Used by advanced puzzle
    WordSearch --> TrieNode : Used by advanced dictionary
    WordSearch --> CompactTrieNode : Used by compact dictionary
    WordSearch ..> PerformanceResult : File outputs
```

One of the advantages of this design is that any of the puzzle grids can be used with any of the dictionaries. This allows comparisons to be made to find the most memory and time efficient way of solving the wordsearch. All the structures also have a range of complexity making it more flexible for finding the best approach. The creation of helper functions also makes use of code reuse to avoid duplicate code in the creation of dictionaries.  Dictionaries also have code that resizes them if they are too small which means tat these dictionaries will work with large lists of words that need to be found. 

One of the weaknesses for the design is that in the method required for solving the puzzle, there is a large list of if-statements which makes the program difficult to read due to the large number of code lines there are. Each puzzle and dictionary combination has its own if statement which leads to repetition. There are also no validation checks for the reading from the file. The program assumes that the first line of a puzzle file is the size of the grid and that it matches the size of the grid too. This means that if someone was to put an incorrect size the program would break. The more advanced data structures also use more memory due to the large number of pointers that is used for each data structure.

If i was to improve the design i would add validation checks to all files that are being read from to ensure it matches the expected layout. I would also use vector instead of arrays for automatic memory management instead of manual memory allocation.Another improvement i would make is improving how the puzzle is solved by using a traversal template to avoid the long list of if statements making any future changes easier to implement and also making the program easier to read.