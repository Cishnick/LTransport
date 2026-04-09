#pragma once

#include <QJsonDocument>
#include "forecast_model/forecast_info.h"

namespace details {
std::vector<ForecastRouteItem> parse_forecasts(QJsonDocument json_doc);
}
