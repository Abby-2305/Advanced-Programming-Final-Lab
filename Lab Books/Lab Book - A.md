# 500083 Lab Book

## Week 1 - Lab A

28 Jan 2026

### Q1. Hello World

**Question:**

Locate the Solution Explorer within Visual Studio and select the HelloWorld project.

Right click on this project and select Build. This should compile and link the project.

Now run the HelloWorld program.

Change between Debug and Release mode. Compile again and rerun the program.

**Solution:**

```c++
#include <iostream>

int main(int, char**) {
   std::cout << "Hello World" << std::endl;
   return 0;
}
```

**Test data:**

N/A

**Sample output:**

"Hello World"

**Reflection:**

From this exercise i learnt the syntax for outputting to the console, I also learnt how to use namespaces and import libraries in c++

**Questions:**

N/A

### Q2. Console Window

**Question:**

Create a new Empty C++ Console project called Temperature by using the project application wizard. This is done by right clicking on the 500083-Lab-A solution in the Solution Explorer Window and selecting Add » New Project.

NB: Be careful to select a C++, Empty Project

Create a new cpp file within the temperature project by right clicking on the Temperature project in the Solution Explorer Window and select Add » Add New Item.

Write a program to input a Fahrenheit measurement, convert it and output a Celsius value. The conversion formula is

```c++
   celsius = 5/9 * (fahrenheit-32);
```

NB: You may want to select the Temperature project as the default project; to do this right click on the Temperature project and select Set as Startup Project.

Also what happens if you dividing two integers?

**Solution:**

```c++
#include <iostream>
using namespace std;

int main(int argc, char* argv[])
{
	cout << "Enter a temperature in farenheit to convert to celsius: " << endl;

	double farenheit;
	cin >> farenheit;
	double celsius = 5.0 / 9.0 * (farenheit - 32);
	cout << "The temperature is " << celsius << " degrees celsius." << endl;
}
```

**Test data:**

| Input |
| ----- |
| 5     |
| 10    |
| 15    |

**Sample output:**

| Output                                       |
| -------------------------------------------- |
| The temperature is -15 degrees celsius.      |
| The temperature is -12.2222 degrees celsius. |
| The temperature is -9.44444 degrees celsius. |

**Reflection:**

From this exercise i learnt how to get input from the user and assign it to a variable.
Mistakes were made when writing the calculation because in the division integers were used so it truncated the value to zero so then the output was always zero until i changed the 5/9 into 5.0/9.0

**Questions:**

N/A

### Q3. Types

**Question:**

Using the “Hello World” program as a starting point, write a program that prints out the size in bytes of each of the fundamental data types in C++.

Hint: Make use of the sizeof() operator, that returns the size of any data type.

Remember to include both the signed and unsigned versions of each data type.

**Solution:**

```c++
#include <iostream>
using namespace std;

int main(int argc, char** argv) {

	cout << "The number of bytes for each data type:" << endl;
	cout << "- short: " << sizeof(short) << endl;
	cout << "- unsigned short: " << sizeof(unsigned short) << endl;
	cout << "- int: " << sizeof(int) << endl;
	cout << "- unsigned int: " << sizeof(unsigned int) << endl;
	cout << "- long: " << sizeof(long) << endl;
	cout << "- unsigned long: " << sizeof(unsigned long) << endl;
	cout << "- char: " << sizeof(char) << endl;
	cout << "- unsigned char: " << sizeof(unsigned char) << endl;
	cout << "- string: " << sizeof(string) << endl;
	cout << "- float: " << sizeof(float) << endl;
	cout << "- double: " << sizeof(double) << endl;
	cout << "- long double: " << sizeof(long double) << endl;
	cout << "- bool: " << sizeof(bool) << endl;
}
```

**Test data:**

N/A

**Sample output:**

The number of bytes for each data type:
- short: 2
- unsigned short: 2
- int: 4
- unsigned int: 4
- long: 4
- unsigned long: 4
- char: 1
- unsigned char: 1
- string: 40
- float: 4
- double: 8
- long double: 8
- bool: 1

**Reflection:**

From this exercise i learnt about what different data types can be used in c++ and the number of bytes used for each so which helps with programming in future so things the bytes needed for a float isn't larger than the bytes fo a float type.

**Questions:**

N/A

### Q4. Floating point precision

**Question:**

In the lectures we discussed the precision of floating point numbers within C++, and how due to this precision the equality operator was unreliable.

