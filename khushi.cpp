#include <iostream>
#include <fstream>
#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

// Convert a digit character to its numeric value
int charToDigit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    else if (c >= 'A' && c <= 'Z') return 10 + (c - 'A');
    else if (c >= 'a' && c <= 'z') return 10 + (c - 'a');
    else return -1; // invalid character
}

// Convert number string in given base to decimal integer
int convertToDecimal(const std::string& numStr, int base) {
    int result = 0;
    for (char c : numStr) {
        int digit = charToDigit(c);
        if (digit < 0 || digit >= base) {
            std::cerr << "Invalid digit '" << c << "' for base " << base << "\n";
            return -1; // error
        }
        result = result * base + digit;
    }
    return result;
}

int main() {
    std::ifstream file("roots.json");
    if (!file.is_open()) {
        std::cerr << "Failed to open roots.json\n";
        return 1;
    }

    json j;
    file >> j;

    // root 'c' corresponds to key "3"
    if (j.contains("3")) {
        std::string baseStr = j["3"]["base"];
        std::string valueStr = j["3"]["value"];

        int base = std::stoi(baseStr);
        int decimalValue = convertToDecimal(valueStr, base);

        if (decimalValue >= 0) {
            std::cout << decimalValue << "\n"; // print root c in decimal
        } else {
            std::cerr << "Error converting root c value\n";
        }
    } else {
        std::cerr << "Root c not found in JSON\n";
    }

    return 0;
}
