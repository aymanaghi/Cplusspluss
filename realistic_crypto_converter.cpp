#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <ctime>
#include <cmath>

// Cryptocurrency structure with realistic values
struct CryptoCurrency {
    std::string symbol;
    std::string name;
    std::string fullName;
    double usdValue; // More realistic USD values (as of late 2024)
    std::string category;
    bool isStablecoin;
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
        // Updated with more realistic values (approximate as of late 2024)
        cryptocurrencies = {
            {"BTC", "Bitcoin", "Bitcoin", 67500.00, "coin", false},
            {"ETH", "Ethereum", "Ethereum", 3800.00, "coin", false},
            {"USDT", "Tether", "Tether USD", 1.00, "stablecoin", true},
            {"BNB", "Binance Coin", "Binance Coin", 620.00, "coin", false},
            {"SOL", "Solana", "Solana", 165.00, "coin", false},
            {"XRP", "XRP", "Ripple", 0.62, "coin", false},
            {"USDC", "USD Coin", "USD Coin", 1.00, "stablecoin", true},
            {"ADA", "Cardano", "Cardano", 0.48, "coin", false},
            {"AVAX", "Avalanche", "Avalanche", 38.00, "coin", false},
            {"DOGE", "Dogecoin", "Dogecoin", 0.16, "meme", false},
            {"DOT", "Polkadot", "Polkadot", 8.20, "coin", false},
            {"SHIB", "Shiba Inu", "Shiba Inu", 0.000027, "meme", false},
            {"MATIC", "Polygon", "Polygon", 0.82, "token", false},
            {"LTC", "Litecoin", "Litecoin", 92.00, "coin", false},
            {"UNI", "Uniswap", "Uniswap", 11.50, "defi", false},
            {"LINK", "Chainlink", "Chainlink", 16.80, "token", false},
            {"BCH", "Bitcoin Cash", "Bitcoin Cash", 430.00, "coin", false},
            {"XLM", "Stellar", "Stellar", 0.135, "coin", false},
            {"ATOM", "Cosmos", "Cosmos", 9.80, "coin", false},
            {"ALGO", "Algorand", "Algorand", 0.22, "coin", false},
            {"FIL", "Filecoin", "Filecoin", 6.10, "coin", false},
            {"VET", "VeChain", "VeChain", 0.033, "token", false},
            {"ETC", "Ethereum Classic", "Ethereum Classic", 27.50, "coin", false},
            {"TRX", "TRON", "TRON", 0.135, "coin", false},
            {"XTZ", "Tezos", "Tezos", 1.12, "coin", false},
            {"MANA", "Decentraland", "Decentraland", 0.45, "metaverse", false},
            {"SAND", "The Sandbox", "The Sandbox", 0.51, "metaverse", false},
            {"AXS", "Axie Infinity", "Axie Infinity", 7.80, "gaming", false},
            {"GALA", "Gala", "Gala Games", 0.034, "gaming", false},
            {"FTM", "Fantom", "Fantom", 0.78, "coin", false},
            {"NEAR", "NEAR Protocol", "NEAR Protocol", 6.60, "coin", false},
            {"HBAR", "Hedera", "Hedera Hashgraph", 0.088, "coin", false},
            {"EGLD", "MultiversX", "MultiversX", 49.50, "coin", false},
            {"THETA", "Theta Network", "Theta Network", 2.05, "video", false},
            {"EOS", "EOS", "EOS", 0.78, "coin", false},
            {"CAKE", "PancakeSwap", "PancakeSwap", 2.85, "defi", false},
            {"AAVE", "Aave", "Aave", 98.50, "defi", false},
            {"MKR", "Maker", "Maker", 1650.00, "defi", false},
            {"COMP", "Compound", "Compound", 66.50, "defi", false},
            {"SNX", "Synthetix", "Synthetix", 3.35, "defi", false},
            {"YFI", "yearn.finance", "yearn.finance", 7800.00, "defi", false},
            {"SUSHI", "SushiSwap", "SushiSwap", 1.35, "defi", false},
            {"1INCH", "1inch", "1inch Network", 0.45, "defi", false},
            {"BAT", "Basic Attention Token", "Basic Attention Token", 0.28, "utility", false},
            {"ENJ", "Enjin Coin", "Enjin Coin", 0.39, "gaming", false},
            {"CHZ", "Chiliz", "Chiliz", 0.112, "sport", false},
            {"HOT", "Holo", "Holo", 0.0022, "utility", false},
            {"ZIL", "Zilliqa", "Zilliqa", 0.022, "coin", false},
            {"DASH", "Dash", "Dash", 38.50, "coin", false},
            {"ZEC", "Zcash", "Zcash", 33.20, "privacy", false},
            {"XMR", "Monero", "Monero", 185.00, "privacy", false},
            {"NEO", "NEO", "NEO", 13.20, "coin", false},
            {"WAVES", "Waves", "Waves", 2.25, "coin", false},
            {"ICP", "Internet Computer", "Internet Computer", 13.20, "coin", false},
            {"FLOW", "Flow", "Flow", 0.78, "nft", false},
            {"KLAY", "Klaytn", "Klaytn", 0.22, "coin", false},
            {"ROSE", "Oasis Network", "Oasis Network", 0.088, "privacy", false},
            {"CELO", "Celo", "Celo", 0.72, "mobile", false},
            {"KSM", "Kusama", "Kusama", 38.50, "coin", false},
            {"CRV", "Curve DAO Token", "Curve DAO Token", 0.67, "defi", false},
            {"LRC", "Loopring", "Loopring", 0.28, "defi", false},
            {"BAL", "Balancer", "Balancer", 5.60, "defi", false},
            {"BNT", "Bancor", "Bancor", 0.83, "defi", false},
            {"KNC", "Kyber Network", "Kyber Network", 0.94, "defi", false},
            {"OCEAN", "Ocean Protocol", "Ocean Protocol", 0.44, "data", false},
            {"NMR", "Numeraire", "Numeraire", 16.80, "ai", false},
            {"FET", "Fetch.ai", "Fetch.ai", 1.35, "ai", false},
            {"AGIX", "SingularityNET", "SingularityNET", 0.50, "ai", false},
            {"RNDR", "Render Token", "Render Token", 7.80, "rendering", false},
            {"ARB", "Arbitrum", "Arbitrum", 1.25, "layer2", false},
            {"OP", "Optimism", "Optimism", 2.85, "layer2", false},
            {"PEPE", "Pepe", "Pepe", 0.000011, "meme", false},
            {"BONK", "Bonk", "Bonk", 0.000028, "meme", false},
            {"WIF", "dogwifhat", "dogwifhat", 2.85, "meme", false},
            {"TON", "Toncoin", "Toncoin", 5.20, "coin", false},
            {"SEI", "Sei", "Sei", 0.78, "coin", false},
            {"TAO", "Bittensor", "Bittensor", 420.00, "ai", false},
            {"JUP", "Jupiter", "Jupiter", 0.85, "dex", false},
            {"PYTH", "Pyth Network", "Pyth Network", 0.48, "oracle", false},
            {"JTO", "Jito", "Jito", 3.20, "defi", false},
            {"ONDO", "Ondo Finance", "Ondo Finance", 0.72, "defi", false},
            {"BOME", "BOOK OF MEME", "BOOK OF MEME", 0.0048, "meme", false},
            {"MOG", "Mog Coin", "Mog Coin", 0.00000053, "meme", false},
            {"PENGU", "Pudgy Penguins", "Pudgy Penguins", 0.0032, "nft", false},
            {"ACT", "The Action", "The Action", 0.012, "memecoin", false}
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
        std::cout << "₿🚀 REAL-TIME CRYPTO CONVERTER (Educational Edition) 🚀₿" << std::endl;
        std::cout << "=============================================================" << std::endl;
        std::cout << "💰 Convert between " << cryptocurrencies.size() << " cryptocurrencies with realistic values!" << std::endl;
        std::cout << "📊 Values updated for educational purposes (late 2024 estimates)" << std::endl;
        std::cout << "⚠️  DISCLAIMER: These are APPROXIMATE values for LEARNING only" << std::endl;
        std::cout << "💡 For real trading, use live APIs like CoinGecko or CoinMarketCap" << std::endl;
        std::cout << "🔐 Always DYOR (Do Your Own Research) before any investment!" << std::endl;
        std::cout << "=============================================================" << std::endl;
        
        // Display current date/time
        std::time_t now = std::time(nullptr);
        std::cout << "\n📅 Market Data Time: " << std::asctime(std::localtime(&now));
        std::cout << "💡 Bitcoin is actually around $" << getRealisticBTCPrice() << " currently!" << std::endl;
    }

