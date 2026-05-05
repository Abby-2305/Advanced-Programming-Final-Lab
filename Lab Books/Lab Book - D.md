# 50083 Lab Book
## Week 4 - Lab D
18 Feb 2026
### Q1. Linker Errors
**Question:**

Locate the Solution Explorer within Visual Studio and select the Grid project.  You will find this to be an empty Project except for a text file called Grid1.txt.

Right-click on the Project Name (Grid) then select `Add -> Class...` from the menu.  Enter `Grid` as the Class Name and click Finish.  You should now have files `Grid.cpp` and `Grid.h` in your project.

Enter the following code into `Grid.h`.

```c++
#pragma once

class Grid
{
public:
   Grid();
   ~Grid();

   void LoadGrid(const char filename[]);
   void SaveGrid(const char filename[]);

private:
   int m_grid[9][9];
};
```

Open the `Grid1.txt` file.

Right-click on the Project Name (Grid) then select `Add -> New Item...` from the menu.
Select `C++ File (.cpp)` and enter `Main.cpp` as the Name and click Finish.
You should now have the file `Main.cpp` in your Project.  

Enter the following code in to Main.cpp.

```c++
#include <iostream>
#include "Grid.h"
using namespace std;

int main(int argn, char *argv[])
{
   Grid grid;
// grid.LoadGrid("Grid1.txt");
// grid.SaveGrid("OutGrid.txt");

   system("pause");
}
```

Try to compile your code - you should get a **Linker Error**

Add the following code to your `Grid.cpp` file.

```c++
Grid::Grid()
{
}

Grid::~Grid()
{
}
```

**Solution:**

Main.cpp

```c++
#include <iostream>
#include "Grid.h"
using namespace std;

int main(int argn, char* argv[])
{
	Grid grid;
	// grid.LoadGrid("Grid1.txt");
	// grid.SaveGrid("OutGrid.txt");

	system("pause");
}
```

Grid.h

```c++
#pragma once
class Grid
{
public:
	Grid();
	~Grid();

	void LoadGrid(const char filename[]);
	void SaveGrid(const char filename[]);

private:
	int m_grid[9][9];
};
```

Grid.cpp

```c++
#include "Grid.h"
Grid::Grid()
{
}

Grid::~Grid()
{
}
```

**Test Input:**

N/A

**Test Output:**

N/A

**Reflection:**

For this task i learnt that when creating a class in c++, two different files are created. A .h file is created and this file defines any methods and attributes that the class uses. A .cpp file is created and this is the implementation file which means that this is where you implement what the methods in the class do.

### Q2. Reading into Grid Class
**Question:**

