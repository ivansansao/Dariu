#pragma once

#include <string>

namespace dariu_code {

struct ValidationResult {
    bool valid;
    std::string message;
};

std::string generateFinalCode();
ValidationResult validateFinalCode(const std::string& enteredCode);

}  // namespace dariu_code