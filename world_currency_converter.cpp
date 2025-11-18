#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

// Currency structure to hold all currency data
struct Currency {
    std::string code;
    std::string name;
    std::string symbol;
    double rateToUSD; // How much 1 unit of this currency is worth in USD
};

class CurrencyConverter {
private:
    std::vector<Currency> currencies;
    std::map<std::string, size_t> currencyIndex; // For fast lookup by code

public:
    CurrencyConverter() {
        initializeCurrencies();
    }

    void initializeCurrencies() {
        // Major world currencies with approximate rates (update as needed)
        currencies = {
            {"USD", "US Dollar", "$", 1.0000},
            {"EUR", "Euro", "€", 0.9300},
            {"GBP", "British Pound", "£", 0.7900},
            {"JPY", "Japanese Yen", "¥", 151.5000},
            {"AUD", "Australian Dollar", "A$", 1.5200},
            {"CAD", "Canadian Dollar", "C$", 1.3600},
            {"CHF", "Swiss Franc", "CHF", 0.8900},
            {"CNY", "Chinese Yuan", "¥", 7.2500},
            {"SEK", "Swedish Krona", "kr", 10.5000},
            {"NZD", "New Zealand Dollar", "NZ$", 1.6400},
            {"BRL", "Brazilian Real", "R$", 5.1500},
            {"INR", "Indian Rupee", "₹", 83.1000},
            {"RUB", "Russian Ruble", "₽", 91.5000},
            {"SGD", "Singapore Dollar", "S$", 1.3400},
            {"HKD", "Hong Kong Dollar", "HK$", 7.8200},
            {"KRW", "South Korean Won", "₩", 1345.0000},
            {"AED", "UAE Dirham", "د.إ", 3.6700},
            {"SAR", "Saudi Riyal", "ر.س", 3.7500},
            {"TRY", "Turkish Lira", "₺", 32.1500},
            {"ZAR", "South African Rand", "R", 18.3000},
            {"MXN", "Mexican Peso", "MX$", 16.8000},
            {"THB", "Thai Baht", "฿", 35.8000},
            {"PHP", "Philippine Peso", "₱", 56.2000},
            {"IDR", "Indonesian Rupiah", "Rp", 15850.0000},
            {"MYR", "Malaysian Ringgit", "RM", 4.7000},
            {"QAR", "Qatari Riyal", "ر.ق", 3.6400},
            {"EGP", "Egyptian Pound", "ج.م", 30.9000},
            {"NGN", "Nigerian Naira", "₦", 1530.0000},
            {"KES", "Kenyan Shilling", "KSh", 129.5000},
            {"ARS", "Argentine Peso", "$", 865.0000},
            {"CLP", "Chilean Peso", "$", 945.0000},
            {"COP", "Colombian Peso", "$", 3950.0000},
            {"PEN", "Peruvian Sol", "S/.", 3.7300},
            {"UYU", "Uruguayan Peso", "$U", 38.8000},
            {"PYG", "Paraguayan Guarani", "₲", 7450.0000},
            {"BOB", "Bolivian Boliviano", "Bs.", 6.9100},
            {"DOP", "Dominican Peso", "RD$", 58.7000},
            {"JMD", "Jamaican Dollar", "J$", 156.5000},
            {"TTD", "Trinidad and Tobago Dollar", "TT$", 6.8000},
            {"BBD", "Barbadian Dollar", "Bds$", 2.0000},
            {"BSD", "Bahamian Dollar", "B$", 1.0000},
            {"BZD", "Belize Dollar", "BZ$", 2.0000},
            {"GYD", "Guyanaese Dollar", "G$", 209.0000}, // Guyana
            {"SRD", "Surinamese Dollar", "Sr$", 38.3000}, // Suriname
            {"AWG", "Aruban Florin", "Afl.", 1.8000},
            {"ANG", "Netherlands Antillean Guilder", "ƒ", 1.7900},
            {"XCD", "East Caribbean Dollar", "EC$", 2.7000},
            {"BMD", "Bermudian Dollar", "BD$", 1.0000},
            {"KYD", "Cayman Islands Dollar", "CI$", 0.8200},
            {"FKP", "Falkland Islands Pound", "£", 0.7900},
            {"GIP", "Gibraltar Pound", "£", 0.7900},
            {"GGP", "Guernsey Pound", "£", 0.7900},
            {"JEP", "Jersey Pound", "£", 0.7900},
            {"IMP", "Isle of Man Pound", "£", 0.7900},
            {"SHP", "Saint Helena Pound", "£", 0.7900},
            {"TVD", "Tuvaluan Dollar", "A$", 1.5200},
            {"WST", "Samoan Tala", "WS$", 2.7500},
            {"TOP", "Tongan Paʻanga", "T$", 2.3500},
            {"FJD", "Fijian Dollar", "FJ$", 2.2500},
            {"PGK", "Papua New Guinean Kina", "K", 3.8000},
            {"VUV", "Vanuatu Vatu", "VT", 120.5000},
            {"SBD", "Solomon Islands Dollar", "SI$", 8.4000},
            {"KID", "Kiribati Dollar", "A$", 1.5200},
            {"AUD", "Australian Dollar", "A$", 1.5200},
            {"NZD", "New Zealand Dollar", "NZ$", 1.6400},
            {"XPF", "CFP Franc", "₣", 109.0000},
            {"XAF", "Central African CFA Franc", "FCFA", 606.0000},
            {"XOF", "West African CFA Franc", "CFA", 606.0000},
            {"CDF", "Congolese Franc", "FC", 2700.0000},
            {"DJF", "Djiboutian Franc", "Fdj", 177.7000},
            {"ERN", "Eritrean Nakfa", "Nfk", 15.0000},
            {"ETB", "Ethiopian Birr", "Br", 56.8000},
            {"GHS", "Ghanaian Cedi", "GH₵", 14.8000},
            {"GMD", "Gambian Dalasi", "D", 67.5000},
            {"GNF", "Guinean Franc", "FG", 8570.0000},
            {"LRD", "Liberian Dollar", "L$", 192.0000},
            {"LYD", "Libyan Dinar", "ل.د", 4.8200},
            {"MAD", "Moroccan Dirham", "د.م.", 9.9500},
            {"MRU", "Mauritanian Ouguiya", "UM", 39.8000},
            {"MZN", "Mozambican Metical", "MT", 63.9000},
            {"RWF", "Rwandan Franc", "FRw", 1285.0000},
            {"SCR", "Seychellois Rupee", "SR", 13.3000},
            {"SDG", "Sudanese Pound", "ج.س.", 600.0000},
            {"SOS", "Somali Shilling", "Sh.so.", 570.0000},
            {"STD", "São Tomé and Príncipe Dobra", "Db", 30500.0000},
            {"SZL", "Swazi Lilangeni", "E", 18.3000},
            {"TZS", "Tanzanian Shilling", "TSh", 2580.0000},
            {"UGX", "Ugandan Shilling", "USh", 3770.0000},
            {"YER", "Yemeni Rial", "﷼", 250.0000},
            {"ZMW", "Zambian Kwacha", "ZK", 26.5000},
            {"BYN", "Belarusian Ruble", "Br", 3.2500},
            {"BGN", "Bulgarian Lev", "лв", 1.8000},
            {"HRK", "Croatian Kuna", "kn", 7.0000},
            {"CZK", "Czech Koruna", "Kč", 23.0000},
            {"DKK", "Danish Krone", "kr", 6.9000},
            {"HUF", "Hungarian Forint", "Ft", 358.0000},
            {"ISK", "Icelandic Króna", "kr", 138.0000},
            {"MDL", "Moldovan Leu", "L", 17.8000},
            {"PLN", "Polish Złoty", "zł", 4.0000},
            {"RON", "Romanian Leu", "lei", 4.6000},
            {"RSD", "Serbian Dinar", "дин.", 108.0000},
            {"UAH", "Ukrainian Hryvnia", "₴", 39.5000},
            {"AMD", "Armenian Dram", "֏", 388.0000},
            {"AZN", "Azerbaijani Manat", "₼", 1.7000},
            {"GEL", "Georgian Lari", "₾", 2.6800},
            {"KZT", "Kazakhstani Tenge", "₸", 447.0000},
            {"KGS", "Kyrgyzstani Som", "с", 89.5000},
            {"TJS", "Tajikistani Somoni", "ЅМ", 10.9000},
            {"TMT", "Turkmenistan Manat", "m", 3.5000},
            {"UZS", "Uzbekistani Som", "so'm", 12850.0000},
            {"BHD", "Bahraini Dinar", ".د.ب", 0.3760},
            {"IQD", "Iraqi Dinar", "ع.د", 1310.0000},
            {"JOD", "Jordanian Dinar", "د.أ", 0.7090},
            {"KWD", "Kuwaiti Dinar", "د.ك", 0.3070},
            {"OMR", "Omani Rial", "ر.ع.", 0.3850},
            {"LBP", "Lebanese Pound", "ل.ل", 15000.0000},
            {"IRR", "Iranian Rial", "﷼", 42000.0000}
        };

        // Build index for fast lookup
        for (size_t i = 0; i < currencies.size(); ++i) {
            currencyIndex[currencies[i].code] = i;
            // Also index by lowercase for case-insensitive search
            std::string lowerCode = currencies[i].code;
            std::transform(lowerCode.begin(), lowerCode.end(), lowerCode.begin(), ::tolower);
            currencyIndex[lowerCode] = i;
        }
    }

