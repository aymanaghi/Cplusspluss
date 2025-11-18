#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cmath>
#include <cctype>
#include <sstream>  // This was missing - needed for std::ostringstream

// Structure to hold unit information
struct Unit {
    std::string name;
    std::string symbol;
    double conversionFactor; // Factor to convert to base unit
    std::string category;
    std::string baseUnit; // The base unit for this category
};

class UnitConverter {
private:
    std::map<std::string, std::vector<Unit>> unitsByCategory;
    std::map<std::string, std::string> baseUnits;
    std::vector<std::string> categories;

public:
    UnitConverter() {
        initializeUnits();
    }

    void initializeUnits() {
        // Base units for each category
        baseUnits["length"] = "meter";
        baseUnits["mass"] = "kilogram";
        baseUnits["volume"] = "liter";
        baseUnits["temperature"] = "kelvin";
        baseUnits["area"] = "square_meter";
        baseUnits["time"] = "second";
        baseUnits["speed"] = "meter_per_second";
        baseUnits["pressure"] = "pascal";
        baseUnits["energy"] = "joule";
        baseUnits["power"] = "watt";
        baseUnits["data"] = "byte";
        baseUnits["angle"] = "radian";

        // Categories
        categories = {
            "length", "mass", "volume", "temperature", "area",
            "time", "speed", "pressure", "energy", "power",
            "data", "angle"
        };

        // Length units (all converted to meters)
        unitsByCategory["length"] = {
            {"meter", "m", 1.0, "length", "meter"},
            {"kilometer", "km", 1000.0, "length", "meter"},
            {"centimeter", "cm", 0.01, "length", "meter"},
            {"millimeter", "mm", 0.001, "length", "meter"},
            {"micrometer", "μm", 0.000001, "length", "meter"},
            {"nanometer", "nm", 0.000000001, "length", "meter"},
            {"inch", "in", 0.0254, "length", "meter"},
            {"foot", "ft", 0.3048, "length", "meter"},
            {"yard", "yd", 0.9144, "length", "meter"},
            {"mile", "mi", 1609.344, "length", "meter"},
            {"nautical mile", "nmi", 1852.0, "length", "meter"},
            {"furlong", "fur", 201.168, "length", "meter"},
            {"chain", "ch", 20.1168, "length", "meter"},
            {"rod", "rd", 5.0292, "length", "meter"},
            {"fathom", "ftm", 1.8288, "length", "meter"},
            {"hand", "h", 0.1016, "length", "meter"},
            {"light year", "ly", 9.461e15, "length", "meter"},
            {"astronomical unit", "au", 1.496e11, "length", "meter"},
            {"parsec", "pc", 3.086e16, "length", "meter"},
            {"angstrom", "Å", 1e-10, "length", "meter"}
        };

        // Mass units (all converted to kilograms)
        unitsByCategory["mass"] = {
            {"kilogram", "kg", 1.0, "mass", "kilogram"},
            {"gram", "g", 0.001, "mass", "kilogram"},
            {"milligram", "mg", 0.000001, "mass", "kilogram"},
            {"microgram", "μg", 1e-9, "mass", "kilogram"},
            {"tonne", "t", 1000.0, "mass", "kilogram"},
            {"metric ton", "tonne", 1000.0, "mass", "kilogram"},
            {"pound", "lb", 0.45359237, "mass", "kilogram"},
            {"ounce", "oz", 0.028349523125, "mass", "kilogram"},
            {"stone", "st", 6.35029318, "mass", "kilogram"},
            {"short ton", "ton", 907.18474, "mass", "kilogram"},
            {"long ton", "long ton", 1016.0469088, "mass", "kilogram"},
            {"grain", "gr", 0.00006479891, "mass", "kilogram"},
            {"carat", "ct", 0.0002, "mass", "kilogram"},
            {"atomic mass unit", "u", 1.6605390666e-27, "mass", "kilogram"},
            {"slug", "slug", 14.5939029, "mass", "kilogram"},
            {"troy ounce", "oz t", 0.0311034768, "mass", "kilogram"},
            {"troy pound", "lb t", 0.3732417216, "mass", "kilogram"},
            {"dram", "dr", 0.0017718451953125, "mass", "kilogram"},
            {"hundredweight", "cwt", 45.359237, "mass", "kilogram"},
            {"dalton", "Da", 1.6605390666e-27, "mass", "kilogram"}
        };

        // Volume units (all converted to liters)
        unitsByCategory["volume"] = {
            {"liter", "L", 1.0, "volume", "liter"},
            {"milliliter", "mL", 0.001, "volume", "liter"},
            {"cubic meter", "m³", 1000.0, "volume", "liter"},
            {"cubic centimeter", "cm³", 0.001, "volume", "liter"},
            {"cubic inch", "in³", 0.016387064, "volume", "liter"},
            {"cubic foot", "ft³", 28.316846592, "volume", "liter"},
            {"cubic yard", "yd³", 764.554857984, "volume", "liter"},
            {"gallon (US)", "gal", 3.785411784, "volume", "liter"},
            {"gallon (UK)", "gal", 4.54609, "volume", "liter"},
            {"quart (US)", "qt", 0.946352946, "volume", "liter"},
            {"quart (UK)", "qt", 1.1365225, "volume", "liter"},
            {"pint (US)", "pt", 0.473176473, "volume", "liter"},
            {"pint (UK)", "pt", 0.56826125, "volume", "liter"},
            {"fluid ounce (US)", "fl oz", 0.0295735295625, "volume", "liter"},
            {"fluid ounce (UK)", "fl oz", 0.0284130625, "volume", "liter"},
            {"tablespoon (US)", "tbsp", 0.01478676478125, "volume", "liter"},
            {"teaspoon (US)", "tsp", 0.00492892159375, "volume", "liter"},
            {"cup (US)", "cup", 0.24, "volume", "liter"},
            {"barrel (oil)", "bbl", 158.987294928, "volume", "liter"},
            {"bushel (US)", "bu", 35.23907016688, "volume", "liter"}
        };

        // Temperature units (converted to Kelvin)
        unitsByCategory["temperature"] = {
            {"kelvin", "K", 1.0, "temperature", "kelvin"},
            {"celsius", "°C", 1.0, "temperature", "kelvin"}, // Will handle special conversion
            {"fahrenheit", "°F", 1.0, "temperature", "kelvin"}, // Will handle special conversion
            {"rankine", "°R", 1.0, "temperature", "kelvin"}, // Will handle special conversion
            {"delisle", "°De", 1.0, "temperature", "kelvin"}, // Will handle special conversion
            {"newton", "°N", 1.0, "temperature", "kelvin"}, // Will handle special conversion
            {"réaumur", "°Ré", 1.0, "temperature", "kelvin"}, // Will handle special conversion
            {"rømer", "°Rø", 1.0, "temperature", "kelvin"} // Will handle special conversion
        };

        // Area units (all converted to square meters)
        unitsByCategory["area"] = {
            {"square meter", "m²", 1.0, "area", "square_meter"},
            {"square kilometer", "km²", 1e6, "area", "square_meter"},
            {"square centimeter", "cm²", 0.0001, "area", "square_meter"},
            {"square millimeter", "mm²", 0.000001, "area", "square_meter"},
            {"hectare", "ha", 10000.0, "area", "square_meter"},
            {"are", "a", 100.0, "area", "square_meter"},
            {"acre", "ac", 4046.8564224, "area", "square_meter"},
            {"square mile", "mi²", 2.589988110336e6, "area", "square_meter"},
            {"square yard", "yd²", 0.83612736, "area", "square_meter"},
            {"square foot", "ft²", 0.09290304, "area", "square_meter"},
            {"square inch", "in²", 0.00064516, "area", "square_meter"},
            {"barn", "b", 1e-28, "area", "square_meter"},
            {"circular mil", "cmil", 5.067074790974972e-10, "area", "square_meter"},
            {"dunam", "dunam", 1000.0, "area", "square_meter"},
            {"rood", "rood", 1011.7141056, "area", "square_meter"}
        };

        // Time units (all converted to seconds)
        unitsByCategory["time"] = {
            {"second", "s", 1.0, "time", "second"},
            {"millisecond", "ms", 0.001, "time", "second"},
            {"microsecond", "μs", 0.000001, "time", "second"},
            {"nanosecond", "ns", 1e-9, "time", "second"},
            {"minute", "min", 60.0, "time", "second"},
            {"hour", "h", 3600.0, "time", "second"},
            {"day", "d", 86400.0, "time", "second"},
            {"week", "week", 604800.0, "time", "second"},
            {"month", "month", 2629746.0, "time", "second"}, // Average month
            {"year", "year", 31556952.0, "time", "second"}, // Tropical year
            {"decade", "decade", 315569520.0, "time", "second"},
            {"century", "century", 3155695200.0, "time", "second"},
            {"millennium", "millennium", 31556952000.0, "time", "second"},
            {"fortnight", "fortnight", 1209600.0, "time", "second"},
            {"jiffy", "jiffy", 0.01, "time", "second"}, // Approximate
            {"planck time", "tₚ", 5.391247e-44, "time", "second"}
        };

        // Speed units (all converted to meters per second)
        unitsByCategory["speed"] = {
            {"meter per second", "m/s", 1.0, "speed", "meter_per_second"},
            {"kilometer per hour", "km/h", 0.2777777777777778, "speed", "meter_per_second"},
            {"mile per hour", "mph", 0.44704, "speed", "meter_per_second"},
            {"knot", "kn", 0.5144444444444444, "speed", "meter_per_second"},
            {"foot per second", "ft/s", 0.3048, "speed", "meter_per_second"},
            {"inch per second", "in/s", 0.0254, "speed", "meter_per_second"},
            {"mach", "M", 343.0, "speed", "meter_per_second"}, // At sea level
            {"speed of light", "c", 299792458.0, "speed", "meter_per_second"},
            {"furlong per fortnight", "fur/fortnight", 0.0001663095238095238, "speed", "meter_per_second"}
        };

        // Pressure units (all converted to pascals)
        unitsByCategory["pressure"] = {
            {"pascal", "Pa", 1.0, "pressure", "pascal"},
            {"kilopascal", "kPa", 1000.0, "pressure", "pascal"},
            {"megapascal", "MPa", 1000000.0, "pressure", "pascal"},
            {"bar", "bar", 100000.0, "pressure", "pascal"},
            {"millibar", "mbar", 100.0, "pressure", "pascal"},
            {"atmosphere", "atm", 101325.0, "pressure", "pascal"},
            {"torr", "Torr", 133.32236842105263, "pressure", "pascal"},
            {"mmHg", "mmHg", 133.32236842105263, "pressure", "pascal"},
            {"psi", "psi", 6894.757293168361, "pressure", "pascal"},
            {"ksi", "ksi", 6894757.293168361, "pressure", "pascal"},
            {"inch of mercury", "inHg", 3386.388640341333, "pressure", "pascal"},
            {"inch of water", "inH₂O", 249.08890833333333, "pressure", "pascal"},
            {"barye", "Ba", 0.1, "pressure", "pascal"},
            {"technical atmosphere", "at", 98066.5, "pressure", "pascal"},
            {"dyne per square centimeter", "dyn/cm²", 0.1, "pressure", "pascal"}
        };

        // Energy units (all converted to joules)
        unitsByCategory["energy"] = {
            {"joule", "J", 1.0, "energy", "joule"},
            {"kilojoule", "kJ", 1000.0, "energy", "joule"},
            {"megajoule", "MJ", 1000000.0, "energy", "joule"},
            {"calorie", "cal", 4.184, "energy", "joule"},
            {"kilocalorie", "kcal", 4184.0, "energy", "joule"},
            {"electronvolt", "eV", 1.602176634e-19, "energy", "joule"},
            {"british thermal unit", "BTU", 1055.05585262, "energy", "joule"},
            {"therm", "thm", 105505585.262, "energy", "joule"},
            {"foot-pound", "ft·lb", 1.3558179483314004, "energy", "joule"},
            {"erg", "erg", 1e-7, "energy", "joule"},
            {"watt hour", "Wh", 3600.0, "energy", "joule"},
            {"kilowatt hour", "kWh", 3600000.0, "energy", "joule"},
            {"ton of TNT", "t TNT", 4184000000.0, "energy", "joule"},
            {"horsepower hour", "hp·h", 2684519.537696188, "energy", "joule"},
            {"rydberg", "Ry", 2.1798723611035e-18, "energy", "joule"}
        };

        // Power units (all converted to watts)
        unitsByCategory["power"] = {
            {"watt", "W", 1.0, "power", "watt"},
            {"kilowatt", "kW", 1000.0, "power", "watt"},
            {"megawatt", "MW", 1000000.0, "power", "watt"},
            {"gigawatt", "GW", 1e9, "power", "watt"},
            {"horsepower", "hp", 745.6998715822702, "power", "watt"},
            {"metric horsepower", "PS", 735.49875, "power", "watt"},
            {"BTU per hour", "BTU/h", 0.2930710701722222, "power", "watt"},
            {"calorie per second", "cal/s", 4.184, "power", "watt"},
            {"erg per second", "erg/s", 1e-7, "power", "watt"},
            {"foot-pound per second", "ft·lb/s", 1.3558179483314004, "power", "watt"},
            {"ton of refrigeration", "RT", 3516.852842066667, "power", "watt"},
            {"volt-ampere", "VA", 1.0, "power", "watt"},
            {"volt-ampere reactive", "VAR", 1.0, "power", "watt"},
            {"decibel-milliwatt", "dBm", 0.001, "power", "watt"} // Reference point
        };

        // Data units (all converted to bytes)
        unitsByCategory["data"] = {
            {"bit", "b", 0.125, "data", "byte"},
            {"byte", "B", 1.0, "data", "byte"},
            {"kilobyte", "KB", 1000.0, "data", "byte"},
            {"kibibyte", "KiB", 1024.0, "data", "byte"},
            {"megabyte", "MB", 1000000.0, "data", "byte"},
            {"mebibyte", "MiB", 1048576.0, "data", "byte"},
            {"gigabyte", "GB", 1e9, "data", "byte"},
            {"gibibyte", "GiB", 1073741824.0, "data", "byte"},
            {"terabyte", "TB", 1e12, "data", "byte"},
            {"tebibyte", "TiB", 1099511627776.0, "data", "byte"},
            {"petabyte", "PB", 1e15, "data", "byte"},
            {"pebibyte", "PiB", 1125899906842624.0, "data", "byte"},
            {"exabyte", "EB", 1e18, "data", "byte"},
            {"exbibyte", "EiB", 1152921504606846976.0, "data", "byte"},
            {"zettabyte", "ZB", 1e21, "data", "byte"},
            {"zebibyte", "ZiB", 1180591620717411303424.0, "data", "byte"},
            {"yottabyte", "YB", 1e24, "data", "byte"},
            {"yobibyte", "YiB", 1208925819614629174706176.0, "data", "byte"},
            {"nibble", "nibble", 0.5, "data", "byte"},
            {"word", "word", 2.0, "data", "byte"} // Typically 16 bits
        };

        // Angle units (all converted to radians)
        unitsByCategory["angle"] = {
            {"radian", "rad", 1.0, "angle", "radian"},
            {"degree", "°", M_PI/180.0, "angle", "radian"},
            {"gradian", "gon", M_PI/200.0, "angle", "radian"},
            {"minute of arc", "'", M_PI/10800.0, "angle", "radian"},
            {"second of arc", "\"", M_PI/648000.0, "angle", "radian"},
            {"revolution", "rev", 2*M_PI, "angle", "radian"},
            {"turn", "turn", 2*M_PI, "angle", "radian"},
            {"quadrant", "quad", M_PI/2.0, "angle", "radian"},
            {"sextant", "sextant", M_PI/3.0, "angle", "radian"},
            {"sign", "sign", M_PI/6.0, "angle", "radian"},
            {"mil (NATO)", "mil", 2*M_PI/6400.0, "angle", "radian"},
            {"mil (Soviet)", "mil", 2*M_PI/6000.0, "angle", "radian"},
            {"mil (Sweden)", "mil", 2*M_PI/6300.0, "angle", "radian"},
            {"binary radian", "brad", 2*M_PI/256.0, "angle", "radian"}
        };
    }

