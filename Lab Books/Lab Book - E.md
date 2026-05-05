# 50083 Lab Book
## Week 5 - Lab E
25 Feb 2026
### Q1. Operators in Grid

**Question:**

Extend your code from Q2 and Q3 in Lab D.

Add the following functionality to your program:

The ability to write the Grid to an ostream using the auxiliary operator<<
The ability to read in the values from an istream into the Grid using the auxiliary operator>>

**Solution:**

grid.h

```c++
class Grid
{
public:
	Grid();
	~Grid();

	void LoadGrid(const char filename[]);
	void SaveGrid(const char filename[]);

private:
	int m_grid[9][9];

	friend ostream& operator<<(ostream& out, const Grid& grid);
	friend istream& operator>>(istream& in, Grid& grid);
};

ostream& operator<<(ostream& out, const Grid& grid);
istream& operator>>(istream& in, Grid& grid);
```

grid.cpp

```c++
void Grid::LoadGrid(const char filename[])
{
	ifstream istream(filename);
	istream >> *this;
}

void Grid::SaveGrid(const char filename[])
{
	ofstream ostream(filename);
	ostream << *this;
}

ostream& operator<<(ostream& out, const Grid& grid)
{
	for (int y = 0; y <= 8; y++) {
		for (int x = 0; x <= 8; x++) {
			out << grid.m_grid[x][y] << " ";
		}
		out << "\n";
	}
	return out;
}

istream& operator>>(istream& in, Grid& grid)
{
	for (int y = 0; y <= 8; ++y)
	{
		for (int x = 0; x <=8; ++x)
		{
			in >> grid.m_grid[x][y];
		}
	}
	return in;
}
```

**Test Input:**

N/A

**Test Output:**

N/A

**Reflection:**

For this task i learnt how to implement auxiliary functions and that if you want them to use private fields of a class then you have to make them friends of that class. I also learnt how to do operator overloading by overloading << and >> to control thow the grid is output to the ostream and how the grid is input from the istream. When writing the code i found it quite difficult to get started so had to look back through the lecture notes to get started but now i feel like i have a better understanding. I did encounter an error whilst programming but that is just because i forgot to add #include < iostream > at the start of the grid.h file.

### Q2. Fractions

**Question:**

Open the Fractions project

Implement the Fraction class that you have seen in lectures. Use the header file example that was presented in lectures to define your class, methods, member variables etc.

Methods will include:

Constructors
Add Fraction (see equation 1 for help)
Subtract Fraction
Multiply by int
Multiply with Fraction (optional)
Divide by int (optional)
Divide by Fraction (optional)
Inspector (getter) for the Numerator
Inspector (getter) for the Denominator
Mutator (setter) for the Numerator
Mutator (setter) for the Denominator
Write
Read

Use the following code to test your Fraction class:

**Solution:**

Fraction.h

```c++
#pragma once
#include <iostream>
using namespace std;
class Fraction
{
public:
	// default constructor
	Fraction();
	// specific constructor
	Fraction(int num, int den);
	// arithmetic facilitators
	Fraction Add(const Fraction& rhs) const;
	Fraction Subtract(const Fraction& rhs) const;
	Fraction Multiply(int scale) const;
	Fraction MultiplyTwoFractions(const Fraction& rhs) const;
	Fraction Divide(int scale) const;
	Fraction DivideTwoFractions(const Fraction& rhs) const;

	// getters/inspectors
	int Num() const;
	int Den() const;
	// setters/mutators
	void Num(int num);
	void Den(int den);
	// stream facilitators
	void Write(ostream& sout) const;
	void Read(istream& sin);

private:
	// data members
	int m_num;
	int m_den;

};
```

Fraction.cpp

```c++
#include "Fraction.h"
#include <iostream>
#include <assert.h>
using namespace std;

// default constructor
Fraction::Fraction() {
	Num(0); Den(1);
}

// (num, den) constructor
Fraction::Fraction(int num, int den) {
	Num(num); Den(den);
}

Fraction Fraction::Add(const Fraction& rhs) const {
	Fraction result;
	result.Num(Num() * rhs.Den() + Den() * rhs.Num());
	result.Den(Den() * rhs.Den());
	return result;
}

Fraction Fraction::Subtract(const Fraction& rhs) const {
	Fraction result;
	result.Num(Num() * rhs.Den() - Den() * rhs.Num());
	result.Den(Den() * rhs.Den());
	return result;
}

Fraction Fraction::Multiply(int scale) const {
	Fraction result;
	result.Num(Num() * scale);
	result.Den(Den());
	return result;
}

Fraction Fraction::MultiplyTwoFractions(const Fraction& rhs) const {
	Fraction result;
	result.Num(Num() * rhs.Num());
	result.Den(Den() * rhs.Den());
	return result;
}

Fraction Fraction::Divide(int scale) const {
	Fraction result;
	result.Num(Num());
	result.Den(Den() * scale);
	return result;
}

Fraction Fraction::DivideTwoFractions(const Fraction& rhs) const {
	Fraction result;
	result.Num(Num() * rhs.Den());
	result.Den(Den() * rhs.Num());
	return result;
}

int Fraction::Num() const {
	return m_num;
}
int Fraction::Den() const {
	return m_den;
}

void Fraction::Num(int num) {
	m_num = num;
}
void Fraction::Den(int den) {
	assert(den);
	m_den = den;
}

void Fraction::Write(ostream& sout) const {
	sout << Num() << "/" << Den();
}

void Fraction::Read(istream& sin) {
	char slash;
	sin >> m_num >> slash >> m_den;
}
```

