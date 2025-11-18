#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <cmath>

// Function to display welcome message
void displayWelcome() {
    std::cout << "💱💰 ADVANCED BIDIRECTIONAL CURRENCY CONVERTER 💰💱" << std::endl;
    std::cout << "=========================================================" << std::endl;
    std::cout << "🌍 Convert in BOTH directions between major currencies" << std::endl;
    std::cout << "🔄 Full two-way conversion support" << std::endl;
    std::cout << "📊 Real-time exchange rates (approximate)" << std::endl;
    std::cout << "✨ USD, EUR, AED, BYN, LBP with reverse conversions" << std::endl;
    std::cout << "=========================================================" << std::endl << std::endl;
}

// Function to display available currencies
void displayCurrencies() {
    std::cout << "📜 AVAILABLE CURRENCIES:" << std::endl;
    std::cout << "───────────────────────────────────────────────────────────" << std::endl;
    std::cout << "🇺🇸 USD - US Dollar (United States)" << std::endl;
    std::cout << "🇪🇺 EUR - Euro (European Union)" << std::endl;
    std::cout << "🇦🇪 AED - UAE Dirham (United Arab Emirates)" << std::endl;
    std::cout << "🇧🇾 BYN - Belarusian Ruble (Belarus)" << std::endl;
    std::cout << "🇱🇧 LBP - Lebanese Pound (Lebanon)" << std::endl;
    std::cout << "───────────────────────────────────────────────────────────" << std::endl << std::endl;
}

