#include "route.h"

QString Route::to_string() const
{
	std::string vehicle_type;
	switch (type)
	{
		case Bus: vehicle_type = "Авт. №"; break;
		case Trolleybus: vehicle_type = "Трол. №"; break;
		case Tram: vehicle_type = "Трам. №"; break;
		case Minibus: vehicle_type = "Марш. №"; break;
	}
	return QString::fromStdString(vehicle_type + number);
}