Open Main.cpp. Remove the comments ( // ) in the LoadGrid() method line of code
Try to compile your code - you should get a Linker Error

Implement the Grid::LoadGrid(const char filename[]) method in Grid.cpp. This method should follow the following pseudo code.

You will need to include the fstream library in your Grid.cpp file.

After you have implemented this, step through this method to make sure that it correctly reads and stores the values of the grid file into m_grid

**Solution:**

```c++
#include "Grid.h"
#include <fstream>
using namespace std;

Grid::Grid()
{
}

Grid::~Grid()
{
}

void Grid::LoadGrid(const char filename[])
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
```

**Test Input:**

N/A

**Test Output:**

N/A

**Reflection:**

For this task, to implement the LoadGrid() function, I included the fstream library so that i could use the ifstream class to allow me to read the grid from the file. i then used nested loops to looop through every item in the grid and then saved it in the correct array position in m_grid. After it was all copied over, I closed the file.
From this task i learnt that you need to also include the standard namespace for the ifstream class to work when i encountered an error before including it.

### Q3. Saving the Grid
**Question:**

Implement the SaveGrid(const char filename[]) method. This method will save the values of m_grid in a similar format to that of the Grid1.txt file. Please use another name for the output file so that your Grid1.txt file is not overwritten.

**Solution:**

```c++
void Grid::SaveGrid(const char filename[])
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
```

**Test Input:**

N/A

**Test Output:**

N/A

**Reflection:**

For this task, i used the ofstream class to create the output file and write to it. I then used nested loops to iterate through the m_grid and write it to the output file with a space after each character so it is in the same format as the input file. After the output file was written to completely i closed it. To verify that the Output file was written to correctly I opened the input file and the output file and had them next to each other to verify that they were the same.

### Q4. Pointers - Basics
**Question:**

Open the project "Pointers"

Located the following code in source.cpp file

Compile and run the program.

Add a line of code, at the position indicated by the comment, to assign the value of 100 to a, by using only the pointer p.

Run the code to check the output.

Now set a breakpoint at the line int a = 10;
Run the code to the breakpoint, then single-step through the code whilst looking at the variables in the Local window.

Open a Memory window. Copy the value of p into the address field of the Memory window and confirm that you are looking at variable a in memory.

**Solution:**

```c++
void functionA() {
	int a = 10;
	int b = 20;
	int *p = &a;

	cout << "a= " << a << endl;
	cout << "b= " << b << endl;

	*p = 100;

	cout << "a= " << a << endl;
	cout << "b= " << b << endl;
}
```

**Test Input:**

N/A

**Test Output:**

a= 10
b= 20
a= 100
b= 20

**Reflection:**

To edit the value of a without editing a directly, i used the pointer p and edited the value of the variable that the address stored in p pointed to by adding * in front of the letter p and then assigning a new value.

From this task i learnt how to set pointers and change the value of variables through their pointers

### Q5. Pointers - False assumptions
**Question:**

Comment out the call to functionA and uncomment the call to functionB
Compile and run the program.

Observe the result.

Now we’ll attempt to do a quick "hack" and advance the pointer 4 bytes in memory from the location of variable b to the location of variable c

After line **p = 100;** Add **p++; *p = 200;**
Compile and run the program.

Set a breakpoint and single-step through the code whilst observing the Locals window.

**Solution:**

```c++
void functionB() {
	int a = 10;
	int b = 20;
	int c = 30;
	int *p = &b;

	cout << "a= " << a << endl;
	cout << "b= " << b << endl;
	cout << "c= " << c << endl;

	*p = 100;
	p++;
	*p = 200;

	cout << "a= " << a << endl;
	cout << "b= " << b << endl;
	cout << "c= " << c << endl;
} 
```

**Test Input:**

N/A

**Test Output:**

N/A
Exception Thrown:
Run-Time Check Failure #2 - Stack around the variable 'b' was corrupted.

**Reflection:**

In this task the memory address of p was moved by 4 bytes in an attempt to change tha value of c using the pointer however it wasn't guaranteed that the memory addresses were next to each other so an error was thrown. This task taught me that pointer arithmentic can only work when the memory addresses are guaranteed. This can be done with arrays.

### Q6. Pointers - The crash
**Question:**

Comment out the call to functionB and uncomment the call to functionC.

Compile and run the program.

Set a breakpoint at line **unsigned int a = 0x00ff00ff;**
Single-step through the code and determine the reason for the crash.

**Solution:**

void functionC() {
	unsigned int a = 0x00ff00ff;
	unsigned int *p = (unsigned int *)a;

	*p = 999;
}

**Test Input:**

N/A

**Test Output:**

N/A
Exception Thrown:
Exception thrown: write access violation.
p was 0xFF00FF.


**Reflection:**

For this task, I stepped through the code and observed what was happening in the locals window to determine what caused the error. Looking at the first line of the function, you can see that the variable "a" stores an integer not a memory address so when p stores the value of a as an address that it points to in line 2, an unknown memory address was used. This can be seen when observing the locals window because p shows the value of a as the memory address it is pointing to and then int has {???} next to it and then when you press the dropdown of p where it should be displaying the information stored at the memory address in p, it shows < Unable to read memory >. The second line was not where the error was thrown however, it was thrown in line 4 when the value of the data stored at the memory address location that p points to was changed because it isn't actually a valid memory location.
From this task i learnt that you shouldn't hardcode memory addressed because they may not be accessible by the program.

### Q7. Pointers - Pointers to pointers
**Question:**

Comment out the call to functionC and uncomment the call to functionD.

Add code, at the position identified by the comment, to implement the above pointer chain.

You will need to declare two new pointers p and q.

Then add the code to change the value of x by using only pointer p.

Compile and run the program. Checking your solution with the debugger and disassembler.

**Solution:**

```c++
void functionD() {
	double x = 3.14;

	cout << "x= " << x << endl;

	double *q = &x;
	double **p = &q;

	**p = 10;

	cout << "x= " << x << endl;
}
```

**Test Input:**

N/A

**Test Output:**

x= 3.14
x= 10

**Reflection:**

For this task i wrote a line of code that makes q point to the memory location of x and then a line of code that makes p point to the memory location of q. I then changed the value of x by changing the value of what p points to because p points to q which points to x. For this task i learnt how to point a pointer to another pointer. I did encounter and issue when pointing the p pointer to q because i didn't realise you had to use ** for a pointer that points to another pointer.

### Q8. Pointers - Pointer chains (optional)
**Question:**

How would you implement the following in C++?


Hint: You might find void usefu

**Solution:**

N/A

**Test Input:**

N/A

**Test Output:**

N/A

**Reflection:**

I did research on this task and experimented using my knowledge on double pointers but i couldn't figure out a solution tothis problem.