Write a simple program that includes the lines:

```c++
double x = 10.0;
double y = 10.0;
if (x == y)
      cout << “X and Y are identical” << endl;
```
Did the program execute as expected?

Now try y = 20.0  / 2.0 and execute the program again.
Then try a more complex calculation for y e.g.

```c++
const double x = 100000.123456789;
const double a = 200000.123456789;
double y = (x + a) / x;
double z = 1.0 + (a / x);
if (y == z) 
   cout << “y and z are identical” << endl;
```

Now try different values for x and a

Printing out the values of x, y and z, may be useful in helping you form an opinion of what is happening.

Once you’re confident you understand the logic, investigate:

double z = x / y;
How small does y have to be before you get a “divide by zero” error? Does the value of x affect the result?

**Solution:**

```c++
#include <iostream>
using namespace std;

int main(int argc, char** argv) {
	const double x = 100.000;
	const double a = 2.000;
	double y = (x + a) / x;
	double z = 1.0 + (a / x);
	if (x == y)
		cout << "X and Y are identical" << endl;

	cout << "x=" << x << ", y=" << y << ", z=" << z << endl;



	y = 0.001;
	z = x / y;

	cout << "x=" << x << ", y=" << y << ", z=" << z << endl;
}
```

**Test data:**

N/A

**Sample output:**

x=100, y=1.02, z=1.02
x=100, y=0.001, z=100000

**Reflection:**

In this exercise I discovered that when complex calculations are carried out on two floats and the results of the calculations produce the same output, the program doesn't see them as the same because the decimal points will differ by a small amount due to rounding. I also discovered that when y gets so small that it rounds to zero, a dividing by zero never occurs and instead inf is the result of the calculation. This helps me understand that in the future i need to ensure i don't divide by zero because it won't cause an error within the program even though an error has occured.

**Questions:**

N/A

### Q5. C#/C++ Iteration Comparison (for loop)

**Question:**

In the lectures we have looked at constructs and iterators.

Below is some C# code that calculates the factorial of a number (see https://www.mathsisfun.com/numbers/factorial.html for details of a factorial).

```c#
static void Main(string[] args)
{
   int factorialNumber = 5;
   int factorialTotal = 1;

   for(int n = 2; n <= factorialNumber; ++n)
   {
      factorialTotal *= n;
   }

   System.Console.WriteLine(factorialTotal);
}
```
Port the above C# code in to C++ using the provided Main.cpp file.

**Solution:**

```c++
#include <iostream>
using namespace std;

int main(int argc, char* argv[])
{
	int factorialNumber = 5;
	int factorialTotal = 1;

	for (int n = 2; n <= factorialNumber; ++n)
	{
		factorialTotal *= n;
	}

	cout << factorialTotal << endl;
}
```

**Test data:**

N/A

**Sample output:**

120

**Reflection:**

From this exercise i discovered that c# and c++ are really similar programming languages. The only differences between the two programs for factorials were how methods are written and how data is output to the console but the programming for variable assigning, calculations and for loops were the same.

**Questions:**

N/A

### Q6. Calculate Average using Iteration (while loop)

**Question:**

Using a while loop (or do-while loop), calculate the average value of values provided by the user from the console (cin). You should calculate the average after the user either enters a negative number or the user enters a non-number value (e.g. a letter).

The following C++ code will get an int value from the user.

```c++
cout << "Please enter an int value, then press Enter" << endl;
int n = 0;
cin >> n;
```

**Solution:**

```c++
#include <iostream>
using namespace std;

int main(int argc, char** argv) {

	int count = 0;
	int total = 0;
	int n = 0;

	cout << "Please enter an int value, then press Enter" << endl;

	while (cin >> n) {
		cout << "Please enter an int value, then press Enter" << endl;
		if (n >= 0) {
			count++;
			total += n;
		}
		else {
			break;
		}
	}

	double average = (double)total / (double)count;
	cout << "The average is " << average << endl;
}
```

**Test data:**

| Input             |
| ----------------- |
| 5, 6, 5, 6, p     |
| 2, 3, 4, 3, 2, -1 | 

**Sample output:**

| Output |
| ------ |
| The average is 5.5 |
| The average is 2.8 |

**Reflection:**

This exercise taught me that the syntax for a while loop and an if statement is the same as the syntax in c# and it helped me to practice putting together everything i have learnt about c++ so far.

**Questions:**

N/A
