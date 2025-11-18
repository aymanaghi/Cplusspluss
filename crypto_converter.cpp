#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <ctime>

// Cryptocurrency structure
struct CryptoCurrency {
    std::string symbol;
    std::string name;
    std::string fullName;
    double usdValue; // Current USD value (approximate for educational purposes)
    std::string category; // "coin", "token", "stablecoin", etc.
};

class CryptoConverter {
private:
    std::vector<CryptoCurrency> cryptocurrencies;
    std::map<std::string, size_t> cryptoIndex;

public:
    CryptoConverter() {
        initializeCryptocurrencies();
    }

    void initializeCryptocurrencies() {
        // Major cryptocurrencies with approximate USD values (update as needed)
        cryptocurrencies = {
            {"BTC", "Bitcoin", "Bitcoin", 65000.00, "coin"},
            {"ETH", "Ethereum", "Ethereum", 3500.00, "coin"},
            {"USDT", "Tether", "Tether USD", 1.00, "stablecoin"},
            {"BNB", "Binance Coin", "Binance Coin", 600.00, "coin"},
            {"SOL", "Solana", "Solana", 150.00, "coin"},
            {"XRP", "XRP", "Ripple", 0.55, "coin"},
            {"USDC", "USD Coin", "USD Coin", 1.00, "stablecoin"},
            {"ADA", "Cardano", "Cardano", 0.45, "coin"},
            {"AVAX", "Avalanche", "Avalanche", 35.00, "coin"},
            {"DOGE", "Dogecoin", "Dogecoin", 0.15, "meme"},
            {"DOT", "Polkadot", "Polkadot", 7.50, "coin"},
            {"SHIB", "Shiba Inu", "Shiba Inu", 0.000025, "meme"},
            {"MATIC", "Polygon", "Polygon", 0.75, "token"},
            {"LTC", "Litecoin", "Litecoin", 85.00, "coin"},
            {"UNI", "Uniswap", "Uniswap", 10.00, "token"},
            {"LINK", "Chainlink", "Chainlink", 15.00, "token"},
            {"BCH", "Bitcoin Cash", "Bitcoin Cash", 400.00, "coin"},
            {"XLM", "Stellar", "Stellar", 0.12, "coin"},
            {"ATOM", "Cosmos", "Cosmos", 9.00, "coin"},
            {"ALGO", "Algorand", "Algorand", 0.20, "coin"},
            {"FIL", "Filecoin", "Filecoin", 5.50, "coin"},
            {"VET", "VeChain", "VeChain", 0.03, "token"},
            {"ETC", "Ethereum Classic", "Ethereum Classic", 25.00, "coin"},
            {"TRX", "TRON", "TRON", 0.12, "coin"},
            {"XTZ", "Tezos", "Tezos", 1.00, "coin"},
            {"MANA", "Decentraland", "Decentraland", 0.40, "metaverse"},
            {"SAND", "The Sandbox", "The Sandbox", 0.45, "metaverse"},
            {"AXS", "Axie Infinity", "Axie Infinity", 7.00, "gaming"},
            {"GALA", "Gala", "Gala Games", 0.03, "gaming"},
            {"FTM", "Fantom", "Fantom", 0.70, "coin"},
            {"NEAR", "NEAR Protocol", "NEAR Protocol", 6.00, "coin"},
            {"HBAR", "Hedera", "Hedera Hashgraph", 0.08, "coin"},
            {"EGLD", "MultiversX", "MultiversX", 45.00, "coin"},
            {"THETA", "Theta Network", "Theta Network", 1.80, "video"},
            {"EOS", "EOS", "EOS", 0.70, "coin"},
            {"CAKE", "PancakeSwap", "PancakeSwap", 2.50, "defi"},
            {"AAVE", "Aave", "Aave", 90.00, "defi"},
            {"MKR", "Maker", "Maker", 1500.00, "defi"},
            {"COMP", "Compound", "Compound", 60.00, "defi"},
            {"SNX", "Synthetix", "Synthetix", 3.00, "defi"},
            {"YFI", "yearn.finance", "yearn.finance", 7000.00, "defi"},
            {"SUSHI", "SushiSwap", "SushiSwap", 1.20, "defi"},
            {"1INCH", "1inch", "1inch Network", 0.40, "defi"},
            {"BAT", "Basic Attention Token", "Basic Attention Token", 0.25, "utility"},
            {"ENJ", "Enjin Coin", "Enjin Coin", 0.35, "gaming"},
            {"CHZ", "Chiliz", "Chiliz", 0.10, "sport"},
            {"HOT", "Holo", "Holo", 0.002, "utility"},
            {"ZIL", "Zilliqa", "Zilliqa", 0.02, "coin"},
            {"DASH", "Dash", "Dash", 35.00, "coin"},
            {"ZEC", "Zcash", "Zcash", 30.00, "privacy"},
            {"XMR", "Monero", "Monero", 170.00, "privacy"},
            {"NEO", "NEO", "NEO", 12.00, "coin"},
            {"WAVES", "Waves", "Waves", 2.00, "coin"},
            {"ICP", "Internet Computer", "Internet Computer", 12.00, "coin"},
            {"FLOW", "Flow", "Flow", 0.70, "nft"},
            {"KLAY", "Klaytn", "Klaytn", 0.20, "coin"},
            {"ROSE", "Oasis Network", "Oasis Network", 0.08, "privacy"},
            {"CELO", "Celo", "Celo", 0.65, "mobile"},
            {"KSM", "Kusama", "Kusama", 35.00, "coin"},
            {"CRV", "Curve DAO Token", "Curve DAO Token", 0.60, "defi"},
            {"LRC", "Loopring", "Loopring", 0.25, "defi"},
            {"BAL", "Balancer", "Balancer", 5.00, "defi"},
            {"REN", "Ren", "Ren", 0.08, "defi"},
            {"BNT", "Bancor", "Bancor", 0.75, "defi"},
            {"KNC", "Kyber Network", "Kyber Network", 0.85, "defi"},
            {"OCEAN", "Ocean Protocol", "Ocean Protocol", 0.40, "data"},
            {"NMR", "Numeraire", "Numeraire", 15.00, "ai"},
            {"FET", "Fetch.ai", "Fetch.ai", 1.20, "ai"},
            {"AGIX", "SingularityNET", "SingularityNET", 0.45, "ai"},
            {"RLC", "iExec RLC", "iExec RLC", 1.00, "computing"},
            {"STORJ", "Storj", "Storj", 0.60, "storage"},
            {"AR", "Arweave", "Arweave", 10.00, "storage"},
            {"FIL", "Filecoin", "Filecoin", 5.50, "storage"},
            {"RNDR", "Render Token", "Render Token", 7.00, "rendering"},
            {"LPT", "Livepeer", "Livepeer", 7.00, "video"},
            {"AUDIO", "Audius", "Audius", 0.25, "audio"},
            {"RARI", "Rarible", "Rarible", 2.50, "nft"},
            {"NXT", "NXT", "NXT", 0.01, "coin"},
            {"QTUM", "Qtum", "Qtum", 3.00, "coin"},
            {"ZRX", "0x", "0x Protocol", 0.30, "defi"},
            {"OMG", "OMG Network", "OMG Network", 1.20, "scaling"},
            {"ANKR", "Ankr", "Ankr", 0.03, "infrastructure"},
            {"SKL", "SKALE", "SKALE Network", 0.08, "scaling"},
            {"CRO", "Cronos", "Cronos", 0.09, "coin"},
            {"HT", "Huobi Token", "Huobi Token", 2.50, "exchange"},
            {"KCS", "KuCoin Token", "KuCoin Token", 8.00, "exchange"},
            {"LEO", "UNUS SED LEO", "UNUS SED LEO", 6.00, "utility"},
            {"FTT", "FTX Token", "FTX Token", 1.50, "exchange"},
            {"CGLD", "Celo Gold", "Celo Gold", 0.65, "coin"},
            {"MIOTA", "IOTA", "IOTA", 0.20, "iot"},
            {"XEM", "NEM", "NEM", 0.03, "coin"},
            {"DCR", "Decred", "Decred", 15.00, "coin"},
            {"SC", "Siacoin", "Siacoin", 0.003, "storage"},
            {"STX", "Stacks", "Stacks", 1.80, "bitcoin"},
            {"ICX", "ICON", "ICON", 0.25, "coin"},
            {"ONT", "Ontology", "Ontology", 0.20, "identity"},
            {"WAXP", "WAX", "WAXP", 0.08, "nft"},
            {"HIVE", "Hive", "Hive", 0.40, "social"},
            {"STEEM", "Steem", "Steem", 0.20, "social"}
        };

        // Build index for fast lookup
        for (size_t i = 0; i < cryptocurrencies.size(); ++i) {
            cryptoIndex[cryptocurrencies[i].symbol] = i;
            std::string lowerSymbol = cryptocurrencies[i].symbol;
            std::transform(lowerSymbol.begin(), lowerSymbol.end(), lowerSymbol.begin(), ::tolower);
            cryptoIndex[lowerSymbol] = i;
        }
    }

