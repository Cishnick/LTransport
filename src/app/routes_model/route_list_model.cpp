#include "route_list_model.h"

#include <qcontainerfwd.h>
#include <qnamespace.h>

#include <cassert>

namespace
{
} // namespace

int RouteListModel::rowCount(const QModelIndex &parent) const
{
	return routes_.size();
}

QVariant RouteListModel::data(const QModelIndex &index, int role) const
{
	if (!index.isValid())
	{
		return {};
	}

	if (role != Qt::UserRole)
	{
		return {};
	}

	assert(index.row() < rowCount({}));

	return routes_[index.row()].to_string();
}

QHash<int, QByteArray> RouteListModel::roleNames() const
{
	return {{Qt::UserRole, "name"}};
}

void RouteListModel::set_routes(std::vector<Route> routes)
{
	beginResetModel();
	routes_ = std::move(routes);

	endResetModel();
}

const std::vector<Route>& RouteListModel::routes() const& noexcept
{
    return routes_;
}
