#include <iostream>
#include <limits>
#include <iomanip>

// Function to convert Celsius to Fahrenheit
double celsiusToFahrenheit(double celsius) {
    return (celsius * 9.0/5.0) + 32;
}

// Function to convert Fahrenheit to Celsius
double fahrenheitToCelsius(double fahrenheit) {
    return (fahrenheit - 32) * 5.0/9.0;
}

// Function to display the menu and get user choice
int showMenu() {
    int choice;
    std::cout << "\n🌡️  Temperature Converter Menu 🌡️" << std::endl;
    std::cout << "=================================" << std::endl;
    std::cout << "1. Celsius to Fahrenheit" << std::endl;
    std::cout << "2. Fahrenheit to Celsius" << std::endl;
    std::cout << "3. Exit" << std::endl;
    std::cout << "=================================" << std::endl;
    std::cout << "Enter your choice (1-3): ";
    
    // Input validation
    while (!(std::cin >> choice) || choice < 1 || choice > 3) {
        std::cout << "❌ Invalid input! Please enter a number between 1 and 3: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    return choice;
}

// Function to get temperature input with validation
double getTemperature(const std::string& unit) {
    double temp;
    std::cout << "Enter temperature in " << unit << ": ";
    
    while (!(std::cin >> temp)) {
        std::cout << "❌ Invalid input! Please enter a valid number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    return temp;
}

int main() {
    std::cout << "🔥🌡️ Welcome to the Temperature Converter! 🌡️🔥" << std::endl;
    std::cout << "=============================================" << std::endl;
    
    int choice;
    do {
        choice = showMenu();
        
        if (choice == 1) {
            // Celsius to Fahrenheit
            double celsius = getTemperature("Celsius");
            double fahrenheit = celsiusToFahrenheit(celsius);
            
            std::cout << std::fixed << std::setprecision(2);
            std::cout << "\n✅ " << celsius << "°C = " << fahrenheit << "°F" << std::endl;
            
            // Fun fact based on temperature
            if (celsius > 30) {
                std::cout << "💡 Fact: That's quite hot! Water boils at 100°C." << std::endl;
            } else if (celsius < 0) {
                std::cout << "💡 Fact: That's freezing! Water freezes at 0°C." << std::endl;
            } else {
                std::cout << "💡 Fact: Room temperature is typically around 20-25°C." << std::endl;
            }
            
        } else if (choice == 2) {
            // Fahrenheit to Celsius
            double fahrenheit = getTemperature("Fahrenheit");
            double celsius = fahrenheitToCelsius(fahrenheit);
            
            std::cout << std::fixed << std::setprecision(2);
            std::cout << "\n✅ " << fahrenheit << "°F = " << celsius << "°C" << std::endl;
            
            // Fun fact based on temperature
            if (fahrenheit > 86) {
                std::cout << "💡 Fact: That's quite hot! Water boils at 212°F." << std::endl;
            } else if (fahrenheit < 32) {
                std::cout << "💡 Fact: That's freezing! Water freezes at 32°F." << std::endl;
            } else {
                std::cout << "💡 Fact: Room temperature is typically around 68-77°F." << std::endl;
            }
        }
        
        std::cout << "=============================================" << std::endl;
        
    } while (choice != 3);
    
    std::cout << "\n👋 Thank you for using the Temperature Converter!" << std::endl;
    std::cout << "🌟 Stay cool (or warm)! 😊" << std::endl;
    
    return 0;
}
