#include "route.h"

QString Route::to_string() const
{
	std::string vehicle_type;
	switch (type)
	{
		case Bus: vehicle_type = "Автобус №"; break;
		case Trolleybus: vehicle_type = "Троллейбус №"; break;
		case Tram: vehicle_type = "Трамвай №"; break;
		case Minibus: vehicle_type = "Маршрутка №"; break;
	}
	return QString::fromStdString(vehicle_type + number);
}
