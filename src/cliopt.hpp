#pragma once
#ifndef CLIOPT_H
#define CLIOPT_H

#include <cxxopts.hpp>

auto parseCliOpt(int argc, char** argv) {
    cxxopts::Options* options = new cxxopts::Options("clicalc", "A simple command line calculator");

    options->add_options()
        ("i,input", "Input expression", cxxopts::value<std::string>())
        ("v,verbose", "Enable verbose output", cxxopts::value<bool>()->default_value("false"))
        ("c,unit_convert", "Unit conversion mode, no calculation", cxxopts::value<bool>()->default_value("false"))
        ("u1,unit_from", "Unit to convert from", cxxopts::value<std::string>()->default_value(""))
        ("u2,unit_to", "Unit to convert to", cxxopts::value<std::string>()->default_value(""))
        ("h,help", "Print help");
    
    options->parse_positional({"input"});
    return options->parse(argc, argv);
}

void assertFullOpts(const cxxopts::ParseResult& result) {
    if (!result.count("input")) {
        throw std::invalid_argument("Input expression is required. Use -i or --input to specify the expression.");
    }
    if (result["unit_convert"].as<bool>()) {
        if (!result.count("unit_from") || !result.count("unit_to")) {
            throw std::invalid_argument("Both --unit_from and --unit_to must be specified in unit conversion mode.");
        }
    }
}

#endif // CLIOPT_H