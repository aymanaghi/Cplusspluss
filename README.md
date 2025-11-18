# C++ Complete Learning Repository

## Everything You Need to Know About C++

### 📚 Learning Roadmap

**Beginner Level:**
- Basic syntax and structure
- Variables, data types, operators
- Control structures (if/else, loops)
- Functions and scope
- Arrays and strings

**Intermediate Level:**
- Pointers and memory management
- Classes and objects (OOP)
- Inheritance and polymorphism
- Templates and generics
- Standard Template Library (STL)

**Advanced Level:**
- Smart pointers (unique_ptr, shared_ptr)
- Move semantics and rvalue references
- Multithreading and concurrency
- Modern C++ features (C++11/14/17/20)
- Design patterns and best practices [[3]]

### 🛠️ Setup Guide

**Required Tools:**
- C++ Compiler (GCC, Clang, or MSVC)
- Build system (CMake recommended)
- IDE/Editor (VS Code, CLion, or Visual Studio)
- Git for version control

### 🚀 First Project: Hello World with Functions

```cpp
#include <iostream>
#include <vector>
#include <string>

// Function to greet user
void greetUser(const std::string& name) {
    std::cout << "Hello, " << name << "! Welcome to C++ programming!" << std::endl;
}

// Function to calculate factorial
unsigned long long factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

int main() {
    // Basic input/output
    std::string userName;
    std::cout << "Enter your name: ";
    std::getline(std::cin, userName);
    
    greetUser(userName);
    
    // Demonstrate basic math
    int number;
    std::cout << "Enter a number to calculate factorial: ";
    std::cin >> number;
    
    std::cout << "Factorial of " << number << " is: " << factorial(number) << std::endl;
    
    // Demonstrate STL vector
    std::vector<int> numbers = {1, 2, 3, 4, 5};
    std::cout << "Vector contains: ";
    for (int num : numbers) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    return 0;
}
