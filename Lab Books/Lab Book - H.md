# 50083 Lab Book
## Week 8 - Lab H
16 March 2026

### Q1. PersonNode

**Question:**

Add member methods to PersonNode so that the name and age can be changed and returned (setters and getters).

inside of the PersonNode.h file make the AddressBookSLL class a friend of the PersonNode class, so that AddressBookSLL can access the private data members of PersonNode.



**Solution:**

PersonNode.h
```c++
#pragma once

#include <string>
using namespace std;

class PersonNode
{
public:
	PersonNode(void);
	PersonNode(const string& name, int age);
	~PersonNode(void);
	//getters
	string Name() const;
	int Age() const;
	//setters
	void Name(const string& name);
	void Age(int age);


private:
	string m_name;
	int m_age;
	PersonNode* m_next;

	friend class AddressBookSLL;
};
```

PersonNode.cpp
```c++
#include "PersonNode.h"

PersonNode::PersonNode(void) : m_name(""), m_age(0), m_next(nullptr)
{
}

PersonNode::PersonNode(const string& name, int age) : m_name(name), m_age(age), m_next(nullptr)
{
}

PersonNode::~PersonNode(void)
{
}

string PersonNode::Name() const
{
	return m_name;
}

int PersonNode::Age() const
{
	return m_age;
}

void PersonNode::Name(const string& name)
{
	m_name = name;
}

void PersonNode::Age(int age)
{
	m_age = age;
}
```

**Test Input:**

N/A

**Test Output:**

N/A

**Reflection:**

For this task i added getter and setter methods for the name and age in the PersonNode header file and then i implemented them within the corresponding cpp file. I also made the AddressBookSLL class a friend of the PersonNode class because it needs to be able to access the private attributes in the PersonNode class.

### Q2. AddressBookSLL

**Question:**

Implement the functionality of a public member method using the following method prototype:

```c++
void AddPerson(const string& name, int age);
```
This AddPerson() method should add a new PersonNode to the SLL according to the following pseudo code (it is suggested that you draw a diagram of what is happening before you start to implement this code):

If the m_head pointer is nullptr (i.e. the SLL is empty) then assign a new PersonNode to the m_head pointer using the provided name and age.
Otherwise, if the m_head pointer is not nullptr and the m_head pointer has a m_next pointer that is nullptr (i.e. there is only one element in the SLL) then assign the new PersonNode to this m_next pointer.
Otherwise, navigate through each linked PersonNode in the SLL until we find a PersonNode that has a m_next pointer that is nullptr, then assign the new PersonNode to this m_next.
To test your code, add the following code to your main() method:
```c++
	book.AddPerson("Darren", 21);
	book.AddPerson("Dawn", 42);
	book.AddPerson("Steven", 18);
	book.AddPerson("Sue", 27);
```
add the following functionality in the AddressBookSLL’s destructor that will delete any memory that has been created in the AddressBookSLL and linked PersonNode.
```c++
AddressBookSLL::~AddressBookSLL(void)
{
   while (m_head->m_next != nullptr) {
      PersonNode* previous = m_head;
      PersonNode* current = m_head;
      while (current->m_next != nullptr)
      {
         previous = current;
         current = current->m_next;
      }
      delete current;
      previous->m_next = nullptr;
   }
   delete m_head;
   m_head = nullptr;
}
```

**Solution:**

AddressBookSLL.h
```c++
#pragma once

#include "PersonNode.h"

class AddressBookSLL
{
public:
	AddressBookSLL(void);
	~AddressBookSLL(void);
	void AddPerson(const string& name, int age);

private:
	PersonNode* m_head;
};
```

AddressBookSLL.cpp
```c++
#include "AddressBookSLL.h"

AddressBookSLL::AddressBookSLL(void) : m_head(nullptr)
{
}

AddressBookSLL::~AddressBookSLL(void)
{
	while (m_head->m_next != nullptr) {
		PersonNode* previous = m_head;
		PersonNode* current = m_head;
		while (current->m_next != nullptr)
		{
			previous = current;
			current = current->m_next;
		}
		delete current;
		previous->m_next = nullptr;
	}
	delete m_head;
	m_head = nullptr;
}

void AddressBookSLL::AddPerson(const string& name, int age)
{
	PersonNode* newNode = new PersonNode(name, age);
	if (m_head == nullptr)
	{
		m_head = newNode;
	}
	else
	{
		PersonNode* current = m_head;
		while (current->m_next != nullptr)
		{
			current = current->m_next;
		}
		current->m_next = newNode;
	}
}
```

