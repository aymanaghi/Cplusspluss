#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <limits>

// Structure to hold quiz questions
struct Question {
    std::string question;
    std::vector<std::string> options;
    char correctAnswer;
    std::string category;
    int difficulty;
};

class QuizGame {
private:
    std::vector<Question> questions;
    std::vector<Question> currentQuiz;
    int score;
    int totalQuestions;
    std::string playerName;

public:
    QuizGame() {
        score = 0;
        totalQuestions = 0;
        loadQuestions();
    }

    void loadQuestions() {
        // Hardcoded questions (in a real app, you'd load from a file)
        questions = {
            // Science questions
            {"What is the chemical symbol for gold?", {"A) Ag", "B) Au", "C) Fe", "D) Cu"}, 'B', "Science", 1},
            {"Which planet is known as the Red Planet?", {"A) Venus", "B) Mars", "C) Jupiter", "D) Saturn"}, 'B', "Science", 1},
            {"What is the hardest natural substance on Earth?", {"A) Diamond", "B) Gold", "C) Iron", "D) Platinum"}, 'A', "Science", 2},
            {"What is the speed of light in vacuum?", {"A) 300,000 km/s", "B) 150,000 km/s", "C) 450,000 km/s", "D) 600,000 km/s"}, 'A', "Science", 2},
            {"Which element has the atomic number 1?", {"A) Helium", "B) Oxygen", "C) Hydrogen", "D) Carbon"}, 'C', "Science", 1},
            
            // History questions
            {"Who was the first President of the United States?", {"A) Thomas Jefferson", "B) John Adams", "C) George Washington", "D) Benjamin Franklin"}, 'C', "History", 1},
            {"In which year did World War II end?", {"A) 1943", "B) 1944", "C) 1945", "D) 1946"}, 'C', "History", 1},
            {"Which ancient civilization built the pyramids?", {"A) Romans", "B) Greeks", "C) Egyptians", "D) Mesopotamians"}, 'C', "History", 1},
            {"Who discovered America in 1492?", {"A) Vasco da Gama", "B) Christopher Columbus", "C) Ferdinand Magellan", "D) Leif Erikson"}, 'B', "History", 1},
            {"The Berlin Wall fell in which year?", {"A) 1987", "B) 1988", "C) 1989", "D) 1990"}, 'C', "History", 2},
            
            // Geography questions
            {"What is the capital of France?", {"A) London", "B) Berlin", "C) Paris", "D) Rome"}, 'C', "Geography", 1},
            {"Which is the largest ocean on Earth?", {"A) Atlantic", "B) Indian", "C) Arctic", "D) Pacific"}, 'D', "Geography", 1},
            {"Mount Everest is located in which mountain range?", {"A) Andes", "B) Alps", "C) Himalayas", "D) Rockies"}, 'C', "Geography", 1},
            {"Which country has the most natural lakes?", {"A) USA", "B) Canada", "C) Russia", "D) China"}, 'B', "Geography", 2},
            {"What is the longest river in the world?", {"A) Amazon", "B) Mississippi", "C) Nile", "D) Yangtze"}, 'C', "Geography", 2},
            
            // Programming questions
            {"What does C++ stand for?", {"A) C plus plus", "B) C increment", "C) C with classes", "D) Console programming"}, 'C', "Programming", 2},
            {"Which of these is not a C++ keyword?", {"A) class", "B) struct", "C) function", "D) namespace"}, 'C', "Programming", 2},
            {"What is the correct way to declare a pointer in C++?", {"A) int* ptr;", "B) int ptr*;", "C) *int ptr;", "D) ptr int*;"}, 'A', "Programming", 2},
            {"Which header file is needed for input/output operations?", {"A) <stdio.h>", "B) <iostream>", "C) <fstream>", "D) <string>"}, 'B', "Programming", 1},
            {"What is the default access specifier in a C++ class?", {"A) public", "B) private", "C) protected", "D) none"}, 'B', "Programming", 3},
            
            // Math questions
            {"What is the value of π (pi) approximately?", {"A) 3.14", "B) 2.71", "C) 1.61", "D) 4.12"}, 'A', "Math", 1},
            {"What is the square root of 144?", {"A) 10", "B) 12", "C) 14", "D) 16"}, 'B', "Math", 1},
            {"What is 2^10?", {"A) 512", "B) 1024", "C) 2048", "D) 4096"}, 'B', "Math", 2},
            {"What is the sum of angles in a triangle?", {"A) 90°", "B) 180°", "C) 270°", "D) 360°"}, 'B', "Math", 1},
            {"What is the next number in the sequence: 2, 4, 8, 16, ...?", {"A) 24", "B) 32", "C) 64", "D) 128"}, 'B', "Math", 2},
            
            // Entertainment questions
            {"Who directed the movie 'Inception'?", {"A) Steven Spielberg", "B) Christopher Nolan", "C) James Cameron", "D) Quentin Tarantino"}, 'B', "Entertainment", 2},
            {"Which band performed the song 'Bohemian Rhapsody'?", {"A) The Beatles", "B) Led Zeppelin", "C) Queen", "D) Pink Floyd"}, 'C', "Entertainment", 1},
            {"What is the highest-grossing film of all time?", {"A) Avatar", "B) Avengers: Endgame", "C) Titanic", "D) Star Wars: The Force Awakens"}, 'A', "Entertainment", 2},
            {"Who plays Tony Stark/Iron Man in the MCU?", {"A) Chris Hemsworth", "B) Chris Evans", "C) Robert Downey Jr.", "D) Mark Ruffalo"}, 'C', "Entertainment", 1},
            {"Which streaming service produces 'Stranger Things'?", {"A) Netflix", "B) Amazon Prime", "C) Disney+", "D) HBO Max"}, 'A', "Entertainment", 1}
        };
    }

