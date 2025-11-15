#pragma once
#ifndef PROC_H
#define PROC_H

#include <cmath>
#include <map>
#include <string>
#include <vector>
#include "rpn.hpp"
#include "calNode.hpp"
#include "cal.hpp"

double ultimate_proc(const std::string& input) {
    auto stack2 = rPN(input);
    auto parsed = parseVector(stack2);
    double res = cal(parsed);
    return res;
}

const std::map<std::string, double(*)(double)> MATH_FUNC_MAP = { \
    {"sin", std::sin}, \
    {"cos", std::cos}, \
    {"tan", std::tan}, \
    {"asin", std::asin}, \
    {"acos", std::acos}, \
    {"atan", std::atan}, \
    {"sinh", std::sinh}, \
    {"cosh", std::cosh}, \
    {"tanh", std::tanh}, \
    {"log", std::log}, \
    {"log10", std::log10}, \
    {"exp", std::exp}, \
    {"sqrt", std::sqrt} \
};

const std::vector<std::string> MATH_FUNC_LIST = { \
    "sin", "cos", "tan", "asin", "acos", "atan", \
    "sinh", "cosh", "tanh", "log", "log10", "exp", "sqrt" \
};

std::string& convertMathExp2Digits(std::string& input) {
    std::string temp = "";
    std::string result = "";
    for (size_t i = 0; i < input.size(); ++i) {
        if (std::isalpha(input[i])) {
            // Two milestones:
            // 1. Extract the function name
            // 2. Find the right parenthesis and extract the inner expression
            temp += input[i];
            // If temp.size() > 2, check if it matches any function name
            if (temp.size() <= 2) {
                continue;
            }
            // Special case for "log" since it can be "log" or "log10"
            else if (temp == "log") {
                if (i + 2 < input.size() && input.substr(i + 1, 2) == "10") {
                    temp += "10";
                    i += 2;
                }
            }
            // Check if temp matches any function name
            for (const auto& func_name : MATH_FUNC_LIST) {
                if (temp == func_name) {
                    // Found a function name
                    // Now find the matching parenthesis
                    size_t j = i + 1;
                    if (j < input.size() && input[j] == '(') {
                        int paren_count = 1;
                        std::string inner_exp = "";
                        ++j; // Move past the opening parenthesis
                        while (j < input.size() && paren_count > 0) {
                            if (input[j] == '(') {
                                ++paren_count;
                            } else if (input[j] == ')') {
                                --paren_count;
                            }
                            if (paren_count > 0) {
                                inner_exp += input[j];
                            }
                            ++j;
                        }
                        // Now inner_exp contains the expression inside the parentheses
                        // Recursively convert the inner expression
                        auto converted_inner_exp = convertMathExp2Digits(inner_exp);
                        double inner_value = ultimate_proc(converted_inner_exp);
                        double func_result = MATH_FUNC_MAP.at(func_name)(inner_value);
                        result += std::to_string(func_result);
                        i = j - 1; // Update i to the position after the closing parenthesis
                    } else {
                        // Malformed expression, just append the function name
                        result += temp;
                    }
                    temp.clear();
                    break;
                }
            }
        } else {
            result += input[i];
        }
    }
    std::string& final_result = *new std::string(result);
    return final_result;
}

#endif // PROC_H