// Function to get menu choice with validation
int getMenuChoice() {
    int choice;
    std::cout << "\n📋 MAIN MENU:" << std::endl;
    std::cout << "───────────────────────────────────────────────────────────" << std::endl;
    std::cout << "1. USD ↔ EUR (US Dollar ↔ Euro)" << std::endl;
    std::cout << "2. AED ↔ USD (UAE Dirham ↔ US Dollar)" << std::endl;
    std::cout << "3. BYN ↔ USD (Belarusian Ruble ↔ US Dollar)" << std::endl;
    std::cout << "4. LBP ↔ USD (Lebanese Pound ↔ US Dollar)" << std::endl;
    std::cout << "5. LBP ↔ BYN (Lebanese Pound ↔ Belarusian Ruble)" << std::endl;
    std::cout << "6. Exit Program" << std::endl;
    std::cout << "───────────────────────────────────────────────────────────" << std::endl;
    std::cout << "Enter your choice (1-6): ";
    
    // Input validation
    while (!(std::cin >> choice) || choice < 1 || choice > 6) {
        std::cout << "❌ Invalid input! Please enter a number between 1 and 6: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    return choice;
}

// Function to get conversion direction
int getConversionDirection(const std::string& currency1, const std::string& currency2) {
    int direction;
    std::cout << "\n🔄 CONVERSION DIRECTION:" << std::endl;
    std::cout << "───────────────────────────────────────────────────────────" << std::endl;
    std::cout << "1. " << currency1 << " → " << currency2 << std::endl;
    std::cout << "2. " << currency2 << " → " << currency1 << std::endl;
    std::cout << "───────────────────────────────────────────────────────────" << std::endl;
    std::cout << "Enter direction (1-2): ";
    
    while (!(std::cin >> direction) || direction < 1 || direction > 2) {
        std::cout << "❌ Invalid direction! Please enter 1 or 2: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    return direction;
}

// Function to get amount with validation
double getAmount(const std::string& currencyCode, const std::string& currencyName) {
    double amount;
    std::cout << "💰 Enter amount in " << currencyName << " (" << currencyCode << "): ";
    
    while (!(std::cin >> amount) || amount <= 0) {
        std::cout << "❌ Invalid amount! Please enter a positive number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    return amount;
}

// Function to display conversion result with proper formatting
void displayResult(double amount, const std::string& fromCode, const std::string& fromName,
                   double result, const std::string& toCode, const std::string& toName,
                   double rate, bool reverse = false) {
    
    std::cout << std::fixed;
    std::cout << "\n✅ CONVERSION RESULT:" << std::endl;
    std::cout << "───────────────────────────────────────────────────────────" << std::endl;
    
    if (reverse) {
        std::cout << amount << " " << fromCode << " (" << fromName << ")" << std::endl;
        std::cout << "= " << result << " " << toCode << " (" << toName << ")" << std::endl;
        std::cout << "Rate: 1 " << toCode << " = " << rate << " " << fromCode << std::endl;
    } else {
        std::cout << amount << " " << fromCode << " (" << fromName << ")" << std::endl;
        std::cout << "= " << result << " " << toCode << " (" << toName << ")" << std::endl;
        std::cout << "Rate: 1 " << fromCode << " = " << rate << " " << toCode << std::endl;
    }
    
    std::cout << "───────────────────────────────────────────────────────────" << std::endl;
}

// Function to format large numbers with commas
std::string formatNumber(double number) {
    if (number < 1000) return std::to_string(number);
    
    std::string result;
    int count = 0;
    while (number > 0) {
        if (count > 0 && count % 3 == 0) {
            result = "," + result;
        }
        result = char('0' + int(fmod(number, 10))) + result;
        number /= 10;
        count++;
    }
    return result;
}

int main() {
    // Current exchange rates (approximate - update as needed)
    const double USD_TO_EUR = 0.93;      // 1 USD = 0.93 EUR
    const double EUR_TO_USD = 1.0 / USD_TO_EUR;  // 1 EUR = 1.075 USD
    
    const double AED_TO_USD = 0.27;      // 1 AED = 0.27 USD
    const double USD_TO_AED = 1.0 / AED_TO_USD;  // 1 USD = 3.70 AED
    
    const double BYN_TO_USD = 0.32;      // 1 BYN = 0.32 USD
    const double USD_TO_BYN = 1.0 / BYN_TO_USD;  // 1 USD = 3.125 BYN
    
    const double LBP_TO_USD = 0.000067;   // 1 LBP = 0.000067 USD (updated for hyperinflation)
    const double USD_TO_LBP = 1.0 / LBP_TO_USD;  // 1 USD = 14,925 LBP
    
    // Calculate cross rates
    const double LBP_TO_BYN = LBP_TO_USD * USD_TO_BYN;  // 1 LBP = ? BYN
    const double BYN_TO_LBP = 1.0 / LBP_TO_BYN;         // 1 BYN = ? LBP
    
    displayWelcome();
    displayCurrencies();
    
    int choice;
    do {
        choice = getMenuChoice();
        
        if (choice == 6) {
            std::cout << "\n👋 THANK YOU FOR USING THE ADVANCED CURRENCY CONVERTER!" << std::endl;
            std::cout << "🌟 Have a wonderful day! 💫" << std::endl;
            break;
        }
        
        double amount, result;
        int direction;
        
        switch(choice) {
            case 1: // USD ↔ EUR
                direction = getConversionDirection("USD", "EUR");
                if (direction == 1) { // USD to EUR
                    amount = getAmount("USD", "US Dollar");
                    result = amount * USD_TO_EUR;
                    displayResult(amount, "USD", "US Dollar", result, "EUR", "Euro", USD_TO_EUR);
                    std::cout << "💡 Fact: The Euro was introduced in 1999 as an accounting currency!" << std::endl;
                } else { // EUR to USD
                    amount = getAmount("EUR", "Euro");
                    result = amount * EUR_TO_USD;
                    displayResult(amount, "EUR", "Euro", result, "USD", "US Dollar", EUR_TO_USD, true);
                    std::cout << "💡 Fact: The US Dollar is the world's primary reserve currency!" << std::endl;
                }
                break;
                
            case 2: // AED ↔ USD
                direction = getConversionDirection("AED", "USD");
                if (direction == 1) { // AED to USD
                    amount = getAmount("AED", "UAE Dirham");
                    result = amount * AED_TO_USD;
                    displayResult(amount, "AED", "UAE Dirham", result, "USD", "US Dollar", AED_TO_USD);
                    std::cout << "💡 Fact: UAE Dirham is pegged to the US Dollar at 3.67 AED = 1 USD!" << std::endl;
                } else { // USD to AED
                    amount = getAmount("USD", "US Dollar");
                    result = amount * USD_TO_AED;
                    displayResult(amount, "USD", "US Dollar", result, "AED", "UAE Dirham", USD_TO_AED, true);
                    std::cout << "💡 Fact: Dubai uses the Dirham and is a major global financial hub!" << std::endl;
                }
                break;
                
            case 3: // BYN ↔ USD
                direction = getConversionDirection("BYN", "USD");
                if (direction == 1) { // BYN to USD
                    amount = getAmount("BYN", "Belarusian Ruble");
                    result = amount * BYN_TO_USD;
                    displayResult(amount, "BYN", "Belarusian Ruble", result, "USD", "US Dollar", BYN_TO_USD);
                    std::cout << "💡 Fact: Belarus has a planned economy with significant state control!" << std::endl;
                } else { // USD to BYN
                    amount = getAmount("USD", "US Dollar");
                    result = amount * USD_TO_BYN;
                    displayResult(amount, "USD", "US Dollar", result, "BYN", "Belarusian Ruble", USD_TO_BYN, true);
                    std::cout << "💡 Fact: Minsk is the capital and largest city of Belarus!" << std::endl;
                }
                break;
                
            case 4: // LBP ↔ USD
                direction = getConversionDirection("LBP", "USD");
                if (direction == 1) { // LBP to USD
                    amount = getAmount("LBP", "Lebanese Pound");
                    result = amount * LBP_TO_USD;
                    displayResult(amount, "LBP", "Lebanese Pound", result, "USD", "US Dollar", LBP_TO_USD);
                    std::cout << "💡 Fact: Lebanon has experienced severe hyperinflation since 2019!" << std::endl;
                } else { // USD to LBP
                    amount = getAmount("USD", "US Dollar");
                    result = amount * USD_TO_LBP;
                    displayResult(amount, "USD", "US Dollar", result, "LBP", "Lebanese Pound", USD_TO_LBP, true);
                    std::cout << "💡 Fact: Beirut is known as the 'Paris of the Middle East'!" << std::endl;
                }
                break;
                
            case 5: // LBP ↔ BYN
                direction = getConversionDirection("LBP", "BYN");
                if (direction == 1) { // LBP to BYN
                    amount = getAmount("LBP", "Lebanese Pound");
                    result = amount * LBP_TO_BYN;
                    displayResult(amount, "LBP", "Lebanese Pound", result, "BYN", "Belarusian Ruble", LBP_TO_BYN);
                    std::cout << "💡 Fact: This shows the dramatic difference in currency values!" << std::endl;
                } else { // BYN to LBP
                    amount = getAmount("BYN", "Belarusian Ruble");
                    result = amount * BYN_TO_LBP;
                    displayResult(amount, "BYN", "Belarusian Ruble", result, "LBP", "Lebanese Pound", BYN_TO_LBP, true);
                    std::cout << "💡 Fact: Currency values reflect economic stability and inflation rates!" << std::endl;
                }
                break;
        }
        
        std::cout << "\n" << std::string(65, '=') << std::endl;
        
    } while (choice != 6);
    
    return 0;
}
