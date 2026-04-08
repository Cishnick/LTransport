#pragma once

#include <string>


struct StopInfo {
    std::string name;
    int id;

    std::string to_string() const;
};
