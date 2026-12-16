#include <cctype>
#include <cstddef>
#include <random>
#include <string>

#include "secret.hpp"

namespace dariu_code {

constexpr const char* SECRET = "DARIU";
constexpr std::size_t SECRET_LENGTH = 5;
constexpr const char* ALPHABET = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

inline int letterToValue(char letter) {
    return static_cast<unsigned char>(letter) - 'A';  // A=0, B=1, ..., Z=25
}

inline char valueToLetter(int value) {
    int mod = ((value % 26) + 26) % 26;
    return ALPHABET[mod];
}

inline std::string generateKey(std::size_t length = SECRET_LENGTH) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, 25);

    std::string key;
    key.reserve(length);
    for (std::size_t i = 0; i < length; ++i) {
        key += ALPHABET[dist(gen)];
    }
    return key;
}

std::string generateFinalCode() {
    std::string key = generateKey(SECRET_LENGTH);
    std::string encoded;
    encoded.reserve(SECRET_LENGTH * 2);

    for (std::size_t i = 0; i < SECRET_LENGTH; ++i) {
        int keyValue = letterToValue(key[i]);
        int secretValue = letterToValue(SECRET[i]);
        char encodedLetter = valueToLetter(keyValue + secretValue);

        encoded += key[i];
        encoded += encodedLetter;
    }

    return encoded;  // 10 letters
}

ValidationResult validateFinalCode(const std::string& enteredCode) {
    std::string sanitizedCode;
    sanitizedCode.reserve(enteredCode.size());
    for (unsigned char ch : enteredCode) {
        unsigned char up = static_cast<unsigned char>(std::toupper(ch));
        if (up >= 'A' && up <= 'Z') {
            sanitizedCode += static_cast<char>(up);
        }
    }

    constexpr std::size_t expectedLength = SECRET_LENGTH * 2;  // 10 letters for "DARIU"
    if (sanitizedCode.size() != expectedLength) {
        return {false, "Invalid length (expected 10 letters)."};
    }

    std::string recoveredSecret;
    recoveredSecret.reserve(SECRET_LENGTH);
    for (std::size_t i = 0; i < sanitizedCode.size(); i += 2) {
        char keyLetter = sanitizedCode[i];
        char encodedLetter = sanitizedCode[i + 1];

        int keyValue = letterToValue(keyLetter);
        int encodedValue = letterToValue(encodedLetter);
        recoveredSecret += valueToLetter(encodedValue - keyValue);
    }

    if (recoveredSecret == SECRET) {
        return {true, "Reached the end!"};
    }

    return {false, "Code does not match."};
}

}  // namespace dariu_code