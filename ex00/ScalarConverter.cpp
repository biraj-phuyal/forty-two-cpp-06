#include "ScalarConverter.hpp"
#include "ConverterUtils.hpp"

ScalarConverter::ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter& other) {
    (void)other;
}

ScalarConverter& ScalarConverter::operator=(const ScalarConverter& other) {
    (void)other;
    return *this;
}

ScalarConverter::~ScalarConverter() {}

void ScalarConverter::convert(const std::string& value) {
    if (FindChar(value))
        ConvertChar(value);
    else if (FindInt(value))
        ConvertInt(value);
    else if (FindFloat(value))
        ConvertFloat(value);
    else if (FindDouble(value))
        ConvertDouble(value);
    else
        PrintImpossible();
}
