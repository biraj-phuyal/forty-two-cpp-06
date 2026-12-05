#include "ConverterUtils.hpp"
#include <cctype>

bool FindChar(const std::string& value) {
    return (value.size() == 1
        && std::isprint(static_cast<unsigned char>(value[0]))
        && !std::isdigit(static_cast<unsigned char>(value[0])));
}

bool FindInt(const std::string& value) {
    std::string::size_type i = 0;

    if (value.empty())
        return false;
    if (value[i] == '+' || value[i] == '-')
        ++i;
    if (i == value.size())
        return false;
    for (i = i; i < value.size(); ++i) {
        if (value[i] < '0' || value[i] > '9')
            return false;
    }
    return true;
}

static bool FindDecimal(const std::string& value) {
    std::string::size_type i = 0;
    bool digits = false;
    bool decimal = false;
    bool exponent = false;

    if (value.empty())
        return false;
    if (value[i] == '+' || value[i] == '-')
        ++i;
    while (i < value.size() && value[i] >= '0' && value[i] <= '9') {
        digits = true;
        ++i;
    }
    if (i < value.size() && value[i] == '.') {
        decimal = true;
        ++i;
        while (i < value.size() && value[i] >= '0' && value[i] <= '9') {
            digits = true;
            ++i;
        }
    }
    if (!digits)
        return false;
    if (i < value.size() && (value[i] == 'e' || value[i] == 'E')) {
        exponent = true;
        ++i;
        if (i < value.size() && (value[i] == '+' || value[i] == '-'))
            ++i;
        std::string::size_type start = i;
        while (i < value.size() && value[i] >= '0' && value[i] <= '9')
            ++i;
        if (i == start)
            return false;
    }
    return i == value.size() && (decimal || exponent);
}

bool FindFloat(const std::string& value) {
    if (value == "nanf" || value == "+inff" || value == "-inff")
        return true;
    return value.size() > 1 && value[value.size() - 1] == 'f'
        && FindDecimal(value.substr(0, value.size() - 1));
}

bool FindDouble(const std::string& value) {
    if (value == "nan" || value == "+inf" || value == "-inf")
        return true;
    return FindDecimal(value);
}
