#include "notification_service.h"

#include <jni.h>
#include <qjniobject.h>
#include <qnativeinterface.h>

#include <QJniObject>

#include <qcoreapplication_platform.h>

namespace
{

auto init_notification_manager(const QString &channel_id, const QString &channel_name, const QJniObject &context)
{
	auto channel_id_obj = QJniObject::fromString(channel_id);
	auto channel_name_obj = QJniObject::fromString(channel_name);

	auto importance = QJniObject::getStaticField<jint>("android/app/NotificationManager", "IMPORTANCE_DEFAULT");
	QJniObject notification_channel{"android/app/NotificationChannel",
	                                "(Ljava/lang/String;Ljava/lang/CharSequence;I)V",
	                                channel_id_obj.object<jstring>(),
	                                channel_name_obj.object<jstring>(),
	                                importance};

	auto notification_str = QJniObject::fromString("notification");
	auto notification_manager = context.callObjectMethod("getSystemService", "(Ljava/lang/String;)Ljava/lang/Object;", notification_str.object<jstring>());

	notification_manager.callMethod<void>("createNotificationChannel", "(Landroid/app/NotificationChannel;)V", notification_channel.object());

	return notification_manager;
}

auto generate_channel_id(const QString &channel_name, const QJniObject &context)
{
	auto package = context.callObjectMethod("getPackageName", "()Ljava/lang/String;");
	return package.toString().append(channel_name);
}
} // namespace

NotificationChannel::NotificationChannel(QString channel_name)
	: context_{QNativeInterface::QAndroidApplication::context()}
	, channel_id_{generate_channel_id(channel_name, context_)}
	, channel_name_{std::move(channel_name)}
{
	notification_manager_ = init_notification_manager(channel_id_, channel_name_, context_);
}

void NotificationChannel::notify(const QString &title, const QString &message)
{
	QJniObject notification_builder{"android/app/Notification$Builder",
	                                "(Landroid/content/Context;Ljava/lang/String;)V",
	                                context_.object(),
	                                QJniObject::fromString(channel_id_).object<jstring>()};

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
	notification_manager_.callMethod<void>("notify", "(ILandroid/app/Notification;)V", 1, notification.object());
}
