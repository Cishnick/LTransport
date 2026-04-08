#pragma once

#include "routes_model/route.h"

#include <QJsonDocument>

namespace details {
std::vector<Route> parse_routes(QJsonDocument json_doc);
}
