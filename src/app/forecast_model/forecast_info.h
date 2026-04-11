#pragma once

#include "route_direction.h"
#include "routes_model/route.h"

struct ForecastRouteItem
{
    RouteDirection direction;
	Route route;

	std::vector<unsigned> time_to_arrive;
};
