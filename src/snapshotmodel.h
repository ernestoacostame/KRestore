#pragma once

#include <QAbstractListModel>
#include <QDateTime>
#include <QList>
#include <QString>

struct SnapshotInfo
{
    QString id;
    QString name;
    QString description;
    QDateTime createdAt;
    bool includeThemes = true;
    bool includeIcons = false;
    qint64 sizeBytes = 0;

    QString lookAndFeel;
    QString colorScheme;
    QString plasmaTheme;
    QString iconTheme;
    QString cursorTheme;
    QString windowDecoration;
    QString wallpaper;
    QString previewPath;
    int panelCount = 0;
};

class SnapshotModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        DescriptionRole,
        CreatedAtDisplayRole,
        SizeDisplayRole,
        IncludeThemesRole,
        IncludeIconsRole,
        LookAndFeelRole,
        ColorSchemeRole,
        PlasmaThemeRole,
        IconThemeRole,
        CursorThemeRole,
        WindowDecorationRole,
        WallpaperRole,
        PreviewPathRole,
        PanelCountRole,
        IsActiveRole,
    };

    explicit SnapshotModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int count() const { return m_snapshots.size(); }
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setSnapshots(const QList<SnapshotInfo> &snapshots);
    void setActiveSnapshotId(const QString &id);
    const QList<SnapshotInfo> &snapshots() const { return m_snapshots; }

Q_SIGNALS:
    void countChanged();

private:
    static QString formatSize(qint64 bytes);

    QList<SnapshotInfo> m_snapshots;
    QString m_activeSnapshotId;
};
