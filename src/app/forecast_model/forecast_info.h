#pragma once

#include "routes_model/route.h"

struct ForecastRouteItem
{
	enum class Direction
	{
		A,
		B
	} direction;
	Route route;

	std::vector<unsigned> time_to_arrive;
};
