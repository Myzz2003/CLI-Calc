#pragma once
#ifndef CALNODE_H
#define CALNODE_H

#include <vector>

struct calNode
{
    /* data */
    double num;
    char op;
    bool isNum; // true for number, false for operator
    bool isEnd; // true for end of expression
};

void calNodeio(const calNode& nodes);
std::vector<calNode>& parseVector(std::vector<char>& vec);

#endif // CALNODE_H