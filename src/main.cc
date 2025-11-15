#include <iostream>
#include <string>
#include "cliopt.hpp"
#include "streamer.hpp"
#include "calNode.hpp"
#include "charVec.hpp"
#include "rpn.hpp"
#include "cal.hpp"

int main(int argc, char* argv[]) {
    double res;
    auto options = parseCliOpt(argc, argv);

    auto verbose = options["verbose"].as<bool>();
    auto input = options["input"].as<std::string>();
    if (!(verbose == true)) {
        StreamSuppressor sp(std::cout);
        auto stack2 = rPN(input);
        auto parsed = parseVector(stack2);
        res = cal(parsed);
    }
    else {
        auto stack2 = rPN(input);
        auto parsed = parseVector(stack2);
        res = cal(parsed);
    }

    std::cout << input << res;
    std::cout << "\r\n";
    return 0;
}