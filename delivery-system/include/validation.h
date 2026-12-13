#pragma once
#include <stdexcept>
#include <string>

/// Report a bad value or an action that the app cannot take.
class DeliveryError : public std::invalid_argument {
public:
    /// Use the error message from the caller.
    using std::invalid_argument::invalid_argument;
};

/// Return true for a single line with at least one character other than white space.
inline bool validText(const std::string& text) {
    return text.find_first_not_of(" \t\r\n\v\f") != std::string::npos
        && text.find_first_of("\r\n") == std::string::npos;
}
