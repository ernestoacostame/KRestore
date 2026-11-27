#include "snapshotmodel.h"

#include <QLocale>

SnapshotModel::SnapshotModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int SnapshotModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return m_snapshots.size();
}

QVariant SnapshotModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_snapshots.size()) {
        return {};
    }

    const auto &snap = m_snapshots.at(index.row());
    switch (role) {
    case IdRole:
        return snap.id;
    case NameRole:
        return snap.name;
    case DescriptionRole:
        return snap.description;
    case CreatedAtDisplayRole:
        return QLocale().toString(snap.createdAt, QLocale::ShortFormat);
    case SizeDisplayRole:
        return formatSize(snap.sizeBytes);
    case IncludeThemesRole:
        return snap.includeThemes;
    case IncludeIconsRole:
        return snap.includeIcons;
    case LookAndFeelRole:
        return snap.lookAndFeel;
    case ColorSchemeRole:
        return snap.colorScheme;
    case PlasmaThemeRole:
        return snap.plasmaTheme;
    case IconThemeRole:
        return snap.iconTheme;
    case CursorThemeRole:
        return snap.cursorTheme;
    case WindowDecorationRole:
        return snap.windowDecoration;
    case WallpaperRole:
        return snap.wallpaper;
    case PreviewPathRole:
        return snap.previewPath;
    case PanelCountRole:
        return snap.panelCount;
    case IsActiveRole:
        return !m_activeSnapshotId.isEmpty() && snap.id == m_activeSnapshotId;
    default:
        return {};
    }
}

QHash<int, QByteArray> SnapshotModel::roleNames() const
{
    return {
        {IdRole, "snapshotId"},
        {NameRole, "name"},
        {DescriptionRole, "description"},
        {CreatedAtDisplayRole, "createdAtDisplay"},
        {SizeDisplayRole, "sizeDisplay"},
        {IncludeThemesRole, "includeThemes"},
        {IncludeIconsRole, "includeIcons"},
        {LookAndFeelRole, "lookAndFeel"},
        {ColorSchemeRole, "colorScheme"},
        {PlasmaThemeRole, "plasmaTheme"},
        {IconThemeRole, "iconTheme"},
        {CursorThemeRole, "cursorTheme"},
        {WindowDecorationRole, "windowDecoration"},
        {WallpaperRole, "wallpaper"},
        {PreviewPathRole, "previewPath"},
        {PanelCountRole, "panelCount"},
        {IsActiveRole, "isActive"},
    };
}

void SnapshotModel::setSnapshots(const QList<SnapshotInfo> &snapshots)
{
    beginResetModel();
    m_snapshots = snapshots;
    endResetModel();
    Q_EMIT countChanged();
}

void SnapshotModel::setActiveSnapshotId(const QString &id)
{
    if (m_activeSnapshotId == id) {
        return;
    }
    m_activeSnapshotId = id;
    if (!m_snapshots.isEmpty()) {
        Q_EMIT dataChanged(index(0), index(m_snapshots.size() - 1), {IsActiveRole});
    }
}

QString SnapshotModel::formatSize(qint64 bytes)
{
    if (bytes < 1024) {
        return QStringLiteral("%1 B").arg(bytes);
    }
    if (bytes < 1024 * 1024) {
        return QStringLiteral("%1 KB").arg(bytes / 1024.0, 0, 'f', 1);
    }
    if (bytes < 1024LL * 1024 * 1024) {
        return QStringLiteral("%1 MB").arg(bytes / (1024.0 * 1024.0), 0, 'f', 1);
    }
    return QStringLiteral("%1 GB").arg(bytes / (1024.0 * 1024.0 * 1024.0), 0, 'f', 2);
}
