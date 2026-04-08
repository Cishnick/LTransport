#pragma once

#include <QString>

struct Route {
    enum Type {
        Bus,
        Trolleybus,
        Tram,
        Minibus
    } type;

    std::string number;
    std::string marsh;

    QString to_string() const;
};
