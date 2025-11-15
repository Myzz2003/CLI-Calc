#pragma once
#ifndef CHARVEC_H
#define CHARVEC_H

#include <vector>
#include <iostream>

double charvecToDouble(std::vector<char>& vec);

template<typename T>
void vectorio(std::vector<T>& vec);

#endif // CHARVEC_H