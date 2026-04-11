#include "app_settings.h"

constexpr auto LEAD_MIN_KEY{"lead_minutes"};

AppSettings::AppSettings()
	: q_settings_{"My soft", "LTransport"}
{
}

AppSettings *AppSettings::create(QQmlEngine *engine, QJSEngine *js_engine)
{
	return instance();
}

AppSettings *AppSettings::instance()
{
	static AppSettings app_settings;
	return &app_settings;
}

int AppSettings::lead_minutes() const
{
	return q_settings_.value(LEAD_MIN_KEY, 10).toInt();
}

void AppSettings::set_lead_minutes(int val)
{
	if (lead_minutes() == val)
		return;

	q_settings_.setValue(LEAD_MIN_KEY, val);
	emit lead_minutes_changed();
}
