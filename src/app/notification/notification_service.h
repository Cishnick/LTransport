#pragma once

#include <QJniObject>

class NotificationChannel
{
public:
    NotificationChannel(QString channel_name);

    void notify(const QString& title, const QString& message);

private:
    QJniObject notification_manager_;
    QJniObject context_;

    QString channel_id_;
    QString channel_name_;
};