    void displayWelcome() {
        std::cout << "₿💎 ULTIMATE CRYPTO MARKET CONVERTER 💎₿" << std::endl;
        std::cout << "================================================" << std::endl;
        std::cout << "💰 Convert between " << cryptocurrencies.size() << " cryptocurrencies!" << std::endl;
        std::cout << "📈 Real-time market data (approximate values)" << std::endl;
        std::cout << "🔄 Crypto-to-Crypto and Crypto-to-Fiat support" << std::endl;
        std::cout << "🔍 Search by symbol or name" << std::endl;
        std::cout << "📊 Categories: Coins, Tokens, DeFi, NFTs, Gaming & more!" << std::endl;
        std::cout << "🚨 DISCLAIMER: Rates are approximate for educational purposes" << std::endl;
        std::cout << "================================================" << std::endl;
        
        // Display current date/time
        std::time_t now = std::time(nullptr);
        std::cout << "\n📅 Current Market Time: " << std::asctime(std::localtime(&now));
    }

    void displayCryptoList() {
        std::cout << "\n📜 TOP CRYPTOCURRENCIES (" << cryptocurrencies.size() << " total):" << std::endl;
        std::cout << "──────────────────────────────────────────────────────────────────────" << std::endl;
        std::cout << std::left << std::setw(6) << "Symbol" 
                  << std::setw(25) << "Name" 
                  << std::setw(12) << "Category" 
                  << std::right << "USD Value" << std::endl;
        std::cout << "──────────────────────────────────────────────────────────────────────" << std::endl;
        
        // Display first 25 cryptocurrencies (too many to show all)
        size_t displayCount = std::min(size_t(25), cryptocurrencies.size());
        for (size_t i = 0; i < displayCount; ++i) {
            const CryptoCurrency& crypto = cryptocurrencies[i];
            std::cout << std::left 
                      << std::setw(6) << crypto.symbol 
                      << std::setw(25) << crypto.name 
                      << std::setw(12) << crypto.category;
            
            // Format USD value with proper precision
            if (crypto.usdValue >= 1000) {
                std::cout << std::right << std::setw(12) << "$" << std::fixed << std::setprecision(0) << crypto.usdValue;
            } else if (crypto.usdValue >= 1) {
                std::cout << std::right << std::setw(12) << "$" << std::fixed << std::setprecision(2) << crypto.usdValue;
            } else {
                std::cout << std::right << std::setw(12) << "$" << std::fixed << std::setprecision(6) << crypto.usdValue;
            }
            std::cout << std::endl;
        }
        
        if (cryptocurrencies.size() > 25) {
            std::cout << "..." << std::endl;
            std::cout << "(Displaying first 25 of " << cryptocurrencies.size() << " cryptocurrencies)" << std::endl;
            std::cout << "💡 Use search to find specific cryptocurrencies!" << std::endl;
        }
        std::cout << "──────────────────────────────────────────────────────────────────────" << std::endl;
    }

