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
### Performance Analysis
Within the program, six different combinations were used to find the most memory efficient and time efficient solution. In the table below I put the results together for easy comparison. All the tests used the same grid and the same list of words to find for  fair comparison. Because each combination had the exact same words found and not found these statistics are not included in the table because they are the same so don’t need to be compared.
| Puzzle | Dictionary | Number of Grid Cells Visited | Time to Populate Grid (microseconds) | Time to Populate Dictionary (microseconds) | Time to solve puzzle (microseconds) | Size of the Grid Data Structure (bytes) | Size of the Dictionary Data Structure (bytes) | Total Time (microseconds) | Total bytes (microseconds) |
| ------ |----------- | ---------------------------- | ------------------------------------ | ------------------------------------------ | ----------------------------------- | --------------------------------------- | --------------------------------------------- | ------------------------- | -------------------------- |
| Simple   | Simple   | 2405 | 324 | 188 | 32 | 89   | 2108  | 544 | 2197  |
| Simple   | Advanced | 3262 | 201 | 152 | 47 | 89   | 11024 | 400 | 11113 |
| Simple   | Compact  | 3262 | 577 | 227 | 53 | 89   | 5736  | 857 | 5825  |
| Advanced | Simple   | 2405 | 128 | 150 | 31 | 5840 | 2108  | 309 | 7948  |
| Advanced | Advanced | 3262 | 144 | 363 | 36 | 5840 | 11024 | 543 | 16864 |
| Advanced | Compact  | 3262 | 228 | 236 | 30 | 5840 | 5736  | 494 | 11576 |

First we will look at the metrics for the individual metrics because the times are varied across the different combinations. The simple puzzle grid had a time range from 201 - 577 and a byte size of 89 whilst the advanced puzzle grid had a range from 128 - 228 and a byte size of 5840. This shows that the advanced puzzle hs a faster population timemaking it the most time efficient. The simple puzzle has more variance which could be because of array resizing. The simple grid also used up less memory which made the simple grid the most memory efficient.

The simple dictionary had a time range from 150 - 188 and a size of 2108. The advanced dictionary had a time range from 152 - 363 and a size of 11024. The compact dictionary had a tme range from 227 - 236 and a size of 5736. This means that in terms of time efficiency, the simple dictionary is the best one and it is unclear between the other two which is worse because the times of the compact dictionary fit inside the time range of the advanced dictionary. The simple dictionary is the most memory efficient dictionary and the advanced dictionary is the least memory efficient dictionary.

If we look at solve time for each combination, they are all really similar. The combination that produced the fastest solve time is advanced puzzle with the compact dictionary which would make this the most time efficient solution however, the program needs to be tested on a larger grid to find the most time efficient solution because of how similar the times are and the time variance that does occur as demonstrated by the grid data structures and the dictionary data structures.

The advanced grid was the most time efficient grid and the simple dictionary was the most time efficient dictionary for the provided grid and dictionary. The advanced grid and simple dictionary did produce the second fastest solution at 31 microseconds, only 1 microsecond slower than the advanced grid with the compact dictionary so this makes the advanced grid and simple dictionary the most time efficient combination. This combination is also the third most memory efficient combination so the best combination for smaller grids and dictionaries out of the six that were tested is the advanced grid and the simple dictionary.
 
For small dictionaries like the one the program is tested on, it is more efficient to select words from the dictionary and search for them in the grid as demonstrated by the simple dictionaries that demonstrate very low solution times when implemented and also less nodes visited. However, if there was a larger list of words to find, it would be a time consuming solution and it would be more time efficient to visit each letter in the grid and attempt to match sequences against the dictionary like the advanced dictionary and the compact dictionary do.

Overall from the results shown, the advanced grid and the simple dictionary is the most efficient for small grids and dictionaries however, if a larger grid and dictionary was used, the most efficient combination would be the advanced grid and the compact dictionary because the compact dictionary visits each letter in the grid, attempting to match the sequence against the dictionary which is better for larger dictionaries and it is the most stable out of the time taken to populate the dictionary. Also it did produce the fastest solution time.

### Parasoft

When parasoft was run on the final program there were o severity warnings as shown by the final parasoft report: 
![Parasoft](Parasoft.png)