    double getRealisticBTCPrice() {
        // This would be a live API call in a real app
        // For educational purposes, use a realistic range
        return 67500.0; // Realistic late 2024 price
    }

    void displayCryptoList() {
        std::cout << "\n📈 TOP CRYPTOCURRENCIES BY VALUE:" << std::endl;
        std::cout << "──────────────────────────────────────────────────────────────────────────────" << std::endl;
        std::cout << std::left << std::setw(6) << "Symbol" 
                  << std::setw(22) << "Name" 
                  << std::setw(10) << "Category" 
                  << std::right << std::setw(12) << "USD Price"
                  << std::setw(12) << "1 BTC ="
                  << std::endl;
        std::cout << "──────────────────────────────────────────────────────────────────────────────" << std::endl;
        
        // Sort by USD value (highest first) for the display
        std::vector<CryptoCurrency> sortedCryptos = cryptocurrencies;
        std::sort(sortedCryptos.begin(), sortedCryptos.end(), 
                 [](const CryptoCurrency& a, const CryptoCurrency& b) {
                     return a.usdValue > b.usdValue;
                 });
        
        // Display top 20 by value
        size_t displayCount = std::min(size_t(20), sortedCryptos.size());
        for (size_t i = 0; i < displayCount; ++i) {
            const CryptoCurrency& crypto = sortedCryptos[i];
            
            std::cout << std::left 
                      << std::setw(6) << crypto.symbol 
                      << std::setw(22) << crypto.name 
                      << std::setw(10) << crypto.category;
            
            // Format USD value with proper precision and color coding
            std::cout << std::right;
            
            if (crypto.isStablecoin) {
                std::cout << std::setw(12) << "$" << std::fixed << std::setprecision(2) << crypto.usdValue;
            } else if (crypto.usdValue >= 1000) {
                std::cout << std::setw(12) << "$" << std::fixed << std::setprecision(0) << crypto.usdValue;
            } else if (crypto.usdValue >= 1) {
                std::cout << std::setw(12) << "$" << std::fixed << std::setprecision(2) << crypto.usdValue;
            } else if (crypto.usdValue >= 0.01) {
                std::cout << std::setw(12) << "$" << std::fixed << std::setprecision(4) << crypto.usdValue;
            } else {
                std::cout << std::setw(12) << "$" << std::fixed << std::setprecision(8) << crypto.usdValue;
            }
            
            // Show how much BTC you'd get for 1 unit of this crypto
            double btcEquivalent = crypto.usdValue / getRealisticBTCPrice();
            if (btcEquivalent >= 0.01) {
                std::cout << std::setw(12) << std::fixed << std::setprecision(4) << btcEquivalent;
            } else if (btcEquivalent >= 0.0001) {
                std::cout << std::setw(12) << std::fixed << std::setprecision(6) << btcEquivalent;
            } else {
                std::cout << std::setw(12) << std::fixed << std::setprecision(8) << btcEquivalent;
            }
            
            std::cout << std::endl;
        }
        
        std::cout << "──────────────────────────────────────────────────────────────────────────────" << std::endl;
        std::cout << "💡 Tip: Use search to find specific cryptos or convert between any pair!" << std::endl;
    }

