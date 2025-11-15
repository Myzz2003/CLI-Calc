#include <iostream>
#include <string>
#include "cliopt.hpp"
#include "streamer.hpp"
#include "calNode.hpp"
#include "rpn.hpp"
#include "cal.hpp"
#include "uconv.hpp"
#include "proc.hpp"

int main(int argc, char* argv[]) {
    double res = 0.0; // Set a default value
    auto options = parseCliOpt(argc, argv);

    // Assert if required options are missing or invalid
    assertFullOpts(options);

    auto input = options["input"].as<std::string>();
    auto verbose = options["verbose"].as<bool>();
    auto unit_convert_flag = options["unit_convert"].as<bool>();
    auto expression = input;
    if (unit_convert_flag == true) {
        input = convertMathExp2Digits(input);
        if (verbose == true) {
            std::cout << "Unit conversion mode enabled. No calculation will be performed.\r\n";
            std::cout << "Converting from " << options["unit_from"].as<std::string>()
                      << " to " << options["unit_to"].as<std::string>() << "\r\n";
        }
        double value = std::stod(input);
        try {
            double converted_value = unit_convert<double>(options["unit_from"].as<std::string>(),
                                                                options["unit_to"].as<std::string>(),
                                                                value);
            std::cout << value << " " << options["unit_from"].as<std::string>()
                      << " = " << converted_value << " " << options["unit_to"].as<std::string>() << "\r\n";
        } catch (const std::invalid_argument& e) {
            std::cerr << "Error: " << e.what() << "\r\n";
            return 1;
        }
        return 0;
    }

    // Patch input if it is not ends with '='
    if (input.back() != '=') {
        input += '=';
        expression += '=';
    }

    if (!(verbose == true)) {
        StreamSuppressor sp(std::cout);
        auto exp = convertMathExp2Digits(input);
        res = ultimate_proc(exp);
    }
    else {
        std::cout << "Verbose mode enabled.\r\n";
        std::cout << "Input Expression: " << expression << "\r\n";
        auto exp = convertMathExp2Digits(input);
        res = ultimate_proc(exp);
    }

    std::cout << expression << res;
    std::cout << "\r\n";
    return 0;
}