    void displayWelcome() {
        std::cout << "📏⚖️ UNIVERSAL MEASUREMENT CONVERTER 🌐📐" << std::endl;
        std::cout << "================================================" << std::endl;
        std::cout << "🌍 Convert between ALL major measurement units!" << std::endl;
        std::cout << "📚 " << categories.size() << " categories with " << countTotalUnits() << " units total!" << std::endl;
        std::cout << "🔄 Bidirectional conversions with precision" << std::endl;
        std::cout << "🧠 Educational facts about each measurement system" << std::endl;
        std::cout << "💡 Perfect for students, engineers, scientists, and curious minds!" << std::endl;
        std::cout << "================================================" << std::endl << std::endl;
    }

    int countTotalUnits() {
        int total = 0;
        for (const auto& category : categories) {
            total += unitsByCategory[category].size();
        }
        return total;
    }

    void displayCategories() {
        std::cout << "\n📋 AVAILABLE CATEGORIES:" << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
        for (size_t i = 0; i < categories.size(); ++i) {
            std::string category = categories[i];
            int unitCount = unitsByCategory[category].size();
            std::cout << i + 1 << ". " << capitalize(category) << " (" << unitCount << " units)" << std::endl;
        }
        std::cout << (categories.size() + 1) << ". Exit Program" << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
    }

