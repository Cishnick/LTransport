#include "stop_list_model.h"

int StopListModel::rowCount(const QModelIndex &parent) const
{
	return stops_.size();
}

QVariant StopListModel::data(const QModelIndex &index, int role) const
{
	if (!index.isValid())
	{
		return {};
	}

	if (role != Qt::UserRole)
	{
		return {};
	}

	return QString::fromStdString(stops_[index.row()].to_string());
}

QHash<int, QByteArray> StopListModel::roleNames() const {
    return {{Qt::UserRole, "name"}};
}

void StopListModel::set_stop_list(std::vector<StopInfo> stops) {
    beginResetModel();
    stops_ = std::move(stops);
    endResetModel();
}

const std::vector<StopInfo>& StopListModel::stops() const& noexcept {
    return stops_;
}