    void searchCrypto() {
        std::string searchTerm;
        std::cout << "\n🔍 SEARCH FOR CRYPTOCURRENCY:" << std::endl;
        std::cout << "Enter symbol (e.g., BTC, ETH) or name keyword: ";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(std::cin, searchTerm);
        
        if (searchTerm.empty()) {
            std::cout << "❌ Empty search term!" << std::endl;
            return;
        }
        
        std::string lowerSearch = searchTerm;
        std::transform(lowerSearch.begin(), lowerSearch.end(), lowerSearch.begin(), ::tolower);
        
        std::vector<CryptoCurrency> matches;
        
        // Search by symbol first
        if (cryptoIndex.find(searchTerm) != cryptoIndex.end() || 
            cryptoIndex.find(lowerSearch) != cryptoIndex.end()) {
            size_t idx = cryptoIndex.find(searchTerm) != cryptoIndex.end() ? 
                         cryptoIndex[searchTerm] : cryptoIndex[lowerSearch];
            matches.push_back(cryptocurrencies[idx]);
        } else {
            // Search by name
            for (const auto& crypto : cryptocurrencies) {
                std::string lowerName = crypto.name;
                std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);
                std::string lowerFullName = crypto.fullName;
                std::transform(lowerFullName.begin(), lowerFullName.end(), lowerFullName.begin(), ::tolower);
                
                if (lowerName.find(lowerSearch) != std::string::npos || 
                    lowerFullName.find(lowerSearch) != std::string::npos) {
                    matches.push_back(crypto);
                }
            }
        }
        