    void displayWelcome() {
        std::cout << "🎮✨ WELCOME TO THE ULTIMATE QUIZ CHALLENGE! ✨🎮" << std::endl;
        std::cout << "================================================" << std::endl;
        std::cout << "🏆 Test your knowledge across multiple categories!" << std::endl;
        std::cout << "📊 Science, History, Geography, Programming, Math, Entertainment" << std::endl;
        std::cout << "🎯 Different difficulty levels to challenge everyone!" << std::endl;
        std::cout << "⏱️  No time limits - focus on learning and fun!" << std::endl;
        std::cout << "💡 Each question has 4 options - choose wisely!" << std::endl;
        std::cout << "================================================" << std::endl << std::endl;
    }

    void getPlayerName() {
        std::cout << "👑 Enter your name: ";
        std::getline(std::cin, playerName);
        if (playerName.empty()) {
            playerName = "Quiz Master";
        }
        std::cout << "👋 Welcome, " << playerName << "! Let's begin your quiz journey!" << std::endl << std::endl;
    }

    void setupQuiz() {
        int numQuestions;
        std::string category;
        int difficulty;
        
        std::cout << "\n🎲 QUIZ SETUP" << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
        
        // Get number of questions
        do {
            std::cout << "How many questions would you like? (5-15): ";
            if (!(std::cin >> numQuestions) || numQuestions < 5 || numQuestions > 15) {
                std::cout << "❌ Please enter a number between 5 and 15." << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        } while (numQuestions < 5 || numQuestions > 15);
        
        // Get category preference
        std::cout << "\n📚 Choose a category (or type 'all' for mixed categories):" << std::endl;
        std::cout << "Science, History, Geography, Programming, Math, Entertainment: ";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(std::cin, category);
        
        // Convert to lowercase for comparison
        std::string lowerCategory = category;
        std::transform(lowerCategory.begin(), lowerCategory.end(), lowerCategory.begin(), ::tolower);
        
        // Get difficulty level
        std::cout << "\n⚡ Choose difficulty level:" << std::endl;
        std::cout << "1 - Easy (beginner friendly)" << std::endl;
        std::cout << "2 - Medium (standard knowledge)" << std::endl;
        std::cout << "3 - Hard (expert level)" << std::endl;
        std::cout << "Enter difficulty (1-3): ";
        
        do {
            if (!(std::cin >> difficulty) || difficulty < 1 || difficulty > 3) {
                std::cout << "❌ Please enter a number between 1 and 3." << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        } while (difficulty < 1 || difficulty > 3);
        
        // Filter questions based on criteria
        std::vector<Question> filteredQuestions;
        
        for (const auto& q : questions) {
            bool categoryMatch = (lowerCategory == "all" || 
                                lowerCategory == "science" && q.category == "Science" ||
                                lowerCategory == "history" && q.category == "History" ||
                                lowerCategory == "geography" && q.category == "Geography" ||
                                lowerCategory == "programming" && q.category == "Programming" ||
                                lowerCategory == "math" && q.category == "Math" ||
                                lowerCategory == "entertainment" && q.category == "Entertainment");
            
            if (categoryMatch && q.difficulty <= difficulty) {
                filteredQuestions.push_back(q);
            }
        }
        
        // If not enough questions, use all questions of that difficulty
        if (filteredQuestions.size() < static_cast<size_t>(numQuestions)) {
            filteredQuestions.clear();
            for (const auto& q : questions) {
                if (q.difficulty <= difficulty) {
                    filteredQuestions.push_back(q);
                }
            }
        }
        
        // Shuffle and select questions
        std::srand(std::time(0));
        std::random_shuffle(filteredQuestions.begin(), filteredQuestions.end());
        
        currentQuiz.clear();
        totalQuestions = std::min(numQuestions, static_cast<int>(filteredQuestions.size()));
        for (int i = 0; i < totalQuestions; ++i) {
            currentQuiz.push_back(filteredQuestions[i]);
        }
        
        std::cout << "\n✅ Quiz ready! " << totalQuestions << " questions selected." << std::endl;
        std::cout << "📝 Category: " << (category == "all" ? "Mixed" : category) 
                  << " | Difficulty: " << (difficulty == 1 ? "Easy" : difficulty == 2 ? "Medium" : "Hard") << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
    }

    void askQuestion(const Question& q, int questionNumber) {
        std::cout << "\n❓ Question " << questionNumber << "/" << totalQuestions << " (" << q.category << " - " 
                  << (q.difficulty == 1 ? "Easy" : q.difficulty == 2 ? "Medium" : "Hard") << ")" << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
        std::cout << q.question << std::endl;
        
        for (const auto& option : q.options) {
            std::cout << option << std::endl;
        }
        
        char answer;
        std::cout << "\nYour answer (A, B, C, or D): ";
        std::cin >> answer;
        answer = std::toupper(answer);
        
        if (answer == q.correctAnswer) {
            std::cout << "🎉 CORRECT! +" << (q.difficulty * 10) << " points!" << std::endl;
            score += q.difficulty * 10;
        } else {
            std::cout << "❌ INCORRECT! The correct answer was " << q.correctAnswer << "." << std::endl;
            std::cout << "💡 " << getExplanation(q) << std::endl;
        }
        
        std::cout << "Current Score: " << score << "/" << (questionNumber * 30) << " (Max possible)" << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
    }

    std::string getExplanation(const Question& q) {
        // Simple explanations for some questions
        if (q.question.find("chemical symbol for gold") != std::string::npos) {
            return "Au comes from the Latin word 'aurum' meaning gold.";
        } else if (q.question.find("Red Planet") != std::string::npos) {
            return "Mars appears red due to iron oxide (rust) on its surface.";
        } else if (q.question.find("C++ stand for") != std::string::npos) {
            return "C++ was originally called 'C with Classes' before being renamed.";
        } else if (q.question.find("default access specifier") != std::string::npos) {
            return "In C++ classes, members are private by default unless specified otherwise.";
        } else if (q.question.find("speed of light") != std::string::npos) {
            return "The speed of light in vacuum is exactly 299,792,458 meters per second.";
        }
        return "Keep learning to improve your knowledge!";
    }

    void displayResults() {
        std::cout << "\n🎉🎉 QUIZ COMPLETE! 🎉🎉" << std::endl;
        std::cout << "================================================" << std::endl;
        std::cout << "👑 Player: " << playerName << std::endl;
        std::cout << "📊 Final Score: " << score << "/" << (totalQuestions * 30) << std::endl;
        
        double percentage = (static_cast<double>(score) / (totalQuestions * 30)) * 100;
        std::cout << "📈 Percentage: " << std::fixed << std::setprecision(1) << percentage << "%" << std::endl;
        
        // Give rating based on score
        if (percentage >= 90) {
            std::cout << "🏆 Rating: QUIZ CHAMPION! Outstanding performance!" << std::endl;
        } else if (percentage >= 75) {
            std::cout << "🥈 Rating: Excellent! Very knowledgeable!" << std::endl;
        } else if (percentage >= 60) {
            std::cout << "🥉 Rating: Good job! Solid knowledge base!" << std::endl;
        } else if (percentage >= 40) {
            std::cout << "⭐ Rating: Not bad! Keep learning and practicing!" << std::endl;
        } else {
            std::cout << "💪 Rating: Beginner level - great start! More studying needed!" << std::endl;
        }
        
        std::cout << "\n💡 Learning Tips:" << std::endl;
        std::cout << "   • Review the questions you got wrong" << std::endl;
        std::cout << "   • Focus on your weaker categories" << std::endl;
        std::cout << "   • Practice regularly to improve" << std::endl;
        std::cout << "   • Consider studying one category at a time" << std::endl;
        
        std::cout << "================================================" << std::endl;
    }

    void play() {
        displayWelcome();
        getPlayerName();
        setupQuiz();
        
        std::cout << "\n🚀 Let's start the quiz! Good luck, " << playerName << "!" << std::endl;
        std::cout << "================================================" << std::endl;
        
        for (int i = 0; i < totalQuestions; ++i) {
            askQuestion(currentQuiz[i], i + 1);
            std::cout << "\nPress Enter to continue to the next question...";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cin.get();
        }
        
        displayResults();
    }
};

int main() {
    std::cout << "🎯 Welcome to the C++ Quiz Game!" << std::endl;
    std::cout << "💡 This is a self-contained quiz game - no APIs needed!" << std::endl;
    std::cout << "🎮 Perfect for learning C++ concepts and having fun!" << std::endl;
    std::cout << "────────────────────────────────────────────────" << std::endl;
    
    QuizGame game;
    game.play();
    
    std::cout << "\n👋 Thanks for playing the Quiz Game!" << std::endl;
    std::cout << "📚 Remember: Learning is a journey, not a destination!" << std::endl;
    std::cout << "✨ Keep coding and keep learning!" << std::endl;
    
    return 0;
}
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <iomanip>  // This was missing - needed for std::setprecision

// Structure to hold quiz questions
struct Question {
    std::string question;
    std::vector<std::string> options;
    char correctAnswer;
    std::string category;
    int difficulty;
};

class QuizGame {
private:
    std::vector<Question> questions;
    std::vector<Question> currentQuiz;
    int score;
    int totalQuestions;
    std::string playerName;

public:
    QuizGame() {
        score = 0;
        totalQuestions = 0;
        loadQuestions();
    }

    void loadQuestions() {
        // Hardcoded questions (in a real app, you'd load from a file)
        questions = {
            // Science questions
            {"What is the chemical symbol for gold?", {"A) Ag", "B) Au", "C) Fe", "D) Cu"}, 'B', "Science", 1},
            {"Which planet is known as the Red Planet?", {"A) Venus", "B) Mars", "C) Jupiter", "D) Saturn"}, 'B', "Science", 1},
            {"What is the hardest natural substance on Earth?", {"A) Diamond", "B) Gold", "C) Iron", "D) Platinum"}, 'A', "Science", 2},
            {"What is the speed of light in vacuum?", {"A) 300,000 km/s", "B) 150,000 km/s", "C) 450,000 km/s", "D) 600,000 km/s"}, 'A', "Science", 2},
            {"Which element has the atomic number 1?", {"A) Helium", "B) Oxygen", "C) Hydrogen", "D) Carbon"}, 'C', "Science", 1},
            
            // History questions
            {"Who was the first President of the United States?", {"A) Thomas Jefferson", "B) John Adams", "C) George Washington", "D) Benjamin Franklin"}, 'C', "History", 1},
            {"In which year did World War II end?", {"A) 1943", "B) 1944", "C) 1945", "D) 1946"}, 'C', "History", 1},
            {"Which ancient civilization built the pyramids?", {"A) Romans", "B) Greeks", "C) Egyptians", "D) Mesopotamians"}, 'C', "History", 1},
            {"Who discovered America in 1492?", {"A) Vasco da Gama", "B) Christopher Columbus", "C) Ferdinand Magellan", "D) Leif Erikson"}, 'B', "History", 1},
            {"The Berlin Wall fell in which year?", {"A) 1987", "B) 1988", "C) 1989", "D) 1990"}, 'C', "History", 2},
            
            // Geography questions
            {"What is the capital of France?", {"A) London", "B) Berlin", "C) Paris", "D) Rome"}, 'C', "Geography", 1},
            {"Which is the largest ocean on Earth?", {"A) Atlantic", "B) Indian", "C) Arctic", "D) Pacific"}, 'D', "Geography", 1},
            {"Mount Everest is located in which mountain range?", {"A) Andes", "B) Alps", "C) Himalayas", "D) Rockies"}, 'C', "Geography", 1},
            {"Which country has the most natural lakes?", {"A) USA", "B) Canada", "C) Russia", "D) China"}, 'B', "Geography", 2},
            {"What is the longest river in the world?", {"A) Amazon", "B) Mississippi", "C) Nile", "D) Yangtze"}, 'C', "Geography", 2},
            
            // Programming questions
            {"What does C++ stand for?", {"A) C plus plus", "B) C increment", "C) C with classes", "D) Console programming"}, 'C', "Programming", 2},
            {"Which of these is not a C++ keyword?", {"A) class", "B) struct", "C) function", "D) namespace"}, 'C', "Programming", 2},
            {"What is the correct way to declare a pointer in C++?", {"A) int* ptr;", "B) int ptr*;", "C) *int ptr;", "D) ptr int*;"}, 'A', "Programming", 2},
            {"Which header file is needed for input/output operations?", {"A) <stdio.h>", "B) <iostream>", "C) <fstream>", "D) <string>"}, 'B', "Programming", 1},
            {"What is the default access specifier in a C++ class?", {"A) public", "B) private", "C) protected", "D) none"}, 'B', "Programming", 3},
            
            // Math questions
            {"What is the value of π (pi) approximately?", {"A) 3.14", "B) 2.71", "C) 1.61", "D) 4.12"}, 'A', "Math", 1},
            {"What is the square root of 144?", {"A) 10", "B) 12", "C) 14", "D) 16"}, 'B', "Math", 1},
            {"What is 2^10?", {"A) 512", "B) 1024", "C) 2048", "D) 4096"}, 'B', "Math", 2},
            {"What is the sum of angles in a triangle?", {"A) 90°", "B) 180°", "C) 270°", "D) 360°"}, 'B', "Math", 1},
            {"What is the next number in the sequence: 2, 4, 8, 16, ...?", {"A) 24", "B) 32", "C) 64", "D) 128"}, 'B', "Math", 2},
            
            // Entertainment questions
            {"Who directed the movie 'Inception'?", {"A) Steven Spielberg", "B) Christopher Nolan", "C) James Cameron", "D) Quentin Tarantino"}, 'B', "Entertainment", 2},
            {"Which band performed the song 'Bohemian Rhapsody'?", {"A) The Beatles", "B) Led Zeppelin", "C) Queen", "D) Pink Floyd"}, 'C', "Entertainment", 1},
            {"What is the highest-grossing film of all time?", {"A) Avatar", "B) Avengers: Endgame", "C) Titanic", "D) Star Wars: The Force Awakens"}, 'A', "Entertainment", 2},
            {"Who plays Tony Stark/Iron Man in the MCU?", {"A) Chris Hemsworth", "B) Chris Evans", "C) Robert Downey Jr.", "D) Mark Ruffalo"}, 'C', "Entertainment", 1},
            {"Which streaming service produces 'Stranger Things'?", {"A) Netflix", "B) Amazon Prime", "C) Disney+", "D) HBO Max"}, 'A', "Entertainment", 1}
        };
    }

    void displayWelcome() {
        std::cout << "🎮✨ WELCOME TO THE ULTIMATE QUIZ CHALLENGE! ✨🎮" << std::endl;
        std::cout << "================================================" << std::endl;
        std::cout << "🏆 Test your knowledge across multiple categories!" << std::endl;
        std::cout << "📊 Science, History, Geography, Programming, Math, Entertainment" << std::endl;
        std::cout << "🎯 Different difficulty levels to challenge everyone!" << std::endl;
        std::cout << "⏱️  No time limits - focus on learning and fun!" << std::endl;
        std::cout << "💡 Each question has 4 options - choose wisely!" << std::endl;
        std::cout << "================================================" << std::endl << std::endl;
    }

    void getPlayerName() {
        std::cout << "👑 Enter your name: ";
        std::getline(std::cin, playerName);
        if (playerName.empty()) {
            playerName = "Quiz Master";
        }
        std::cout << "👋 Welcome, " << playerName << "! Let's begin your quiz journey!" << std::endl << std::endl;
    }

    void setupQuiz() {
        int numQuestions;
        std::string category;
        int difficulty;
        
        std::cout << "\n🎲 QUIZ SETUP" << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
        
        // Get number of questions
        do {
            std::cout << "How many questions would you like? (5-15): ";
            if (!(std::cin >> numQuestions) || numQuestions < 5 || numQuestions > 15) {
                std::cout << "❌ Please enter a number between 5 and 15." << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        } while (numQuestions < 5 || numQuestions > 15);
        
        // Get category preference
        std::cout << "\n📚 Choose a category (or type 'all' for mixed categories):" << std::endl;
        std::cout << "Science, History, Geography, Programming, Math, Entertainment: ";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(std::cin, category);
        
        // Convert to lowercase for comparison
        std::string lowerCategory = category;
        std::transform(lowerCategory.begin(), lowerCategory.end(), lowerCategory.begin(), ::tolower);
        
        // Get difficulty level
        std::cout << "\n⚡ Choose difficulty level:" << std::endl;
        std::cout << "1 - Easy (beginner friendly)" << std::endl;
        std::cout << "2 - Medium (standard knowledge)" << std::endl;
        std::cout << "3 - Hard (expert level)" << std::endl;
        std::cout << "Enter difficulty (1-3): ";
        
        do {
            if (!(std::cin >> difficulty) || difficulty < 1 || difficulty > 3) {
                std::cout << "❌ Please enter a number between 1 and 3." << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        } while (difficulty < 1 || difficulty > 3);
        
        // Filter questions based on criteria
        std::vector<Question> filteredQuestions;
        
        for (const auto& q : questions) {
            bool categoryMatch = (lowerCategory == "all" || 
                                lowerCategory == "science" && q.category == "Science" ||
                                lowerCategory == "history" && q.category == "History" ||
                                lowerCategory == "geography" && q.category == "Geography" ||
                                lowerCategory == "programming" && q.category == "Programming" ||
                                lowerCategory == "math" && q.category == "Math" ||
                                lowerCategory == "entertainment" && q.category == "Entertainment");
            
            if (categoryMatch && q.difficulty <= difficulty) {
                filteredQuestions.push_back(q);
            }
        }
        
        // If not enough questions, use all questions of that difficulty
        if (filteredQuestions.size() < static_cast<size_t>(numQuestions)) {
            filteredQuestions.clear();
            for (const auto& q : questions) {
                if (q.difficulty <= difficulty) {
                    filteredQuestions.push_back(q);
                }
            }
        }
        
        // Shuffle and select questions
        std::srand(std::time(0));
        std::random_shuffle(filteredQuestions.begin(), filteredQuestions.end());
        
        currentQuiz.clear();
        totalQuestions = std::min(numQuestions, static_cast<int>(filteredQuestions.size()));
        for (int i = 0; i < totalQuestions; ++i) {
            currentQuiz.push_back(filteredQuestions[i]);
        }
        
        std::cout << "\n✅ Quiz ready! " << totalQuestions << " questions selected." << std::endl;
        std::cout << "📝 Category: " << (category == "all" ? "Mixed" : category) 
                  << " | Difficulty: " << (difficulty == 1 ? "Easy" : difficulty == 2 ? "Medium" : "Hard") << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
    }

    void askQuestion(const Question& q, int questionNumber) {
        std::cout << "\n❓ Question " << questionNumber << "/" << totalQuestions << " (" << q.category << " - " 
                  << (q.difficulty == 1 ? "Easy" : q.difficulty == 2 ? "Medium" : "Hard") << ")" << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
        std::cout << q.question << std::endl;
        
        for (const auto& option : q.options) {
            std::cout << option << std::endl;
        }
        
        char answer;
        std::cout << "\nYour answer (A, B, C, or D): ";
        std::cin >> answer;
        answer = std::toupper(answer);
        
        if (answer == q.correctAnswer) {
            std::cout << "🎉 CORRECT! +" << (q.difficulty * 10) << " points!" << std::endl;
            score += q.difficulty * 10;
        } else {
            std::cout << "❌ INCORRECT! The correct answer was " << q.correctAnswer << "." << std::endl;
            std::cout << "💡 " << getExplanation(q) << std::endl;
        }
        
        std::cout << "Current Score: " << score << "/" << (questionNumber * 30) << " (Max possible)" << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
    }

    std::string getExplanation(const Question& q) {
        // Simple explanations for some questions
        if (q.question.find("chemical symbol for gold") != std::string::npos) {
            return "Au comes from the Latin word 'aurum' meaning gold.";
        } else if (q.question.find("Red Planet") != std::string::npos) {
            return "Mars appears red due to iron oxide (rust) on its surface.";
        } else if (q.question.find("C++ stand for") != std::string::npos) {
            return "C++ was originally called 'C with Classes' before being renamed.";
        } else if (q.question.find("default access specifier") != std::string::npos) {
            return "In C++ classes, members are private by default unless specified otherwise.";
        } else if (q.question.find("speed of light") != std::string::npos) {
            return "The speed of light in vacuum is exactly 299,792,458 meters per second.";
        }
        return "Keep learning to improve your knowledge!";
    }

    void displayResults() {
        std::cout << "\n🎉🎉 QUIZ COMPLETE! 🎉🎉" << std::endl;
        std::cout << "================================================" << std::endl;
        std::cout << "👑 Player: " << playerName << std::endl;
        std::cout << "📊 Final Score: " << score << "/" << (totalQuestions * 30) << std::endl;
        
        double percentage = (static_cast<double>(score) / (totalQuestions * 30)) * 100;
        std::cout << "📈 Percentage: " << std::fixed << std::setprecision(1) << percentage << "%" << std::endl;
        
        // Give rating based on score
        if (percentage >= 90) {
            std::cout << "🏆 Rating: QUIZ CHAMPION! Outstanding performance!" << std::endl;
        } else if (percentage >= 75) {
            std::cout << "🥈 Rating: Excellent! Very knowledgeable!" << std::endl;
        } else if (percentage >= 60) {
            std::cout << "🥉 Rating: Good job! Solid knowledge base!" << std::endl;
        } else if (percentage >= 40) {
            std::cout << "⭐ Rating: Not bad! Keep learning and practicing!" << std::endl;
        } else {
            std::cout << "💪 Rating: Beginner level - great start! More studying needed!" << std::endl;
        }
        
        std::cout << "\n💡 Learning Tips:" << std::endl;
        std::cout << "   • Review the questions you got wrong" << std::endl;
        std::cout << "   • Focus on your weaker categories" << std::endl;
        std::cout << "   • Practice regularly to improve" << std::endl;
        std::cout << "   • Consider studying one category at a time" << std::endl;
        
        std::cout << "================================================" << std::endl;
    }

    void play() {
        displayWelcome();
        getPlayerName();
        setupQuiz();
        
        std::cout << "\n🚀 Let's start the quiz! Good luck, " << playerName << "!" << std::endl;
        std::cout << "================================================" << std::endl;
        
        for (int i = 0; i < totalQuestions; ++i) {
            askQuestion(currentQuiz[i], i + 1);
            std::cout << "\nPress Enter to continue to the next question...";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cin.get();
        }
        
        displayResults();
    }
};

int main() {
    std::cout << "🎯 Welcome to the C++ Quiz Game!" << std::endl;
    std::cout << "💡 This is a self-contained quiz game - no APIs needed!" << std::endl;
    std::cout << "🎮 Perfect for learning C++ concepts and having fun!" << std::endl;
    std::cout << "────────────────────────────────────────────────" << std::endl;
    
    QuizGame game;
    game.play();
    
    std::cout << "\n👋 Thanks for playing the Quiz Game!" << std::endl;
    std::cout << "📚 Remember: Learning is a journey, not a destination!" << std::endl;
    std::cout << "✨ Keep coding and keep learning!" << std::endl;
    
    return 0;
}