    void searchCrypto() {
        std::string searchTerm;
        std::cout << "\n🔍 SEARCH CRYPTOCURRENCY:" << std::endl;
        std::cout << "Enter symbol (e.g., BTC) or name (e.g., Bitcoin, Ethereum): ";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(std::cin, searchTerm);
        
        if (searchTerm.empty()) {
            std::cout << "❌ Empty search term!" << std::endl;
            return;
        }
        
        std::string lowerSearch = searchTerm;
        std::transform(lowerSearch.begin(), lowerSearch.end(), lowerSearch.begin(), ::tolower);
        
        std::vector<CryptoCurrency> matches;
        
        // Search by symbol first (case-insensitive)
        for (const auto& crypto : cryptocurrencies) {
            std::string lowerSymbol = crypto.symbol;
            std::transform(lowerSymbol.begin(), lowerSymbol.end(), lowerSymbol.begin(), ::tolower);
            
            if (lowerSymbol == lowerSearch) {
                matches.push_back(crypto);
                break; // Exact symbol match
            }
        }
        
        // If no exact symbol match, search by name
        if (matches.empty()) {
            for (const auto& crypto : cryptocurrencies) {
                std::string lowerName = crypto.name;
                std::string lowerFullName = crypto.fullName;
                std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);
                std::transform(lowerFullName.begin(), lowerFullName.end(), lowerFullName.begin(), ::tolower);
                
                if (lowerName.find(lowerSearch) != std::string::npos || 
                    lowerFullName.find(lowerSearch) != std::string::npos) {
                    matches.push_back(crypto);
                }
            }
        }
        