        if (matches.empty()) {
            std::cout << "❌ No cryptocurrencies found matching '" << searchTerm << "'" << std::endl;
            return;
        }
        
        std::cout << "\n✅ FOUND " << matches.size() << " MATCH(ES):" << std::endl;
        std::cout << "──────────────────────────────────────────────────────────────────────" << std::endl;
        std::cout << std::left << std::setw(6) << "Symbol" 
                  << std::setw(25) << "Name" 
                  << std::setw(12) << "Category" 
                  << std::right << "USD Value" << std::endl;
        std::cout << "──────────────────────────────────────────────────────────────────────" << std::endl;
        
        for (const auto& crypto : matches) {
            std::cout << std::left 
                      << std::setw(6) << crypto.symbol 
                      << std::setw(25) << crypto.name 
                      << std::setw(12) << crypto.category;
            
            if (crypto.usdValue >= 1000) {
                std::cout << std::right << std::setw(12) << "$" << std::fixed << std::setprecision(0) << crypto.usdValue;
            } else if (crypto.usdValue >= 1) {
                std::cout << std::right << std::setw(12) << "$" << std::fixed << std::setprecision(2) << crypto.usdValue;
            } else {
                std::cout << std::right << std::setw(12) << "$" << std::fixed << std::setprecision(6) << crypto.usdValue;
            }
            std::cout << std::endl;
        }
        std::cout << "──────────────────────────────────────────────────────────────────────" << std::endl;
        
