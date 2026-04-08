#include "stop_list_parser.h"

#include <QJsonArray>
#include <QJsonObject>

std::vector<StopInfo> details::parse_stop_list(QJsonDocument json_doc)
{
	std::vector<StopInfo> stops;

	const QJsonArray trasses = json_doc.object()["trasses"].toArray();
	if (trasses.isEmpty())
		return stops;

	const QJsonArray r = trasses[0].toObject()["r"].toArray();
	if (r.isEmpty())
		return stops;

	const QJsonArray points = r[0].toObject()["u"].toArray();

	for (const QJsonValue &val : points)
	{
		const QJsonObject point = val.toObject();
		if (point.contains("id") && point.contains("n"))
		{
			stops.emplace_back(StopInfo{.name = point["n"].toString().toStdString(), .id = point["id"].toString().toInt()});
		}
	}

	return stops;
}
