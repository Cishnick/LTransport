#pragma once

#include <QJsonDocument>

#include "routes_model/route.h"

namespace details
{
Route::Type parse_route_type(int type);

std::vector<Route> parse_routes(QJsonDocument json_doc);
} // namespace details
