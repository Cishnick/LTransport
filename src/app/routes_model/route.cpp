#include "route.h"

QString Route::to_string() const
{
	std::string vehicle_type;
	switch (type)
	{
		case Bus: vehicle_type = "🚌 №"; break;
		case Trolleybus: vehicle_type = "🚎 №"; break;
		case Tram: vehicle_type = "🚃 №"; break;
		case Minibus: vehicle_type = "🚐 №"; break;
	}
	return QString::fromStdString(vehicle_type + number);
}
