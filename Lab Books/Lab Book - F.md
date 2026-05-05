# 50083 Lab Book
## Week 6 - Lab F
2 March 2026
### Q1. Template Grid

**Question:**

Copy your Grid class (both the Grid.h and Grid.cpp) from lab D into the Grid Project. 

In the header file Grid.h, add the following immediately above the class definition:

**template<class T>**
Replace the int for our m_grid data member to be of this T type instead:

**T m_grid[9][9];**
Add the code in the main() method with the following:

**Grid<int> grid;**
**grid.LoadGrid("Grid1.txt");**
**grid.SaveGrid("OutGrid.txt");**

Move the code from the methods of your Grid.cpp file into the methods in the header file Grid.h. Then remove Grid.cpp from your project. 

Run your code any you should have the same result as when you completed this task in Lab D.

**Solution:**

grid.h
```c++
#pragma once
#include <iostream>
#include <fstream>
using namespace std;

template<class T>
class Grid
{
public:
	Grid()
	{
	}

	~Grid()
	{
	}

	void LoadGrid(const char filename[])
	{
		ifstream inputFile(filename);
		for (int y = 0; y <= 8; y++)
		{
			for (int x = 0; x <= 8; x++)
			{
				inputFile >> m_grid[x][y];
			}
		}
		inputFile.close();
	}

	void SaveGrid(const char filename[])
	{
		ofstream outputFile(filename);
		for (int y = 0; y <= 8; y++)
		{
			for (int x = 0; x <= 8; x++)
			{
				outputFile << m_grid[x][y] << " ";
			}
			outputFile << endl;
		}
		outputFile.close();
	}

private:
	T m_grid[9][9];
};
```

Source.cpp
```c++
#include <iostream>
#include "Grid.h"
using namespace std;

int main (int, char**) {
	Grid<int> grid;
	grid.LoadGrid("Grid1.txt");
	grid.SaveGrid("OutGrid.txt");

	return 0;
}
```

**Test Input:**

N/A

**Test Output:**

N/A

**Reflection:**

This lab taught me how to create a template class in c++. It also taught me that a template class behaves in the same way as other classes however with template classes you can use it for multiple different data types throughout the program, meaning you don't have to write the same class for different data types.

### Q2. Template Grid (floats)

**Question:**

Change the code in main() so that you can store float values instead of int values, i.e. Grid<float> grid

Run your code and step through the LoadGrid() method 
Change some of the values in the Grid1.txt to floating point values

**Solution:**

Source.cpp
```c++
int main (int, char**) {
	Grid<float> grid;
	grid.LoadGrid("Grid1.txt");
	grid.SaveGrid("OutGrid.txt");

	return 0;
}
```

**Test Input:**

N/A

**Test Output:**

![alt text](Task2.png "Locals window")
![alt text](OutGrid.png "Output file")

**Reflection:**

From this task i gained an insight into what happens when the class was used for a float instead. The values were all floats in the locals window but the whole numbers were written as integers in the file and the floats were written as floats.

### Q3. Binary search

**Question:**

Create a 100 element 1D array and read the numbers from the file into the array, using the streaming operators.

Check the array within the debugger to ensure that your input code is functioning correctly.

A binary search algorithm tests a candidate value against the value stored in the middle of the array. If the candidate is smaller, the process is repeated on the lower half of the array. If the candidate is larger, the process is repeated on the upper half of the array. The process is repeated until either the middle of the sub-array contains the candidate value (the candidate is found), or the sub-array contains only a single value which is not equal to the candidate value (the candidate is not in the array).

Implement this process using a recursive function, with the following prototype

bool binarySearch(int *list, int size, int value);
Now create a second implementation, replacing the recursive function with a single while loop

Which implementation do you prefer, in terms of both readability and design intent?

**Solution:**

```c++
#include <iostream>
#include <fstream>
using namespace std;

void LoadData(int arr[])
{
	ifstream inputFile("binarysearchIn.txt");
	for (int i = 0; i < 100; i++)
	{
		inputFile >> arr[i];
	}
	inputFile.close();
}

bool binarySearch(int *list, int low, int high, int value)
{
	if (low > high)
	{
		return false;
	}
	int mid = (low + high) / 2;
	if (list[mid] == value)
	{
		return true;
	}
	else if (list[mid] < value)
	{
		return binarySearch(list, mid + 1, high, value);
	}
	else
	{
		return binarySearch(list, low, mid - 1, value);
	}
}

bool binarySearchLoop(int *list, int size, int value)
{
	int low = 0;
	int high = size - 1;
	while (low <= high)
	{
		int mid = (low + high) / 2;
		if (list[mid] == value)
		{
			return true;
		}
		else if (list[mid] < value)
		{
			low = mid + 1;
		}
		else
		{
			high = mid - 1;
		}
	}
	return false;
}

int main(int, char**) {
	int arr[100];
	LoadData(arr);
	int value = 87;
	bool recursive = binarySearch(arr, 0, 99, value);
	bool loop = binarySearchLoop(arr, 100, value);
	cout << "Recursive: " << (recursive ? "Found" : "Not Found") << endl;
	cout << "Loop: " << (loop ? "Found" : "Not Found") << endl;
	return 0;
}
```

**Test Input:**

N/A

**Test Output:**

Recursive: Found
Loop: Found

**Reflection:**

Both implementations were as easy to program as the other because i have programmed a binary search in other languages before. The loop is more readable that the recursive function because there is no stack of functions to try and remember when going through its just a variable change.