    std::string capitalize(const std::string& str) {
        std::string result = str;
        if (!result.empty()) {
            result[0] = std::toupper(result[0]);
            for (size_t i = 1; i < result.length(); ++i) {
                if (result[i-1] == ' ' || result[i-1] == '_') {
                    result[i] = std::toupper(result[i]);
                } else {
                    result[i] = std::tolower(result[i]);
                }
            }
            // Replace underscores with spaces
            size_t pos;
            while ((pos = result.find('_')) != std::string::npos) {
                result.replace(pos, 1, " ");
            }
        }
        return result;
    }

    void displayUnits(const std::string& category) {
        std::vector<Unit> units = unitsByCategory[category];
        std::cout << "\n📏 " << capitalize(category) << " UNITS (" << units.size() << " total):" << std::endl;
        std::cout << "────────────────────────────────────────────────────────────────────────" << std::endl;
        std::cout << std::left << std::setw(25) << "Unit Name" 
                  << std::setw(10) << "Symbol" 
                  << std::setw(20) << "Base Unit Equivalent" << std::endl;
        std::cout << "────────────────────────────────────────────────────────────────────────" << std::endl;
        
        for (const auto& unit : units) {
            std::cout << std::left << std::setw(25) << unit.name
                      << std::setw(10) << unit.symbol;
            
            if (category == "temperature") {
                std::cout << "Relative scale" << std::endl;
            } else {
                std::cout << std::setw(20) << formatNumber(unit.conversionFactor) << " " 
                          << capitalize(baseUnits[category]) << std::endl;
            }
        }
        std::cout << "────────────────────────────────────────────────────────────────────────" << std::endl;
    }

