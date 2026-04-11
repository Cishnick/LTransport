#pragma once

#include <qqmlintegration.h>
#include <qtmetamacros.h>
#include <QObject>
#include <QQmlEngine>
#include <QJSEngine>
#include <QSettings>

class AppSettings : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(int leadMinutes READ lead_minutes WRITE set_lead_minutes NOTIFY lead_minutes_changed)

public:
    AppSettings();

    static AppSettings* create(QQmlEngine *engine, QJSEngine *js_engine);
    static AppSettings* instance();

    int lead_minutes() const;
    void set_lead_minutes(int val);

signals:
    void lead_minutes_changed();

private:
    QSettings q_settings_;
};
