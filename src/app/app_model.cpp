#include "app_model.h"

#include <qnamespace.h>

#include <stdexcept>

#include "api/api_client.h"
#include "forecast_info.h"
#include "stop_info.h"

namespace
{
const Route &find_route(const QString &name, const std::vector<Route> &routes)
{
	auto find_lambda = [name](const Route &route) { return route.to_string() == name; };
	if (auto found_iter = std::find_if(routes.begin(), routes.end(), std::move(find_lambda)); found_iter != routes.end())
		return *found_iter;

	throw std::runtime_error{"no such route"};
}

const StopInfo &find_stop(const QString &name, const std::vector<StopInfo> &stops)
{
	auto find_lambda = [name](const StopInfo &stop) { return stop.to_string() == name.toStdString(); };
	if (auto found_iter = std::find_if(stops.begin(), stops.end(), std::move(find_lambda)); found_iter != stops.end())
		return *found_iter;

	throw std::runtime_error{"no such stop"};
}

std::optional<ForecastRouteItem> find_forecast(const Route &route, const std::vector<ForecastRouteItem> &forecasts)
{
	if (auto found_iter =
	        std::find_if(forecasts.begin(),
	                     forecasts.end(),
	                     [active_route_marsh = route.marsh](const ForecastRouteItem &forecast) { return forecast.route.marsh == active_route_marsh; });
	    found_iter != forecasts.cend())
	{
		return *found_iter;
	}
	return {};
}

} // namespace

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

	connect(&api_client_,
	        &ApiClient::forecasts_fetched,
	        this,
	        [this]
	        {
				assert(context_.current_route && "In this location context.route must be a filled");
				if (auto found_forecast = find_forecast(*context_.current_route, api_client_.forecasts()))
					forecast_model_.set_forecast_list({*found_forecast});
				else
					forecast_model_.set_forecast_list({});

				is_loading_ = false;
				emit is_loading_changed();

				if (forecast_polling_timer_)
					forecast_polling_timer_->start();
				else
					start_forecast_polling();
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

ForecastListModel *AppModel::forecast_model()
{
	return &forecast_model_;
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
	context_.current_route = &find_route(route_name, routes_model_.routes());
	api_client_.fetch_stops(*context_.current_route);

	is_loading_ = true;
	emit is_loading_changed();
}

void AppModel::load_forecasts(QString stop_name)
{
	forecast_stop_name_ = stop_name;

	context_.current_stop = &find_stop(stop_name, stops_model_.stops());
	api_client_.fetch_forecasts(*context_.current_stop);

	is_loading_ = true;
	emit is_loading_changed();
}

void AppModel::return_context()
{
	if (context_.current_stop)
	{
		context_.current_stop = nullptr;
		return;
	}

	if (context_.current_route)
	{
		context_.current_route = nullptr;
		return;
	}
}

void AppModel::start_forecast_polling()
{
	forecast_polling_timer_ = std::make_unique<QTimer>();

	forecast_polling_timer_->setInterval(30000);
	forecast_polling_timer_->setSingleShot(true);
	connect(forecast_polling_timer_.get(), &QTimer::timeout, this, [this] { load_forecasts(forecast_stop_name_); });

	forecast_polling_timer_->start();
}

void AppModel::stop_forecast_polling()
{
	if (!forecast_polling_timer_)
		return;

	forecast_polling_timer_->stop();
	forecast_polling_timer_.reset();
}

bool AppModel::is_loading() const
{
	return is_loading_;
}