    std::string formatNumber(double number) {
        if (std::abs(number) < 0.0001 || std::abs(number) > 10000) {
            std::ostringstream oss;
            oss << std::scientific << std::setprecision(3) << number;
            return oss.str();
        } else {
            std::ostringstream oss;
            oss << std::fixed << std::setprecision(4) << number;
            std::string result = oss.str();
            // Remove trailing zeros
            result.erase(result.find_last_not_of('0') + 1, std::string::npos);
            if (result.back() == '.') {
                result.pop_back();
            }
            return result;
        }
    }

    bool convertUnits() {
        int categoryChoice;
        std::cout << "\n🔍 Select conversion category:" << std::endl;
        displayCategories();
        std::cout << "Enter category number: ";
        
        if (!(std::cin >> categoryChoice) || categoryChoice < 1 || categoryChoice > static_cast<int>(categories.size()) + 1) {
            std::cout << "❌ Invalid category choice!" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return false;
        }
        
        if (categoryChoice == static_cast<int>(categories.size()) + 1) {
            return false; // User wants to exit
        }
        
        std::string category = categories[categoryChoice - 1];
        displayUnits(category);
        
        std::string fromUnitSymbol, toUnitSymbol;
        double value;
        
        std::cout << "\n🔄 CONVERSION SETUP" << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
        std::cout << "Enter FROM unit symbol (e.g., m, kg, L): ";
        std::cin >> fromUnitSymbol;
        
        std::cout << "Enter TO unit symbol (e.g., km, lb, gal): ";
        std::cin >> toUnitSymbol;
        
        std::cout << "Enter value to convert: ";
        if (!(std::cin >> value)) {
            std::cout << "❌ Invalid number!" << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return false;
        }
        
        // Find the units
        Unit fromUnit, toUnit;
        bool foundFrom = false, foundTo = false;
        
        for (const auto& unit : unitsByCategory[category]) {
            if (unit.symbol == fromUnitSymbol) {
                fromUnit = unit;
                foundFrom = true;
            }
            if (unit.symbol == toUnitSymbol) {
                toUnit = unit;
                foundTo = true;
            }
        }
        
        if (!foundFrom || !foundTo) {
            std::cout << "❌ One or both unit symbols not found!" << std::endl;
            return false;
        }
        
        // Perform conversion
        double result;
        std::string formula;
        
        if (category == "temperature") {
            result = convertTemperature(value, fromUnit.name, toUnit.name, formula);
        } else {
            // Convert to base unit first, then to target unit
            double inBaseUnits = value * fromUnit.conversionFactor;
            result = inBaseUnits / toUnit.conversionFactor;
            
            // Build formula string properly using stringstream
            std::ostringstream formulaStream;
            formulaStream << value << " " << fromUnit.symbol << " × (" << fromUnit.symbol << "/" << baseUnits[category] 
                         << ") ÷ (" << toUnit.symbol << "/" << baseUnits[category] << ") = " 
                         << result << " " << toUnit.symbol;
            formula = formulaStream.str();
        }
        
        // Display result
        std::cout << "\n✅ CONVERSION RESULT" << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
        std::cout << std::setprecision(10);
        std::cout << value << " " << fromUnit.symbol << " (" << fromUnit.name << ")" << std::endl;
        std::cout << "= " << result << " " << toUnit.symbol << " (" << toUnit.name << ")" << std::endl;
        std::cout << "Formula: " << formula << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
        
        // Show educational fact
        showUnitFact(category, fromUnit.name, toUnit.name);
        
        return true;
    }

