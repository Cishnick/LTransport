#include "forecast_list_model.h"

#include <algorithm>

#include "forecast_model/forecast_info.h"

namespace
{
auto forecast_to_string(const ForecastRouteItem &forecast)
{
	QString direction = forecast.direction == ForecastRouteItem::Direction::A ? "(A)" : "(B)";
	QString prefix = forecast.route.to_string() + direction;
	for (const auto &time : forecast.time_to_arrive)
	{
		prefix += " " + QString::number(time) + "мин";
	}
	return prefix;
}
} // namespace

int ForecastListModel::rowCount(const QModelIndex &parent) const
{
	return forecasts_.size();
}

QVariant ForecastListModel::data(const QModelIndex &index, int role) const
{
	if (!index.isValid())
		return {};

	if (role != Qt::UserRole)
		return {};

	return forecast_to_string(forecasts_[index.row()]);
}

QHash<int, QByteArray> ForecastListModel::roleNames() const
{
	return {{Qt::UserRole, "name"}};
}

void ForecastListModel::set_forecast_list(std::vector<ForecastRouteItem> forecasts)
{
	beginResetModel();
	forecasts_ = std::move(forecasts);
	endResetModel();
}

const std::vector<ForecastRouteItem> &ForecastListModel::forecasts() const & noexcept
{
	return forecasts_;
}
