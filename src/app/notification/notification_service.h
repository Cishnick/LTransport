#pragma once

#include <QJniObject>

class NotificationService
{
    NotificationService();

public:
    static NotificationService& instance();

    void notify(const QString& title, const QString& message);

private:
    QJniObject notification_manager_;
    QJniObject context_;
};
