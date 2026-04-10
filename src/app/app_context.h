#pragma once

#include "routes_model/route.h"
#include "stop_list_model/stop_info.h"


struct AppContext {
    const Route* current_route;
    const StopInfo* current_stop;
};
