#ifndef CONVERTERUTILS_HPP
#define CONVERTERUTILS_HPP

#include <string>

bool FindChar(const std::string& value);
bool FindInt(const std::string& value);
bool FindFloat(const std::string& value);
bool FindDouble(const std::string& value);

void ConvertChar(const std::string& value);
void ConvertInt(const std::string& value);
void ConvertFloat(const std::string& value);
void ConvertDouble(const std::string& value);
void PrintImpossible();

#endif
