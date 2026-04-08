#include "stop_info.h"

std::string StopInfo::to_string() const
{
	return name + " (" + std::to_string(id) + ")";
}
