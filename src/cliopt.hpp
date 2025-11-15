#pragma once
#ifndef CLIOPT_H
#define CLIOPT_H

#include <cxxopts.hpp>

auto parseCliOpt(int argc, char** argv) {
    cxxopts::Options* options = new cxxopts::Options("clicalc", "A simple command line calculator");
    options->add_options()
        ("i,input", "Input expression", cxxopts::value<std::string>())
        ("v,verbose", "Enable verbose output")
        ("h,help", "Print help");
    
    options->parse_positional({"input"});

    return options->parse(argc, argv);
}

#endif // CLIOPT_H