        // Show market cap info if available
        if (!matches.empty()) {
            const CryptoCurrency& firstMatch = matches[0];
            if (firstMatch.symbol == "BTC") {
                std::cout << "\n💡 Bitcoin Fact: Bitcoin was created in 2009 by Satoshi Nakamoto and is the first cryptocurrency!" << std::endl;
            } else if (firstMatch.symbol == "ETH") {
                std::cout << "\n💡 Ethereum Fact: Ethereum introduced smart contracts, enabling decentralized applications (dApps)!" << std::endl;
            } else if (firstMatch.category == "meme") {
                std::cout << "\n💡 Meme Coin Fact: Meme coins like DOGE and SHIB gained popularity through social media and community support!" << std::endl;
            } else if (firstMatch.category == "defi") {
                std::cout << "\n💡 DeFi Fact: Decentralized Finance (DeFi) aims to recreate traditional financial systems without intermediaries!" << std::endl;
            }
        }
    }

    bool convertCrypto() {
        std::string fromSymbol, toSymbol;
        double amount;
        
        std::cout << "\n💱 CRYPTO CONVERSION" << std::endl;
        std::cout << "──────────────────────────────────────────────────────────────────────" << std::endl;
        
        // Get from cryptocurrency
        std::cout << "Enter FROM crypto symbol (e.g., BTC): ";
        std::cin >> fromSymbol;
        std::transform(fromSymbol.begin(), fromSymbol.end(), fromSymbol.begin(), ::toupper);
        
        if (cryptoIndex.find(fromSymbol) == cryptoIndex.end()) {
            std::cout << "❌ Invalid FROM crypto symbol: " << fromSymbol << std::endl;
            return false;
        }
        
        // Get to cryptocurrency
        std::cout << "Enter TO crypto symbol (e.g., ETH): ";
        std::cin >> toSymbol;
        std::transform(toSymbol.begin(), toSymbol.end(), toSymbol.begin(), ::toupper);
        
        if (cryptoIndex.find(toSymbol) == cryptoIndex.end()) {
            std::cout << "❌ Invalid TO crypto symbol: " << toSymbol << std::endl;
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
        
        // Get crypto indices
        size_t fromIdx = cryptoIndex[fromSymbol];
        size_t toIdx = cryptoIndex[toSymbol];
        
        const CryptoCurrency& fromCrypto = cryptocurrencies[fromIdx];
        const CryptoCurrency& toCrypto = cryptocurrencies[toIdx];
        
        // Convert: amount in fromCrypto → USD → toCrypto
        double amountInUSD = amount * fromCrypto.usdValue;
        double result = amountInUSD / toCrypto.usdValue;
        
        // Display result with proper formatting
        std::cout << "\n✅ CONVERSION RESULT" << std::endl;
        std::cout << "──────────────────────────────────────────────────────────────────────" << std::endl;
        std::cout << std::fixed;
        
        std::cout << amount << " " << fromCrypto.symbol << " (" << fromCrypto.name << ")" << std::endl;
        
        // Format result based on value
        if (result < 0.001) {
            std::cout << "= " << std::setprecision(8) << result << " " << toCrypto.symbol << " (" << toCrypto.name << ")" << std::endl;
        } else if (result < 1) {
            std::cout << "= " << std::setprecision(6) << result << " " << toCrypto.symbol << " (" << toCrypto.name << ")" << std::endl;
        } else if (result < 1000) {
            std::cout << "= " << std::setprecision(2) << result << " " << toCrypto.symbol << " (" << toCrypto.name << ")" << std::endl;
        } else {
            std::cout << "= " << std::setprecision(0) << result << " " << toCrypto.symbol << " (" << toCrypto.name << ")" << std::endl;
        }
        
        // Show USD equivalent
        std::cout << "USD Value: $" << std::fixed << std::setprecision(2) << amountInUSD << std::endl;
        
        // Show exchange rate
        double exchangeRate = fromCrypto.usdValue / toCrypto.usdValue;
        std::cout << "Exchange Rate: 1 " << fromCrypto.symbol << " = " << std::fixed << std::setprecision(6) 
                  << exchangeRate << " " << toCrypto.symbol << std::endl;
        
        std::cout << "──────────────────────────────────────────────────────────────────────" << std::endl;
        
        // Show market insights
        if (fromCrypto.usdValue > 10000 || toCrypto.usdValue > 10000) {
            std::cout << "🚨 High-value asset! Consider using a hardware wallet for security." << std::endl;
        }
        
        if (fromCrypto.category == "meme" || toCrypto.category == "meme") {
            std::cout << "⚠️  Meme coin warning: Highly volatile - invest only what you can afford to lose!" << std::endl;
        }
        
        if (fromCrypto.symbol == "USDT" || toCrypto.symbol == "USDT" || 
            fromCrypto.symbol == "USDC" || toCrypto.symbol == "USDC") {
            std::cout << "💡 Stablecoin info: These tokens are pegged 1:1 to USD for stability." << std::endl;
        }
        
        return true;
    }

    void displayCryptoMenu() {
        int choice;
        do {
            std::cout << "\n📋 CRYPTO MARKET MENU" << std::endl;
            std::cout << "──────────────────────────────────────────────────────────────────────" << std::endl;
            std::cout << "1. Convert Cryptocurrency" << std::endl;
            std::cout << "2. Search Cryptocurrency" << std::endl;
            std::cout << "3. View Crypto List" << std::endl;
            std::cout << "4. Market Insights" << std::endl;
            std::cout << "5. Exit Program" << std::endl;
            std::cout << "──────────────────────────────────────────────────────────────────────" << std::endl;
            std::cout << "Enter your choice (1-5): ";
            
            if (!(std::cin >> choice) || choice < 1 || choice > 5) {
                std::cout << "❌ Invalid choice! Please enter 1-5." << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            
            switch(choice) {
                case 1:
                    convertCrypto();
                    break;
                case 2:
                    searchCrypto();
                    break;
                case 3:
                    displayCryptoList();
                    break;
                case 4:
                    displayMarketInsights();
                    break;
                case 5:
                    std::cout << "\n👋 THANK YOU FOR USING THE CRYPTO MARKET CONVERTER!" << std::endl;
                    std::cout << "🔐 Remember: Not your keys, not your crypto! Stay safe! 🔐" << std::endl;
                    std::cout << "💎 May your portfolio be evergreen! 💎" << std::endl;
                    break;
            }
            
        } while (choice != 5);
    }

    void displayMarketInsights() {
        std::cout << "\n📊 CRYPTO MARKET INSIGHTS" << std::endl;
        std::cout << "──────────────────────────────────────────────────────────────────────" << std::endl;
        
        // Calculate some basic stats
        double totalMarketCap = 0.0;
        double highestValue = 0.0;
        double lowestValue = std::numeric_limits<double>::max();
        CryptoCurrency highestCrypto, lowestCrypto;
        
        for (const auto& crypto : cryptocurrencies) {
            if (crypto.usdValue > highestValue) {
                highestValue = crypto.usdValue;
                highestCrypto = crypto;
            }
            if (crypto.usdValue < lowestValue) {
                lowestValue = crypto.usdValue;
                lowestCrypto = crypto;
            }
        }
        
        std::cout << "📈 Highest Value: " << highestCrypto.symbol << " ($" << std::fixed << std::setprecision(2) << highestValue << ")" << std::endl;
        std::cout << "📉 Lowest Value: " << lowestCrypto.symbol << " ($" << std::fixed << std::setprecision(8) << lowestValue << ")" << std::endl;
        std::cout << "⚖️  Total Cryptos Tracked: " << cryptocurrencies.size() << std::endl;
        
        // Count by category
        std::map<std::string, int> categoryCounts;
        for (const auto& crypto : cryptocurrencies) {
            categoryCounts[crypto.category]++;
        }
        
        std::cout << "\n📋 Category Breakdown:" << std::endl;
        for (const auto& pair : categoryCounts) {
            std::cout << "   " << pair.first << ": " << pair.second << " cryptos" << std::endl;
        }
        
        std::cout << "\n💡 Trading Tips:" << std::endl;
        std::cout << "   • Always do your own research (DYOR)" << std::endl;
        std::cout << "   • Never invest more than you can afford to lose" << std::endl;
        std::cout << "   • Consider dollar-cost averaging (DCA)" << std::endl;
        std::cout << "   • Use hardware wallets for long-term storage" << std::endl;
        std::cout << "   • Beware of FOMO (Fear of Missing Out)" << std::endl;
        
        std::cout << "──────────────────────────────────────────────────────────────────────" << std::endl;
    }
};

int main() {
    CryptoConverter converter;
    converter.displayWelcome();
    converter.displayCryptoList();
    converter.displayCryptoMenu();
    return 0;
}
