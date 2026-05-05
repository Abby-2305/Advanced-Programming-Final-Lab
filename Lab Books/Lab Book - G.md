# 50083 Lab Book
## Week 7 - Lab G
11 March 2026

### Q1. Parasoft

**Question:**

Install parasoft C++ test rule set
Fix the severity violations raised by parasoft.

**Solution:**



**Test Input:**



**Test Output:**

![alt text](ParasoftViolationsReport.png "parasoft violations report")

**Reflection:**

From this task i have learnt how to use parasoft to check the code for violations. I also learnt how to do declare copy constructors and copy assignment constructors because this was required to get rid of the severity 1 violations.

I started with severity one violations because these were the most serious. Fot this i just needed to add a copy constructor and a copy assignment operator in the utility class header file. 
There were no severity two violations so for the severity three violations, I made the class final because it isn't a parent class, I removed void from the constructor nd deconstructor methods because they weren't needed and i set the variable result to be a constant.
There was a severity 4 violation because one of the variables wasn't getting used so output it it to the console because i didn't know how else to use it.# 50083 Lab Book
