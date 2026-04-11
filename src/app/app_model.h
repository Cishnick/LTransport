#pragma once

#include <qjsengine.h>
#include <qqmlengine.h>
#include <qqmlintegration.h>
#include <qtmetamacros.h>

#include <QObject>
#include <QSortFilterProxyModel>
#include <QTimer>

#include "api/api_client.h"
#include "app_context.h"
#include "forecast_model/forecast_list_model.h"
#include "notification/notification_service.h"
#include "routes_model/route_list_model.h"
#include "stop_list_model/stop_list_model.h"

class AppModel : public QObject
{
	Q_OBJECT
	QML_ELEMENT
	QML_SINGLETON

	Q_PROPERTY(RouteListModel *routes_model READ routes_model)
	Q_PROPERTY(StopListModel *stops_model_a READ stops_model_a)
	Q_PROPERTY(StopListModel *stops_model_b READ stops_model_b)
	Q_PROPERTY(ForecastListModel *forecast_model READ forecast_model)
	Q_PROPERTY(QSortFilterProxyModel *routes_proxy READ routes_proxy)
	Q_PROPERTY(QString filter_text READ filter_text WRITE set_filter_text NOTIFY filter_text_changed)
	Q_PROPERTY(bool is_loading READ is_loading NOTIFY is_loading_changed)

public:
	AppModel();
	~AppModel();

	static AppModel *create(QQmlEngine *engine, QJSEngine *js_engine);

	RouteListModel *routes_model();
	StopListModel *stops_model_a();
	StopListModel *stops_model_b();
	ForecastListModel *forecast_model();

	QSortFilterProxyModel *routes_proxy();
	QString filter_text() const;
	void set_filter_text(QString filter_text);

	bool is_loading() const;

	Q_INVOKABLE void load_routes();
	Q_INVOKABLE void load_stops(QString route_name);
	Q_INVOKABLE void load_forecasts(QString stop_name);

	Q_INVOKABLE void return_context();

	Q_INVOKABLE void stop_forecast_polling();

signals:
	void filter_text_changed();
	void is_loading_changed();

private:
	void start_forecast_polling();

	RouteListModel routes_model_;
	StopListModel stops_model_a_direction;
	StopListModel stops_model_b_direction;
	ForecastListModel forecast_model_;
	ApiClient api_client_;

	QSortFilterProxyModel routes_proxy_;
	QString filter_text_;

	bool is_loading_{false};

	std::unique_ptr<QTimer> forecast_polling_timer_;
	QString forecast_stop_name_;

	AppContext context_;
	NotificationChannel forecast_channel_;
};