    double convertTemperature(double value, const std::string& fromUnit, const std::string& toUnit, std::string& formula) {
        double kelvin;
        
        // Convert from source to Kelvin
        if (fromUnit == "celsius") {
            kelvin = value + 273.15;
            formula = "K = °C + 273.15";
        } else if (fromUnit == "fahrenheit") {
            kelvin = (value - 32) * 5.0/9.0 + 273.15;
            formula = "K = (°F - 32) × 5/9 + 273.15";
        } else if (fromUnit == "rankine") {
            kelvin = value * 5.0/9.0;
            formula = "K = °R × 5/9";
        } else if (fromUnit == "delisle") {
            kelvin = 373.15 - value * 2.0/3.0;
            formula = "K = 373.15 - °De × 2/3";
        } else if (fromUnit == "newton") {
            kelvin = value * 100.0/33.0 + 273.15;
            formula = "K = °N × 100/33 + 273.15";
        } else if (fromUnit == "réaumur") {
            kelvin = value * 5.0/4.0 + 273.15;
            formula = "K = °Ré × 5/4 + 273.15";
        } else if (fromUnit == "rømer") {
            kelvin = (value - 7.5) * 40.0/21.0 + 273.15;
            formula = "K = (°Rø - 7.5) × 40/21 + 273.15";
        } else { // kelvin
            kelvin = value;
            formula = "K = K";
        }
        
        double result;
        std::string tempFormula;
        
        // Convert from Kelvin to target
        if (toUnit == "celsius") {
            result = kelvin - 273.15;
            tempFormula = "°C = K - 273.15";
        } else if (toUnit == "fahrenheit") {
            result = (kelvin - 273.15) * 9.0/5.0 + 32;
            tempFormula = "°F = (K - 273.15) × 9/5 + 32";
        } else if (toUnit == "rankine") {
            result = kelvin * 9.0/5.0;
            tempFormula = "°R = K × 9/5";
        } else if (toUnit == "delisle") {
            result = (373.15 - kelvin) * 3.0/2.0;
            tempFormula = "°De = (373.15 - K) × 3/2";
        } else if (toUnit == "newton") {
            result = (kelvin - 273.15) * 33.0/100.0;
            tempFormula = "°N = (K - 273.15) × 33/100";
        } else if (toUnit == "réaumur") {
            result = (kelvin - 273.15) * 4.0/5.0;
            tempFormula = "°Ré = (K - 273.15) × 4/5";
        } else if (toUnit == "rømer") {
            result = (kelvin - 273.15) * 21.0/40.0 + 7.5;
            tempFormula = "°Rø = (K - 273.15) × 21/40 + 7.5";
        } else { // kelvin
            result = kelvin;
            tempFormula = "K = K";
        }
        
        formula += " → " + tempFormula;
        return result;
    }

