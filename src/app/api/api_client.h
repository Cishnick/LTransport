#pragma once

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

signals:
  void routes_fetched();
  void stops_fetched();

private:
  QNetworkAccessManager network_manager_;
  std::vector<Route> routes_;
  std::vector<StopInfo> stops_;
};
