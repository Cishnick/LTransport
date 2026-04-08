#include "app_model.h"

#include <qnamespace.h>

#include "api/api_client.h"

namespace {
    Route find_route(const QString& name, const std::vector<Route>& routes) {
        auto find_lambda = [name](const Route& route) {
            return route.to_string() == name;
        };
        if (auto found_iter = std::find_if(routes.begin(), routes.end(), std::move(find_lambda)); found_iter != routes.end()) {
            return *found_iter;
        }
        return {};
    }
}

AppModel::AppModel()
	: routes_proxy_{this}
{
	routes_proxy_.setSourceModel(&routes_model_);
	routes_proxy_.setFilterRole(Qt::UserRole);

	connect(&api_client_,
	        &ApiClient::routes_fetched,
	        this,
	        [this]
	        {
				routes_model_.set_routes(api_client_.routes());
				is_loading_ = false;
				emit is_loading_changed();
			});

	connect(&api_client_,
	        &ApiClient::stops_fetched,
	        this,
	        [this]
	        {
				stops_model_.set_stop_list(api_client_.stops());
				is_loading_ = false;
				emit is_loading_changed();
			});
}

AppModel::~AppModel() = default;

AppModel *AppModel::create(QQmlEngine *engine, QJSEngine *js_engine)
{
	return new AppModel{};
}

RouteListModel *AppModel::routes_model()
{
	return &routes_model_;
}

StopListModel *AppModel::stops_model()
{
	return &stops_model_;
}

QSortFilterProxyModel *AppModel::routes_proxy()
{
	return &routes_proxy_;
}

QString AppModel::filter_text() const
{
	return filter_text_;
}

void AppModel::set_filter_text(QString filter_text)
{
	filter_text_ = std::move(filter_text);
	emit filter_text_changed();

	routes_proxy_.setFilterWildcard(filter_text_);
}

void AppModel::load_routes()
{
	api_client_.fetch_routes();

	is_loading_ = true;
	emit is_loading_changed();
}

void AppModel::load_stops(QString route_name)
{
	api_client_.fetch_stops(find_route(route_name, routes_model_.routes()));

	is_loading_ = true;
	emit is_loading_changed();
}

bool AppModel::is_loading() const
{
	return is_loading_;
}
