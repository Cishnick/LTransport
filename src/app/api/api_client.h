#pragma once

#include "forecast_model/forecast_info.h"
#include "routes_model/route.h"
#include "stop_list_model/stop_info.h"
#include <QNetworkAccessManager>
#include <QObject>

class ApiClient : public QObject {
  Q_OBJECT

public:
  void fetch_routes();
  const std::vector<Route>& routes() const& noexcept;

  void fetch_stops(const Route& route);
  const std::vector<StopInfo>& stops() const& noexcept;

  void fetch_forecasts(const StopInfo& stop);
  const std::vector<ForecastRouteItem>& forecasts() const& noexcept;

signals:
  void routes_fetched();
  void stops_fetched();
  void forecasts_fetched();

private:
  QNetworkAccessManager network_manager_;
  std::vector<Route> routes_;
  std::vector<StopInfo> stops_;
  std::vector<ForecastRouteItem> forecasts_;
};
