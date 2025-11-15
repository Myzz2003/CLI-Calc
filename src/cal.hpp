#pragma once
#ifndef CAL_H
#define CAL_H

#include <iostream>
#include <vector>
#include "calNode.hpp"

template<typename T>
T omni_cal(T& a, T& b, char& op) {
    T c = a; // default c = a
    if(op == '+'){
        c = a+b;
    } else if (op == '-') {
        c = a-b;
    } else if (op == 'x' || op == '*') {
        c = a*b;
    } else if (op == '/') {
        c = a/b;
    } else {
        std::cerr << "Unknown operator: " << op << "\r\n";
    }
    return c;
}

double cal(std::vector<calNode>& nodes) {
    std::vector<double> num_stack;
    size_t count = 0;
    for (auto& node : nodes) {
        if (node.isNum) {
            num_stack.push_back(node.num);
        } 
        else if (!node.isNum && !node.isEnd) {
            if (node.op == ')') {
                continue;
            }
            double b = num_stack.back(); num_stack.pop_back();
            double a = num_stack.back(); num_stack.pop_back();
            double result = omni_cal(a, b, node.op);
            num_stack.push_back(result);
            std::cout << "Step[" << count++ << "]: " << a << ' ' << node.op << ' ' << b << " = " << result << "\r\n";
        }
    }
    return num_stack.back();
}


#endif // CAL_H