    void showUnitFact(const std::string& category, const std::string& fromUnit, const std::string& toUnit) {
        std::cout << "\n💡 UNIT FACTS:" << std::endl;
        std::cout << "────────────────────────────────────────────────" << std::endl;
        
        if (category == "length") {
            std::cout << "• The meter was originally defined as 1/10,000,000 of the distance from the equator to the North Pole." << std::endl;
            if (fromUnit == "light year" || toUnit == "light year") {
                std::cout << "• A light year is about 9.46 trillion kilometers - the distance light travels in one year!" << std::endl;
            }
        } else if (category == "mass") {
            std::cout << "• The kilogram was the last SI unit defined by a physical object (the International Prototype Kilogram) until 2019." << std::endl;
            if (fromUnit == "atomic mass unit" || toUnit == "atomic mass unit") {
                std::cout << "• One atomic mass unit is defined as 1/12 the mass of a carbon-12 atom." << std::endl;
            }
        } else if (category == "volume") {
            std::cout << "• The liter was originally defined as the volume of 1 kilogram of water at 4°C." << std::endl;
            if (fromUnit == "gallon" || toUnit == "gallon") {
                std::cout << "• US and UK gallons are different! 1 US gallon = 3.785 L, 1 UK gallon = 4.546 L." << std::endl;
            }
        } else if (category == "temperature") {
            std::cout << "• The Kelvin scale is absolute - 0 K is absolute zero, the theoretical point where all molecular motion stops." << std::endl;
            if (fromUnit == "fahrenheit" || toUnit == "fahrenheit") {
                std::cout << "• Fahrenheit set 0°F as the freezing point of brine and 100°F as human body temperature (later adjusted)." << std::endl;
            }
        } else if (category == "area") {
            std::cout << "• The hectare is commonly used in agriculture and land measurement worldwide." << std::endl;
            if (fromUnit == "acre" || toUnit == "acre") {
                std::cout << "• One acre is approximately the size of a football field without the end zones." << std::endl;
            }
        } else if (category == "time") {
            std::cout << "• The second is defined by the duration of 9,192,631,770 periods of radiation from a cesium-133 atom." << std::endl;
            if (fromUnit == "planck time" || toUnit == "planck time") {
                std::cout << "• Planck time (5.39 × 10⁻⁴⁴ s) is the smallest meaningful unit of time in physics." << std::endl;
            }
        } else if (category == "speed") {
            std::cout << "• The speed of light in vacuum is exactly 299,792,458 m/s and is the universal speed limit." << std::endl;
            if (fromUnit == "mach" || toUnit == "mach") {
                std::cout << "• Mach 1 is the speed of sound, which varies with temperature and altitude." << std::endl;
            }
        } else if (category == "pressure") {
            std::cout << "• Standard atmospheric pressure at sea level is 101,325 Pa or 1 atm." << std::endl;
            if (fromUnit == "psi" || toUnit == "psi") {
                std::cout << "• Car tire pressure is typically 30-35 psi (207-241 kPa)." << std::endl;
            }
        } else if (category == "energy") {
            std::cout << "• The joule is named after James Prescott Joule, who studied the relationship between heat and mechanical work." << std::endl;
            if (fromUnit == "electronvolt" || toUnit == "electronvolt") {
                std::cout << "• One electronvolt is the energy gained by an electron moving through 1 volt of potential difference." << std::endl;
            }
        } else if (category == "power") {
            std::cout << "• One horsepower was defined by James Watt as the power needed to lift 33,000 pounds one foot in one minute." << std::endl;
            if (fromUnit == "watt" || toUnit == "watt") {
                std::cout << "• A typical LED light bulb uses about 10 watts, while a microwave uses about 1000 watts." << std::endl;
            }
        } else if (category == "data") {
            std::cout << "• Computer storage uses binary (base-2) units (KiB, MiB), while manufacturers often use decimal (base-10) units (KB, MB)." << std::endl;
            if (fromUnit == "yottabyte" || toUnit == "yottabyte") {
                std::cout << "• One yottabyte is about 1 trillion terabytes - more than all digital data ever created!" << std::endl;
            }
        } else if (category == "angle") {
            std::cout << "• The radian is the SI unit for angle and is defined as the angle subtended by an arc equal in length to the radius." << std::endl;
            if (fromUnit == "degree" || toUnit == "degree") {
                std::cout << "• There are 360 degrees in a circle, a number chosen for its many divisors." << std::endl;
            }
        }
        
        std::cout << "────────────────────────────────────────────────" << std::endl;
    }

    void run() {
        displayWelcome();
        bool running = true;
        
        while (running) {
            if (!convertUnits()) {
                running = false;
            }
            
            if (running) {
                std::cout << "\n🔄 Another conversion? (y/n): ";
                char choice;
                std::cin >> choice;
                if (std::tolower(choice) != 'y') {
                    running = false;
                }
            }
        }
        
        std::cout << "\n👋 Thank you for using the Universal Measurement Converter!" << std::endl;
        std::cout << "🌍 Remember: Understanding measurements helps us understand the world!" << std::endl;
        std::cout << "📚 Keep learning and exploring!" << std::endl;
    }
};

int main() {
    std::cout << "🚀 Welcome to the Ultimate Measurement Converter!" << std::endl;
    std::cout << "💡 This program covers ALL major measurement systems worldwide!" << std::endl;
    std::cout << "🔧 No external APIs needed - everything is self-contained!" << std::endl;
    std::cout << "────────────────────────────────────────────────────────────────────────" << std::endl;
    
    UnitConverter converter;
    converter.run();
    
    return 0;
}
