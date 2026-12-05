#include "ConverterUtils.hpp"
#include <cctype>
#include <iostream>
#include <limits>
#include <sstream>

void PrintImpossible() {
    std::cout << "char: impossible" << std::endl;
    std::cout << "int: impossible" << std::endl;
    std::cout << "float: impossible" << std::endl;
    std::cout << "double: impossible" << std::endl;
}

template <typename T>
static bool ParseNumber(const std::string& value, T& number) {
    std::istringstream input(value);

    input >> number;
    return !input.fail() && input.eof();
}

template <typename T>
static std::string FormatNumber(T number) {
    std::ostringstream output;

    output << number;
    std::string result = output.str();
    if (result.find('.') == std::string::npos) {
        std::string::size_type exponent = result.find_first_of("eE");
        if (exponent == std::string::npos)
            result += ".0";
        else
            result.insert(exponent, ".0");
    }
    return result;
}

template <typename T>
static void PrintConversions(T number) {
    if (number != number) {
        std::cout << "char: impossible" << std::endl;
        std::cout << "int: impossible" << std::endl;
        std::cout << "float: nanf" << std::endl;
        std::cout << "double: nan" << std::endl;
        return;
    }
    long double value = static_cast<long double>(number);
    if (value == std::numeric_limits<long double>::infinity()
        || value == -std::numeric_limits<long double>::infinity()) {
        std::string sign = value < 0 ? "-" : "+";
        std::cout << "char: impossible" << std::endl;
        std::cout << "int: impossible" << std::endl;
        std::cout << "float: " << sign << "inff" << std::endl;
        std::cout << "double: " << sign << "inf" << std::endl;
        return;
    }
    if (value <= static_cast<long double>(std::numeric_limits<char>::min()) - 1
        || value >= static_cast<long double>(std::numeric_limits<char>::max()) + 1)
        std::cout << "char: impossible" << std::endl;
    else {
        char character = static_cast<char>(number);
        if (std::isprint(static_cast<unsigned char>(character)))
            std::cout << "char: '" << character << "'" << std::endl;
        else
            std::cout << "char: Non displayable" << std::endl;
    }
    if (value <= static_cast<long double>(std::numeric_limits<int>::min()) - 1
        || value >= static_cast<long double>(std::numeric_limits<int>::max()) + 1)
        std::cout << "int: impossible" << std::endl;
    else
        std::cout << "int: " << static_cast<int>(number) << std::endl;
    if (value < -static_cast<long double>(std::numeric_limits<float>::max())
        || value > static_cast<long double>(std::numeric_limits<float>::max()))
        std::cout << "float: impossible" << std::endl;
    else
        std::cout << "float: " << FormatNumber(static_cast<float>(number))
            << "f" << std::endl;
    std::cout << "double: " << FormatNumber(static_cast<double>(number))
        << std::endl;
}

void ConvertChar(const std::string& value) {
    PrintConversions(value[0]);
}

void ConvertInt(const std::string& value) {
    int number;

    if (!ParseNumber(value, number)) {
        PrintImpossible();
        return;
    }
    PrintConversions(number);
}

void ConvertFloat(const std::string& value) {
    float number;

    if (value == "nanf")
        number = std::numeric_limits<float>::quiet_NaN();
    else if (value == "+inff")
        number = std::numeric_limits<float>::infinity();
    else if (value == "-inff")
        number = -std::numeric_limits<float>::infinity();
    else if (!ParseNumber(value.substr(0, value.size() - 1), number)) {
        PrintImpossible();
        return;
    }
    PrintConversions(number);
}

void ConvertDouble(const std::string& value) {
    double number;

    if (value == "nan")
        number = std::numeric_limits<double>::quiet_NaN();
    else if (value == "+inf")
        number = std::numeric_limits<double>::infinity();
    else if (value == "-inf")
        number = -std::numeric_limits<double>::infinity();
    else if (!ParseNumber(value, number)) {
        PrintImpossible();
        return;
    }
    PrintConversions(number);
}
