#include "api_client.h"
#include <QUrl>
#include <QUrlQuery>

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>

#include "api/details/routes_parser.h"
#include "api/details/stop_list_parser.h"

namespace
{
constexpr auto get_routes_url{"http://map.nskgortrans.ru/listmarsh.php?r="};
constexpr auto get_trasses_url{"http://map.nskgortrans.ru/trasses.php"};

int type_to_id(Route::Type type) {
    switch(type) {
        case Route::Bus: return 1;
        case Route::Trolleybus: return 2;
        case Route::Tram: return 3;
        case Route::Minibus: return 8;
    }
    return 0;
}

} // namespace

void ApiClient::fetch_routes()
{
	auto *reply = network_manager_.get(QNetworkRequest{QUrl{get_routes_url}});
	connect(reply,
	        &QNetworkReply::finished,
	        this,
	        [this, reply]
	        {
				routes_ = details::parse_routes(QJsonDocument::fromJson(reply->readAll()));
				emit routes_fetched();

				reply->deleteLater();
			});
}

const std::vector<Route> &ApiClient::routes() const & noexcept
{
	return routes_;
}

void ApiClient::fetch_stops(const Route& route) {
    QUrl url{get_trasses_url};

    QUrlQuery query;
    query.addQueryItem("r",QString{"%1-%2-%3-%2|"}.arg(type_to_id(route.type)).arg(QString::fromStdString(route.marsh)).arg("W"));
    url.setQuery(std::move(query));

    auto *reply = network_manager_.get(QNetworkRequest{std::move(url)});
	connect(reply,
	        &QNetworkReply::finished,
	        this,
	        [this, reply]
	        {
				stops_ = details::parse_stop_list(QJsonDocument::fromJson(reply->readAll()));
				emit stops_fetched();

				reply->deleteLater();
			});
}

const std::vector<StopInfo> &ApiClient::stops() const& noexcept {
    return stops_;
}
