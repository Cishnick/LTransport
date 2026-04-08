#pragma once

#include <qqmlintegration.h>

#include <QAbstractListModel>

#include "routes_model/route.h"

class RouteListModel : public QAbstractListModel
{
	Q_OBJECT
	QML_ELEMENT

public:
	int rowCount(const QModelIndex &parent) const override;
	QVariant data(const QModelIndex &index, int role) const override;
	QHash<int, QByteArray> roleNames() const override;

	void set_routes(std::vector<Route> routes);

	const std::vector<Route>& routes() const& noexcept;

private:
	std::vector<Route> routes_;
};