Source.cpp

```c++
#include "Fraction.h"
#include <iostream>
using namespace std;

int main(int args, char** argv)
{
    Fraction f1(1, 2);        // 1/2
    Fraction f2(3, 4);        // 3/4
    Fraction result;

    result = f1.Add(f2);      // 1/2 + 3/4 = 10/8
    cout << "1/2 + 3/4 = ";
    result.Write(cout);
    cout << endl;

    result = f2.Subtract(f1); // 3/4 - 1/2 = 2/8
    cout << "3/4 - 1/2 = ";
    result.Write(cout);
    cout << endl;

    result = f2.Multiply(3);  // 3/4 * 3 = 9/4
    cout << "3/4 * 3 = ";
    result.Write(cout);
    cout << endl;

	result = f1.MultiplyTwoFractions(f2); // 1/2 * 3/4 = 3/8
	cout << "1/2 * 3/4 = ";
	result.Write(cout);
	cout << endl;

	result = f1.Divide(2);    // 1/2 / 2 = 1/4
	cout << "1/2 / 2 = ";
	result.Write(cout);
	cout << endl;

	result = f1.DivideTwoFractions(f2); // 1/2 / 3/4 = 4/6
	cout << "1/2 / 3/4 = ";
	result.Write(cout);
	cout << endl;

    Fraction f3;
    f3.Read(cin);             // input format is up to you, e.g. "1 2" to represent 1/2
    cout << "Read = ";
    f3.Write(cout);
    cout << endl;

    system("pause");
}
```

**Test Input:**

| Input |
| ----- |
| 2/3   |
| 1/2   |
| 1/8   |

**Test Output:**

Always output:
1/2 + 3/4 = 10/8
3/4 - 1/2 = 2/8
3/4 * 3 = 9/4
1/2 * 3/4 = 3/8
1/2 / 2 = 1/4
1/2 / 3/4 = 4/6

output after depending on input:

| Output       |
| ------------ |
| Read = 2/3   |
| Read = 1/2   |
| Read = 1/8   |

**Reflection:**

For this task i was implementing things that i already knew so didn't learn anything from this task, however it was good practice still.

### Q3. - Operators in Fraction

**Question:**

Add the following functionality to your Fraction class:

The ability to add two Fractions together using the class member operator operator+
The ability to subtract one Fraction from another fraction using the class member operator operator-
The ability to multiply a Fraction with an int using the class member operator operator*
The ability to multiply an int with a Fraction using the auxiliary operator operator*
Add the following code to main to test your Fraction class:

**Solution:**

Fraction.cpp
```c++
Fraction operator+(const Fraction& lhs, const Fraction& rhs) {
	return lhs.Add(rhs);
}

Fraction operator-(const Fraction& lhs, const Fraction& rhs) {
	return lhs.Subtract(rhs);
}

Fraction operator*(const Fraction& lhs, int scalar) {
	return lhs.Multiply(scalar);
}

Fraction operator*(int scalar, const Fraction& lhs) {
	return lhs.Multiply(scalar);
}

Fraction operator*(const Fraction& lhs, const Fraction& rhs) {
	return lhs.MultiplyTwoFractions(rhs);
}

ostream& operator<<(ostream& out, const Fraction& fraction) {
	fraction.Write(out);
	return out;
}

istream& operator>>(istream& in, Fraction& fraction) {
	fraction.Read(in);
	return in;
}
```

Fraction.h
```c++
Fraction operator+(const Fraction& lhs, const Fraction& rhs);
Fraction operator-(const Fraction& lhs, const Fraction& rhs);
Fraction operator*(const Fraction& lhs, int scalar);
Fraction operator*(int scalar, const Fraction& lhs);
Fraction operator*(const Fraction& lhs, const Fraction& rhs);
ostream& operator<<(ostream& out, const Fraction& fraction);
istream& operator>>(istream& in, Fraction& fraction);
```

