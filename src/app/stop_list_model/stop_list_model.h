#pragma once

#include <qqmlintegration.h>
#include <QAbstractListModel>
#include "stop_list_model/stop_info.h"


class StopListModel : public QAbstractListModel {
    Q_OBJECT
    QML_ELEMENT

public:
    int rowCount(const QModelIndex &parent) const override;
	QVariant data(const QModelIndex &index, int role) const override;
	QHash<int, QByteArray> roleNames() const override;

	void set_stop_list(std::vector<StopInfo> stops);

	const std::vector<StopInfo>& stops() const& noexcept;

private:
    std::vector<StopInfo> stops_;
};