    void displayWelcome() {
        std::cout << "🌍✨ ULTIMATE WORLD CURRENCY CONVERTER ✨🌍" << std::endl;
        std::cout << "================================================" << std::endl;
        std::cout << "💰 Convert between ANY of " << currencies.size() << " world currencies!" << std::endl;
        std::cout << "🔄 Bidirectional conversions supported" << std::endl;
        std::cout << "📊 Approximate rates (for educational purposes)" << std::endl;
        std::cout << "🚀 Search by currency code or name" << std::endl;
        std::cout << "================================================" << std::endl << std::endl;
    }

    void displayCurrencyList() {
        std::cout << "\n📜 AVAILABLE CURRENCIES (" << currencies.size() << " total):" << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
        std::cout << std::left << std::setw(6) << "Code" 
                  << std::setw(30) << "Name" 
                  << std::setw(8) << "Symbol" 
                  << "Rate to USD" << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
        
        // Display first 20 currencies (too many to show all)
        size_t displayCount = std::min(size_t(20), currencies.size());
        for (size_t i = 0; i < displayCount; ++i) {
            const Currency& curr = currencies[i];
            std::cout << std::left 
                      << std::setw(6) << curr.code 
                      << std::setw(30) << curr.name 
                      << std::setw(8) << curr.symbol 
                      << std::fixed << std::setprecision(4) << curr.rateToUSD << std::endl;
        }
        
        if (currencies.size() > 20) {
            std::cout << "..." << std::endl;
            std::cout << "(Displaying first 20 of " << currencies.size() << " currencies)" << std::endl;
            std::cout << "💡 Use search to find specific currencies!" << std::endl;
        }
        std::cout << "────────────────────────────────────────────────" << std::endl;
    }