**Test Input:**
This is just for the new part added.
| Input |
| ----- |
| 2/3   |
| 1/2   |
| 1/8   |

**Test Output:**

This is just for the new part added.
Always Output:

1/2 + 3/4 = 10/8
3/4 - 1/2 = 2/8
3/4 * 3 = 9/4
3 * 3/4 = 9/4
1/2 * 3/4 = 3/8

Output after depending on input:

| Output       |
| ------------ |
| Read = 2/3   |
| Read = 1/2   |
| Read = 1/8   |

**Reflection:**

For this task i gained a better understanding of auxiliary functions because i had more practice on them. I did encounter an error because when doing operator overloading on the add, subtract and multiply, with the test code provided the << and >> operators needed overridng so afterwards i did that too.
Class operators are part of the class whereas auxiliary functions are defined outside of the class. This means that a class operator doesn't need to use an object to use the methods and it will take less inputs because the method will be used by one of the objects already whereas with an auxiliary function, it needs to take more inputs because the object that it is getting used on needs to be passed as a parameter and then inside the function you can do objectname.functionused(). Class operators can only be used by an object of that class whereas an auxiliary function can be used by anything.

### Q4. Parameters

**Question:**

Open and build the Parameters project
Compile and run the program.
Pass by value
View source.cpp within Visual Studio.

Place a breakpoint on **myswap(a, b);**
Run the program. 
Now open both the dissembler window and the register window.

Open a memory window and set it to look at the location of the stack (see the previous lab)

Single-step through the assembly, watching how the values of a and b are pushed onto the stack.

Pass by reference
Rewrite the previous code to pass the variables a and b into the myswap function by reference, rather than by value.

Compile and run you code. 
Repeat the debugging process from the previous section. Place a breakpoint on the myswap call, run the program and then disassemble

Single-step through the calling process.
Find the address of a in the appropriate register, and use the address to look at the memory that holds the value for the variable a.

Pass by address (optional)
Repeat the previous section but this time rewrite the myswap function to pass the parameters by address.

**Solution:**

```c++
void myswap(int &a, int &b) {
	int temp = a;
	a = b;
	b = temp;
}

int main(int, char**) {

	int a = 10;
	int b = 20;
	
	cout << "a=" << a << ", b=" << b << endl;

	myswap(a, b);

	cout << "a=" << a << ", b=" << b << endl;
	
	return 0;
}

```

**Test Input:**

N/A

**Test Output:**

a=10, b=20
a=20, b=10

**Reflection:**

In this task i learnt how to pass by reference in c++. Iniitially the program was passing by value in the method which means the values were passed in and could only be used within that method and when the values method was over the values were lost. I changed the program so that the parameters were passed by reference which meant that the address of the variables wwere sent into the method so that the values of the original variables could be changed and the data wouldn't be lost at the end of the method.

### Q5. Return by value

**Question:**

Replace the myswap function with the clamp function
Add a call to the clamp function in main.
Repeat the dissembling process but this time focus on the return value.
Check the value is correct on the stack.

Return by reference
Add this alternative clamp function
Repeat the dissembling process focusing on the return value.
Check that this address is correctly stored on the stack.

Try calling your function using the following code
int value1 = 10;
int value2 = 20;
int result1 = clamp(value1, 0, 30) + clamp(value2, 0, 30); 

Now try:

int result2 = clamp(value1, 0, 5) + clamp(value2, 0, 10);

**Solution:**

```c++
int& clamp(int& value, int low, int high) {
	if (value < low)
		return low;
	if (value > high)
		return high;
	return value;
}

int main(int, char**) {

	int a = 10;
	int b = 20;
	
	cout << "a=" << a << ", b=" << b << endl;

	myswap(a, b);

	cout << "a=" << a << ", b=" << b << endl;

	int value1 = 10;
	int value2 = 20;

	int result1 = clamp(value1, 0, 30) + clamp(value2, 0, 30);
	int result2 = clamp(value1, 0, 5) + clamp(value2, 0, 10);

	cout << "result1 =" << result1 << ", result2 =" << result2 << endl;
	
	return 0;
}
```

**Test Input:**

N/A

**Test Output:**

result1 =30, result2 =20

**Reflection:**

The reason that result 2 didn't produce the expected output is because high and low were local to that function. Because the function returned a reference to the memory location, during the first function call for result 2 the high memory address was returned. The value in the high memory address was then overwritten during the second function call so the new value it stored was 10 and the second function call also returned the high memory address. This meant that the calculation performed was 10 plus 10 because both functions returned the high memory address that stored 10. The reason for result 1 producing the correct result was because the values were passed by reference and the address of the values were returned for both so this resulted in the values being added together.
