#include "rpn.hpp"
#include <vector>
#include <map>

std::vector<char>& rPN(std::string input) {
    /* 
    Reverse Polish Notation Algorithm Implementation
    1. Initialize an empty operator stack and an empty output list.
    2. For each token in the input expression:
        a. If the token is a number, add it to the output list.
        b. If the token is an operator, pop operators from the stack to the output list
              while they have greater or equal precedence than the current operator,
              then push the current operator onto the stack.
        c. If the token is a left parenthesis '(', push it onto the stack.
        d. If the token is a right parenthesis ')', pop operators from the stack to
              the output list until a left parenthesis is encountered on the stack.
    3. After processing all tokens, pop any remaining operators from the stack to the output list.
    4. The output list now contains the expression in Reverse Polish Notation.
    */
    std::vector<char> ops = {'+', '-', 'x', '*', '/', '(', ')'};
    std::map<char, int> precedence = {
        {'(', 0},
        {'+', 1},
        {'-', 1},
        {'x', 2},
        {'*', 2},
        {'/', 2},
        {')', 3}
    };
    std::vector<char>& stack1 = *new std::vector<char>();
    std::vector<char>& stack2 = *new std::vector<char>();
    for (size_t i = 0; i <= input.size(); ++i) {
        char ch = input[i];
        if (std::isdigit(ch) || ch == '.') {
            stack2.push_back(ch);
        } 
        else if (ch == '=' || ch == '\0') {
            while (!stack1.empty()) {
                char op = stack1.back();
                stack1.pop_back();
                stack2.push_back(op);
            }
            break;
        } 
        else if (stack1.empty()) {
                stack1.push_back(ch);
                stack2.push_back('&');
                continue;
        } 
        else if (precedence[ch] > precedence[stack1.back()] && ch != ')') {
                stack1.push_back(ch);
                stack2.push_back('&');
        } 
        else {
            if (ch == '('){
                stack1.push_back(ch);
                stack2.push_back('&');
                continue;
            }
            while (!stack1.empty()) {
                char op = stack1.back();
                stack1.pop_back();
                if (op == '(') {
                    break;
                }
                stack2.push_back(op);
            }
            stack1.push_back(ch);
        }
    }
    return stack2;
}