**Test Input:**

N/A

**Test Output:**

N/A

**Reflection:**

For this task i added an AddPerson method that adds a person to the list. Within this method i created a new PersonNode object. Afterwards i checked to see if there was a start node in the address book and if there isn't then the object just created becomes the start node and if there is then i created a loop that checks if the m_next of the current node points to anything and if it doesn't then the current node will point to the new person node just created. The loop continues until it finds a node that points to a nullptr.

I also added code to the destructor to delete memory that has been created.


### Q3. Find, Delete, Output

**Question:**

Add the following functionality to the AddressBookSLL class:

The ability to find a person from the SLL by using their name:
const PersonNode* FindPerson(const string& name) const;
This method should return the PersonNode if the PersonNode is found or return nullptr if it is not found.

The ability to delete a person from the SLL by using their name:
bool DeletePerson(const string& name);
This method should return true if the PersonNode was deleted or return false if it is not deleted (i.e. not found).

The ability to output all of the people’s names and ages that our in the AddressBookSLL to an ostream.

**Solution:**

code added to AddressBookSLL.h
```c++
	const PersonNode* FindPerson(const string& name) const;
	bool DeletePerson(const string& name);
	void Display() const;
```

code added to AddressBook.cpp
```c++
const PersonNode* AddressBookSLL::FindPerson(const string& name) const
{
	PersonNode* current = m_head;
	while (current != nullptr)
	{
		if (current->Name() == name)
		{
			return current;
		}
		current = current->m_next;
	}
	return nullptr;
}

bool AddressBookSLL::DeletePerson(const string& name)
{
	PersonNode* current = m_head;
	PersonNode* previous = nullptr;
	while (current != nullptr)
	{
		if (current->Name() == name)
		{
			if (previous == nullptr)
			{
				m_head = current->m_next;
			}
			else
			{
				previous->m_next = current->m_next;
			}
			delete current;
			return true;
		}
		previous = current;
		current = current->m_next;
	}
	return false;
}

void AddressBookSLL::Display() const
{
	PersonNode* current = m_head;
	while (current != nullptr)
	{
		std::cout << "Name: " << current->Name() << ", Age: " << current->Age() << std::endl;
		current = current->m_next;
	}
}
```


**Test Input:**

code added to main for testing
```c++
book.Display();

if (book.FindPerson("James") == nullptr)
{
	std::cout << "James was not found in the address book" << endl;
}
else
{
	std::cout << "James was found in the address book" << endl;
}

if (book.DeletePerson("James") == true) {
	std::cout << "James was deleted from the address book" << endl;
}
else {
	std::cout << "James was not deleted from the address book" << endl;
}

book.AddPerson("James", 19);
book.Display();

if (book.FindPerson("James") == nullptr)
{
	std::cout << "James was not found in the address book" << endl;
}
else
{
	std::cout << "James found in address book" << endl;
}

if (book.DeletePerson("Steven") == true) {
	std::cout << "Steven was deleted from the address book" << endl;
}
else {
	std::cout << "James was not deleted from the address book" << endl;
}

book.Display();
```


**Test Output:**

Name: Darren, Age: 21
Name: Dawn, Age: 42
Name: Steven, Age: 18
Name: Sue, Age: 27
James was not found in the address book
James was not deleted from the address book
Name: Darren, Age: 21
Name: Dawn, Age: 42
Name: Steven, Age: 18
Name: Sue, Age: 27
Name: James, Age: 19
James found in address book
Steven was deleted from the address book
Name: Darren, Age: 21
Name: Dawn, Age: 42
Name: Sue, Age: 27
Name: James, Age: 19

**Reflection:**

For this task I Added a method that finds a person in the list. It loops through the list until the name passed in matches a name within the list and if it finds the name it will output the pointer to the person and if it reaches a null pointer it will return the ull pointer instead because the user isn't in the list.

I added a delete person method that will loop through the nodes until it finds the person than needs to be deleted and if the person is found at the start node then the start node will be changed to point to the node that the current node points to and if it is found elsewhere within the list then the previous nodes pointer will then be changed to point to the current nodes pointer. After all pointers are changed that need to be, the current node is deleted and true is returned. If the person isn't found then false is returned.

I added a display method that loops through the list and displays the name and age of each person node.