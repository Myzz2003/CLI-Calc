#include "calNode.hpp"
#include "charVec.hpp"
#include <iostream>
#include <vector>

void calNodeio(const calNode& nodes) {
    std::cout << "NODE - ";
    if (nodes.isNum) {
        std::cout << "Num: " << nodes.num << "\r\n";
    } else if (!nodes.isNum && !nodes.isEnd) {
        std::cout << "Op: " << nodes.op << "\r\n";
    } else if (nodes.isEnd) {
        std::cout << "End of Expression\r\n";
    }
}

std::vector<calNode>& parseVector(std::vector<char>& vec) {
    std::vector<char> temp;
    std::vector<calNode>& nodes = *new std::vector<calNode>();
    for (size_t i = 0; i < vec.size(); ++i) {
        if (std::isdigit(vec[i]) || vec[i] == '.') {
            temp.push_back(vec[i]);
        } else {
            if (!temp.empty()) {
                nodes.push_back({charvecToDouble(temp), '\0', true, false});
                temp.clear();
            } 
            if (vec[i] != '&' && vec[i] != '=' && vec[i] != '\0') {
                nodes.push_back({0.0, vec[i], false, false});
            } else if (vec[i] == '=' || vec[i] == '\0') {
                nodes.push_back({0.0, '\0', false, true});
                break;
            }
        }

    }
    if (!temp.empty()) {
        nodes.push_back({charvecToDouble(temp), '\0', true, false});
        temp.clear();
    }
    return nodes;
}