    void searchCurrency() {
        std::string searchTerm;
        std::cout << "\n🔍 SEARCH FOR CURRENCY:" << std::endl;
        std::cout << "Enter currency code (e.g., USD, EUR) or name keyword: ";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(std::cin, searchTerm);
        
        if (searchTerm.empty()) {
            std::cout << "❌ Empty search term!" << std::endl;
            return;
        }
        
        // Convert search term to lowercase for case-insensitive search
        std::string lowerSearch = searchTerm;
        std::transform(lowerSearch.begin(), lowerSearch.end(), lowerSearch.begin(), ::tolower);
        
        std::vector<Currency> matches;
        
        // Search by code first (exact match on code or case-insensitive)
        if (currencyIndex.find(searchTerm) != currencyIndex.end() || 
            currencyIndex.find(lowerSearch) != currencyIndex.end()) {
            size_t idx = currencyIndex.find(searchTerm) != currencyIndex.end() ? 
                         currencyIndex[searchTerm] : currencyIndex[lowerSearch];
            matches.push_back(currencies[idx]);
        } else {
            // Search by name (case-insensitive substring match)
            for (const auto& curr : currencies) {
                std::string lowerName = curr.name;
                std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);
                if (lowerName.find(lowerSearch) != std::string::npos) {
                    matches.push_back(curr);
                }
            }
        }
        
        if (matches.empty()) {
            std::cout << "❌ No currencies found matching '" << searchTerm << "'" << std::endl;
            return;
        }
        
        std::cout << "\n✅ FOUND " << matches.size() << " MATCH(ES):" << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
        std::cout << std::left << std::setw(6) << "Code" 
                  << std::setw(30) << "Name" 
                  << std::setw(8) << "Symbol" 
                  << "Rate to USD" << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
        
