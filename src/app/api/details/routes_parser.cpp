#include "routes_parser.h"

#include <QJsonArray>
#include <QJsonObject>

namespace
{
void parse_ways(QJsonArray ways, std::vector<Route> &routes, Route::Type type)
{
	for (const auto &way : ways)
	{
		Route route{.type = type};
		auto way_obj = way.toObject();

		if (const auto name = way_obj.find("name"); name != way_obj.end())
			route.number = name->toString().toStdString();

		if (const auto marsh = way_obj.find("marsh"); marsh != way_obj.end())
			route.marsh = marsh->toString().toStdString();

		routes.emplace_back(std::move(route));
	}
}

} // namespace


Route::Type details::parse_route_type(int type)
{
	switch (type)
	{
		case 0: return Route::Bus;
		case 1: return Route::Trolleybus;
		case 2: return Route::Tram;
		case 7: return Route::Minibus;
	}

	assert(false);
	return Route::Bus;
}

std::vector<Route> details::parse_routes(QJsonDocument json_doc)
{
	std::vector<Route> routes;
	for (const auto &group : json_doc.array())
	{
		auto group_obj = group.toObject();

		Route::Type route_type;

		if (const auto found_type = group_obj.find("type"); found_type != group_obj.end())
			route_type = parse_route_type(found_type->toInt());
		else
		    continue;

		if (const auto found_ways = group_obj.find("ways"); found_ways != group_obj.end())
			parse_ways(found_ways->toArray(), routes, route_type);
	}

	return routes;
}