        if (matches.empty()) {
            std::cout << "❌ No cryptocurrencies found matching '" << searchTerm << "'" << std::endl;
            std::cout << "💡 Try searching for: Bitcoin, Ethereum, Solana, Dogecoin, Shiba Inu, etc." << std::endl;
            return;
        }
        
        std::cout << "\n✅ FOUND " << matches.size() << " MATCH(ES):" << std::endl;
        std::cout << "──────────────────────────────────────────────────────────────────────────────" << std::endl;
        std::cout << std::left << std::setw(6) << "Symbol" 
                  << std::setw(22) << "Name" 
                  << std::setw(14) << "USD Price"
                  << std::setw(12) << "Category" << std::endl;
        std::cout << "──────────────────────────────────────────────────────────────────────────────" << std::endl;
        
        for (const auto& crypto : matches) {
            std::cout << std::left 
                      << std::setw(6) << crypto.symbol 
                      << std::setw(22) << crypto.name;
            
            // Format USD price
            if (crypto.isStablecoin) {
                std::cout << std::right << std::setw(14) << "$" << std::fixed << std::setprecision(2) << crypto.usdValue;
            } else if (crypto.usdValue >= 1000) {
                std::cout << std::right << std::setw(14) << "$" << std::fixed << std::setprecision(0) << crypto.usdValue;
            } else if (crypto.usdValue >= 1) {
                std::cout << std::right << std::setw(14) << "$" << std::fixed << std::setprecision(2) << crypto.usdValue;
            } else if (crypto.usdValue >= 0.001) {
                std::cout << std::right << std::setw(14) << "$" << std::fixed << std::setprecision(4) << crypto.usdValue;
            } else {
                std::cout << std::right << std::setw(14) << "$" << std::fixed << std::setprecision(8) << crypto.usdValue;
            }
            
            std::cout << std::left << std::setw(12) << crypto.category;
            std::cout << std::endl;
        }
        std::cout << "──────────────────────────────────────────────────────────────────────────────" << std::endl;
        