        for (const auto& curr : matches) {
            std::cout << std::left 
                      << std::setw(6) << curr.code 
                      << std::setw(30) << curr.name 
                      << std::setw(8) << curr.symbol 
                      << std::fixed << std::setprecision(4) << curr.rateToUSD << std::endl;
        }
        std::cout << "────────────────────────────────────────────────" << std::endl;
    }

    bool convertCurrency() {
        std::string fromCode, toCode;
        double amount;
        
        std::cout << "\n💱 CURRENCY CONVERSION" << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
        
        // Get from currency
        std::cout << "Enter FROM currency code (e.g., USD): ";
        std::cin >> fromCode;
        std::transform(fromCode.begin(), fromCode.end(), fromCode.begin(), ::toupper);
        
        if (currencyIndex.find(fromCode) == currencyIndex.end()) {
            std::cout << "❌ Invalid FROM currency code: " << fromCode << std::endl;
            return false;
        }
        
        // Get to currency
        std::cout << "Enter TO currency code (e.g., EUR): ";
        std::cin >> toCode;
        std::transform(toCode.begin(), toCode.end(), toCode.begin(), ::toupper);
        
        if (currencyIndex.find(toCode) == currencyIndex.end()) {
            std::cout << "❌ Invalid TO currency code: " << toCode << std::endl;
            return false;
        }
        
        // Get amount
        std::cout << "Enter amount: ";
        if (!(std::cin >> amount) || amount <= 0) {
            std::cout << "❌ Invalid amount! Must be positive number." << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return false;
        }
        
        // Get currency indices
        size_t fromIdx = currencyIndex[fromCode];
        size_t toIdx = currencyIndex[toCode];
        
        const Currency& fromCurr = currencies[fromIdx];
        const Currency& toCurr = currencies[toIdx];
        
        // Convert: amount in fromCurr → USD → toCurr
        double amountInUSD = amount * fromCurr.rateToUSD;
        double result = amountInUSD / toCurr.rateToUSD;
        
        // Display result with proper formatting
        std::cout << "\n✅ CONVERSION RESULT" << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
        std::cout << std::fixed;
        
        if (result < 0.01 || result > 1000000) {
            std::cout << std::setprecision(6);
        } else {
            std::cout << std::setprecision(2);
        }
        
        std::cout << amount << " " << fromCurr.code << " (" << fromCurr.name << ")" << std::endl;
        std::cout << "= " << result << " " << toCurr.code << " (" << toCurr.name << ")" << std::endl;
        
        // Show exchange rate
        double exchangeRate = fromCurr.rateToUSD / toCurr.rateToUSD;
        std::cout << "Exchange Rate: 1 " << fromCurr.code << " = " << std::fixed << std::setprecision(6) 
                  << exchangeRate << " " << toCurr.code << std::endl;
        
        std::cout << "────────────────────────────────────────────────" << std::endl;
        
        // Fun fact based on the currencies
        if (fromCurr.code == "JPY" || toCurr.code == "JPY") {
            std::cout << "💡 Fun Fact: The Japanese Yen is the third most traded currency worldwide!" << std::endl;
        } else if (fromCurr.code == "BTC" || toCurr.code == "BTC") {
            std::cout << "💡 Fun Fact: Bitcoin was created in 2009 as the first decentralized cryptocurrency!" << std::endl;
        } else if (fromCurr.code == "USD" || toCurr.code == "USD") {
            std::cout << "💡 Fun Fact: The US Dollar is the world's primary reserve currency!" << std::endl;
        } else if (fromCurr.code == "EUR" || toCurr.code == "EUR") {
            std::cout << "💡 Fun Fact: The Euro is used by 19 European countries!" << std::endl;
        }
        
        return true;
    }

    void displayMainMenu() {
        int choice;
        do {
            std::cout << "\n📋 MAIN MENU" << std::endl;
            std::cout << "────────────────────────────────────────────────" << std::endl;
            std::cout << "1. Convert Currency" << std::endl;
            std::cout << "2. Search Currency" << std::endl;
            std::cout << "3. View Currency List" << std::endl;
            std::cout << "4. Exit Program" << std::endl;
            std::cout << "────────────────────────────────────────────────" << std::endl;
            std::cout << "Enter your choice (1-4): ";
            
            if (!(std::cin >> choice) || choice < 1 || choice > 4) {
                std::cout << "❌ Invalid choice! Please enter 1-4." << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            
            switch(choice) {
                case 1:
                    convertCurrency();
                    break;
                case 2:
                    searchCurrency();
                    break;
                case 3:
                    displayCurrencyList();
                    break;
                case 4:
                    std::cout << "\n👋 THANK YOU FOR USING THE WORLD CURRENCY CONVERTER!" << std::endl;
                    std::cout << "🌟 Have a wonderful global journey! ✈️" << std::endl;
                    break;
            }
            
        } while (choice != 4);
    }
};

int main() {
    CurrencyConverter converter;
    converter.displayWelcome();
    converter.displayCurrencyList();
    converter.displayMainMenu();
    return 0;
}
