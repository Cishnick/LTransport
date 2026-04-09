#include "forecast_parser.h"

#include <QJsonArray>
#include <QJsonObject>

#include "api/details/routes_parser.h"
#include "forecast_model/forecast_info.h"
#include "routes_model/route.h"

std::vector<ForecastRouteItem> details::parse_forecasts(QJsonDocument json_doc)
{
	std::vector<ForecastRouteItem> forecasts;

	const QJsonArray routes = json_doc.object()["routes"].toArray();
	if (routes.isEmpty())
		return forecasts;

	for (const auto &route_json : routes)
	{
		ForecastRouteItem forecast;

		auto route_obj = route_json.toObject();

		if (auto title_json = route_obj["title"].toString(); !title_json.isEmpty())
			forecast.route.number = title_json.toStdString();

		if (auto marsh_json = route_obj["marsh"].toString(); !marsh_json.isEmpty())
			forecast.route.marsh = marsh_json.toStdString();

		if (auto type_json = route_obj["typetr"].toString(); !type_json.isEmpty())
			forecast.route.type = parse_route_type(type_json.toUInt() - 1);

		if (auto direction = route_obj["direction"].toString(); !direction.isEmpty())
			forecast.direction = direction == "A" ? ForecastRouteItem::Direction::A : ForecastRouteItem::Direction::B;

		for (const auto &marker_json : route_obj["markers"].toArray())
			if (auto time_obj = marker_json.toObject()["time"]; !time_obj.isNull())
				forecast.time_to_arrive.emplace_back(time_obj.toInt());

		forecasts.emplace_back(std::move(forecast));
	}

	return forecasts;
}
