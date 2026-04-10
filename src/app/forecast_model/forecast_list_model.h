#pragma once

#include <qqmlintegration.h>
#include <QAbstractListModel>
#include "forecast_model/forecast_info.h"


class ForecastListModel : public QAbstractListModel {
    Q_OBJECT
    QML_ELEMENT

public:
    int rowCount(const QModelIndex &parent) const override;
	QVariant data(const QModelIndex &index, int role) const override;
	QHash<int, QByteArray> roleNames() const override;

	void set_forecast_list(std::vector<ForecastRouteItem> forecasts);

	const std::vector<ForecastRouteItem>& forecasts() const& noexcept;

private:
    std::vector<ForecastRouteItem> forecasts_;
};
