#pragma once

#include <QJsonDocument>
#include "stop_list_model/stop_info.h"

namespace details {
std::vector<StopInfo> parse_stop_list(QJsonDocument json_doc);
}
