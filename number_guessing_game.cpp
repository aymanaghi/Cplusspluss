#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>

int main() {
    // Seed the random number generator
    std::srand(std::time(0));
    
    // Generate a random number between 1 and 100
    int secretNumber = std::rand() % 100 + 1;
    int guess = 0;
    int attempts = 0;
    
    std::cout << "🎯 Welcome to the Number Guessing Game!" << std::endl;
    std::cout << "🎲 I'm thinking of a number between 1 and 100." << std::endl;
    std::cout << "❓ Can you guess what it is?" << std::endl;
    std::cout << "=========================================" << std::endl;
    
    while (guess != secretNumber) {
        std::cout << "\nEnter your guess: ";
        
        // Input validation
        if (!(std::cin >> guess)) {
            std::cout << "❌ Please enter a valid number!" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        
        attempts++;
        
        if (guess < secretNumber) {
            std::cout << "⬆️  Too low! Try again." << std::endl;
        } else if (guess > secretNumber) {
            std::cout << "⬇️  Too high! Try again." << std::endl;
        } else {
            std::cout << "\n🎉 CONGRATULATIONS!" << std::endl;
            std::cout << "🎯 You guessed the number " << secretNumber << "!" << std::endl;
            std::cout << "📊 It took you " << attempts << " attempts." << std::endl;
            
            // Give feedback based on attempts
            if (attempts <= 5) {
                std::cout << "🏆 Wow! You're a guessing master!" << std::endl;
            } else if (attempts <= 10) {
                std::cout << "👍 Great job! You have good intuition!" << std::endl;
            } else {
                std::cout << "💪 Keep practicing! You'll get faster!" << std::endl;
            }
        }
    }
    
    std::cout << "\n🎮 Thanks for playing!" << std::endl;
    return 0;
}
