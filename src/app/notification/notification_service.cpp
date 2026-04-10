#include "notification_service.h"

#include <jni.h>
#include <qjniobject.h>
#include <qnativeinterface.h>

#include <QJniObject>

#include <qcoreapplication_platform.h>

namespace
{
constexpr auto CHANNEL_ID{"forecast_channel"};
constexpr auto CHANNEL_NAME{"Forecast"};

auto init_notification_manager()
{
	QJniObject context = QNativeInterface::QAndroidApplication::context();

	auto channel_id = QJniObject::fromString(CHANNEL_ID);
	auto channel_name = QJniObject::fromString(CHANNEL_NAME);

	auto importance = QJniObject::getStaticField<jint>("android/app/NotificationManager", "IMPORTANCE_DEFAULT");
	QJniObject notification_channel{"android/app/NotificationChannel",
	                                "(Ljava/lang/String;Ljava/lang/CharSequence;I)V",
	                                channel_id.object<jstring>(),
	                                channel_name.object<jstring>(),
	                                importance};

	auto notification_str = QJniObject::fromString("notification");
	auto notification_manager = context.callObjectMethod("getSystemService", "(Ljava/lang/String;)Ljava/lang/Object;", notification_str.object<jstring>());

	notification_manager.callObjectMethod("createNotificationChannel", "(Landroid/app/NotificationChannel;)V", notification_channel.object());

	return std::make_tuple(notification_manager, context);
}
} // namespace

NotificationService::NotificationService()
{
	std::tie(notification_manager_, context_) = init_notification_manager();
}

NotificationService &NotificationService::instance()
{
	static NotificationService service;
	return service;
}

void NotificationService::notify(const QString &title, const QString &message)
{
	QJniObject notification_builder{"android/app/Notification$Builder",
	                                "(Landroid/content/Context;Ljava/lang/String;)V",
	                                context_.object(),
	                                QJniObject::fromString(CHANNEL_ID).object<jstring>()};

	notification_builder.callObjectMethod("setContentTitle",
	                                      "(Ljava/lang/CharSequence;)Landroid/app/Notification$Builder;",
	                                      QJniObject::fromString(title).object<jstring>());

	notification_builder.callObjectMethod("setContentText",
	                                      "(Ljava/lang/CharSequence;)Landroid/app/Notification$Builder;",
	                                      QJniObject::fromString(message).object<jstring>());

	notification_builder.callObjectMethod("setSmallIcon",
	                                      "(I)Landroid/app/Notification$Builder;",
	                                      QJniObject::getStaticField<jint>("android/R$drawable", "ic_dialog_info"));

	QJniObject notification = notification_builder.callObjectMethod("build", "()Landroid/app/Notification;");
	notification_manager_.callObjectMethod("notify", "(ILandroid/app/Notification;)V", 1, notification.object());
}