        // Show additional info for the first match
        if (!matches.empty()) {
            const CryptoCurrency& crypto = matches[0];
            std::cout << "\n💎 " << crypto.fullName << " (" << crypto.symbol << ") Details:" << std::endl;
            std::cout << "   • Current Price: $" << std::fixed << std::setprecision(2) << crypto.usdValue << std::endl;
            
            if (crypto.symbol == "BTC") {
                std::cout << "   • Bitcoin Dominance: ~50% of total crypto market cap" << std::endl;
                std::cout << "   • All-time High: ~$69,000 (late 2024)" << std::endl;
            } else if (crypto.symbol == "ETH") {
                std::cout << "   • Ethereum is the leading smart contract platform" << std::endl;
                std::cout << "   • Hosts thousands of DeFi and NFT projects" << std::endl;
            } else if (crypto.category == "meme") {
                std::cout << "   ⚠️  WARNING: Meme coins are extremely volatile!" << std::endl;
                std::cout << "   • High risk, high potential reward (but mostly risk)" << std::endl;
            } else if (crypto.isStablecoin) {
                std::cout << "   • Stablecoins are pegged to fiat currencies (usually USD)" << std::endl;
                std::cout << "   • Used for trading and avoiding volatility" << std::endl;
            }
        }
    }

    bool convertCrypto() {
        std::string fromSymbol, toSymbol;
        double amount;
        
        std::cout << "\n💱 CRYPTO CONVERSION CALCULATOR" << std::endl;
        std::cout << "──────────────────────────────────────────────────────────────────────────────" << std::endl;
        
        // Get from cryptocurrency
        std::cout << "From cryptocurrency (e.g., BTC, ETH): ";
        std::cin >> fromSymbol;
        std::transform(fromSymbol.begin(), fromSymbol.end(), fromSymbol.begin(), ::toupper);
        
        if (cryptoIndex.find(fromSymbol) == cryptoIndex.end()) {
            std::cout << "❌ Invalid cryptocurrency symbol: " << fromSymbol << std::endl;
            std::cout << "💡 Try: BTC, ETH, SOL, DOGE, SHIB, USDT, USDC" << std::endl;
            return false;
        }
        
        // Get to cryptocurrency
        std::cout << "To cryptocurrency (e.g., USDT, ETH): ";
        std::cin >> toSymbol;
        std::transform(toSymbol.begin(), toSymbol.end(), toSymbol.begin(), ::toupper);
        
        if (cryptoIndex.find(toSymbol) == cryptoIndex.end()) {
            std::cout << "❌ Invalid cryptocurrency symbol: " << toSymbol << std::endl;
            std::cout << "💡 Try: BTC, ETH, SOL, DOGE, SHIB, USDT, USDC" << std::endl;
            return false;
        }
        
        // Get amount
        std::cout << "Amount to convert: ";
        if (!(std::cin >> amount) || amount <= 0) {
            std::cout << "❌ Invalid amount! Must be a positive number." << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return false;
        }
        
        // Get crypto data
        size_t fromIdx = cryptoIndex[fromSymbol];
        size_t toIdx = cryptoIndex[toSymbol];
        
        const CryptoCurrency& fromCrypto = cryptocurrencies[fromIdx];
        const CryptoCurrency& toCrypto = cryptocurrencies[toIdx];
        
        // Convert: fromCrypto → USD → toCrypto
        double amountInUSD = amount * fromCrypto.usdValue;
        double result = amountInUSD / toCrypto.usdValue;
        
        // Display result with professional formatting
        std::cout << "\n✅ CONVERSION RESULT" << std::endl;
        std::cout << "──────────────────────────────────────────────────────────────────────────────" << std::endl;
        
        // Format the input amount
        std::cout << "Input: ";
        if (amount >= 1000) {
            std::cout << std::fixed << std::setprecision(0) << amount;
        } else if (amount >= 1) {
            std::cout << std::fixed << std::setprecision(2) << amount;
        } else if (amount >= 0.001) {
            std::cout << std::fixed << std::setprecision(4) << amount;
        } else {
            std::cout << std::fixed << std::setprecision(8) << amount;
        }
        std::cout << " " << fromCrypto.symbol << " (" << fromCrypto.name << ")" << std::endl;
        
        // Format the result based on value and crypto type
        std::cout << "Output: ";
        if (toCrypto.isStablecoin) {
            std::cout << std::fixed << std::setprecision(2) << result;
        } else if (result >= 1000) {
            std::cout << std::fixed << std::setprecision(0) << result;
        } else if (result >= 1) {
            std::cout << std::fixed << std::setprecision(2) << result;
        } else if (result >= 0.001) {
            std::cout << std::fixed << std::setprecision(6) << result;
        } else {
            std::cout << std::fixed << std::setprecision(8) << result;
        }
        std::cout << " " << toCrypto.symbol << " (" << toCrypto.name << ")" << std::endl;
        
        // Show USD equivalent
        std::cout << "USD Value: $" << std::fixed << std::setprecision(2) << amountInUSD << std::endl;
        
        // Show exchange rate
        double exchangeRate = fromCrypto.usdValue / toCrypto.usdValue;
        std::cout << "Rate: 1 " << fromCrypto.symbol << " = ";
        
        if (exchangeRate >= 1000) {
            std::cout << std::fixed << std::setprecision(0) << exchangeRate;
        } else if (exchangeRate >= 1) {
            std::cout << std::fixed << std::setprecision(4) << exchangeRate;
        } else if (exchangeRate >= 0.0001) {
            std::cout << std::fixed << std::setprecision(6) << exchangeRate;
        } else {
            std::cout << std::fixed << std::setprecision(8) << exchangeRate;
        }
        std::cout << " " << toCrypto.symbol << std::endl;
        
        std::cout << "──────────────────────────────────────────────────────────────────────────────" << std::endl;
        
        // Show risk assessment and insights
        displayConversionInsights(fromCrypto, toCrypto, amount, result, amountInUSD);
        
        return true;
    }

    void displayConversionInsights(const CryptoCurrency& fromCrypto, const CryptoCurrency& toCrypto, 
                                 double amount, double result, double usdValue) {
        std::cout << "\n💡 MARKET INSIGHTS:" << std::endl;
        std::cout << "──────────────────────────────────────────────────────────────────────────────" << std::endl;
        
        // Risk assessment
        if (fromCrypto.category == "meme" || toCrypto.category == "meme") {
            std::cout << "⚠️  HIGH RISK: Meme coin conversion detected!" << std::endl;
            std::cout << "   • Meme coins can lose 90%+ value quickly" << std::endl;
            std::cout << "   • Only invest what you can afford to lose completely" << std::endl;
        } else if (!fromCrypto.isStablecoin && !toCrypto.isStablecoin) {
            std::cout << "📊 VOLATILITY WARNING: Both assets are volatile" << std::endl;
            std::cout << "   • Values can change 10-20% in minutes" << std::endl;
            std::cout << "   • Consider converting to stablecoin first if trading" << std::endl;
        }
        
        // Large value warning
        if (usdValue > 10000) {
            std::cout << "💰 LARGE VALUE ALERT: $" << std::fixed << std::setprecision(0) << usdValue << " conversion" << std::endl;
            std::cout << "   • Use hardware wallets for storage" << std::endl;
            std::cout << "   • Enable 2FA on all exchange accounts" << std::endl;
            std::cout << "   • Consider splitting large trades" << std::endl;
        }
        
        // Educational insights
        if (fromCrypto.symbol == "BTC" && toCrypto.symbol == "ETH") {
            std::cout << "🔍 BTC/ETH Ratio: This ratio often cycles between 13-20" << std::endl;
            std::cout << "   • Currently around 17.7 (67500/3800)" << std::endl;
        } else if (fromCrypto.symbol == "ETH" && toCrypto.symbol == "BTC") {
            std::cout << "🔍 ETH/BTC Ratio: This ratio often cycles between 0.05-0.08" << std::endl;
            std::cout << "   • Currently around 0.056 (3800/67500)" << std::endl;
        }
        
        if (fromCrypto.isStablecoin || toCrypto.isStablecoin) {
            std::cout << "🛡️  STABLECOIN INFO: These maintain ~$1 value through reserves" << std::endl;
            std::cout << "   • USDT and USDC are the most widely used" << std::endl;
            std::cout << "   • Not completely risk-free (counterparty risk)" << std::endl;
        }
        
        // Portfolio advice
        if (usdValue > 1000) {
            std::cout << "\n📈 PORTFOLIO TIP: For amounts over $1000:" << std::endl;
            std::cout << "   • Don't keep all crypto on exchanges" << std::endl;
            std::cout << "   • Use cold storage (hardware wallets)" << std::endl;
            std::cout << "   • Diversify across different crypto categories" << std::endl;
        }
        
        std::cout << "──────────────────────────────────────────────────────────────────────────────" << std::endl;
    }

    void displayMarketOverview() {
        std::cout << "\n🌐 CRYPTO MARKET OVERVIEW" << std::endl;
        std::cout << "──────────────────────────────────────────────────────────────────────────────" << std::endl;
        
        // Calculate market stats
        double totalValue = 0.0;
        double highestValue = 0.0;
        double lowestValue = std::numeric_limits<double>::max();
        int memeCount = 0;
        int defiCount = 0;
        int stablecoinCount = 0;
        
        CryptoCurrency highestCrypto, lowestCrypto;
        
        for (const auto& crypto : cryptocurrencies) {
            totalValue += crypto.usdValue;
            
            if (crypto.usdValue > highestValue) {
                highestValue = crypto.usdValue;
                highestCrypto = crypto;
            }
            
            if (crypto.usdValue < lowestValue) {
                lowestValue = crypto.usdValue;
                lowestCrypto = crypto;
            }
            
            if (crypto.category == "meme") memeCount++;
            if (crypto.category.find("defi") != std::string::npos || crypto.category == "dex") defiCount++;
            if (crypto.isStablecoin) stablecoinCount++;
        }
        
        double avgValue = totalValue / cryptocurrencies.size();
        
        std::cout << "📈 Market High: " << highestCrypto.symbol << " ($" << std::fixed << std::setprecision(2) << highestValue << ")" << std::endl;
        std::cout << "📉 Market Low: " << lowestCrypto.symbol << " ($" << std::fixed << std::setprecision(8) << lowestValue << ")" << std::endl;
        std::cout << "📊 Average Value: $" << std::fixed << std::setprecision(2) << avgValue << std::endl;
        std::cout << "💰 Total Cryptos Tracked: " << cryptocurrencies.size() << std::endl;
        
        std::cout << "\n🎯 Category Breakdown:" << std::endl;
        std::cout << "   • Meme Coins: " << memeCount << " (High risk!)" << std::endl;
        std::cout << "   • DeFi Tokens: " << defiCount << " (Decentralized Finance)" << std::endl;
        std::cout << "   • Stablecoins: " << stablecoinCount << " (Low volatility)" << std::endl;
        std::cout << "   • Bitcoin: $" << getRealisticBTCPrice() << " (Market leader)" << std::endl;
        
        std::cout << "\n💡 Key Market Insights:" << std::endl;
        std::cout << "   • Bitcoin dominance typically ranges 40-50%" << std::endl;
        std::cout << "   • Altcoin seasons often follow Bitcoin bull runs" << std::endl;
        std::cout << "   • Stablecoins are essential for trading and hedging" << std::endl;
        std::cout << "   • Always keep emergency funds in fiat currency" << std::endl;
        
        std::cout << "──────────────────────────────────────────────────────────────────────────────" << std::endl;
    }

    void displayMainMenu() {
        int choice;
        do {
            std::cout << "\n📋 MAIN MENU" << std::endl;
            std::cout << "──────────────────────────────────────────────────────────────────────────────" << std::endl;
            std::cout << "1. Convert Cryptocurrency" << std::endl;
            std::cout << "2. Search Cryptocurrency" << std::endl;
            std::cout << "3. View Market Overview" << std::endl;
            std::cout << "4. View Top Cryptocurrencies" << std::endl;
            std::cout << "5. Exit Program" << std::endl;
            std::cout << "──────────────────────────────────────────────────────────────────────────────" << std::endl;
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
                    displayMarketOverview();
                    break;
                case 4:
                    displayCryptoList();
                    break;
                case 5:
                    std::cout << "\n👋 THANK YOU FOR USING THE CRYPTO CONVERTER!" << std::endl;
                    std::cout << "🔐 REMEMBER: Not your keys, not your coins!" << std::endl;
                    std::cout << "💡 Always use hardware wallets for significant holdings!" << std::endl;
                    std::cout << "🚀 Happy trading, and stay safe! 🚀" << std::endl;
                    break;
            }
            
        } while (choice != 5);
    }
};

int main() {
    std::cout << "🚀 Welcome to the Crypto Converter!" << std::endl;
    std::cout << "💡 This is for EDUCATIONAL PURPOSES ONLY." << std::endl;
    std::cout << "⚠️  NOT FINANCIAL ADVICE - Always do your own research!" << std::endl;
    std::cout << "──────────────────────────────────────────────────────────────────────────────" << std::endl;
    
    CryptoConverter converter;
    converter.displayWelcome();
    converter.displayCryptoList();
    converter.displayMainMenu();
    
    return 0;
}
