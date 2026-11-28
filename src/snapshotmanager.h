#pragma once

#include "snapshotmodel.h"

#include <QObject>
#include <QProcess>
#include <QVariantMap>

class SnapshotManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(SnapshotModel *snapshots READ snapshots CONSTANT)
    Q_PROPERTY(QString activeSnapshotId READ activeSnapshotId NOTIFY activeSnapshotIdChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
    Q_PROPERTY(QString statusMessage READ statusMessage NOTIFY statusMessageChanged)
    Q_PROPERTY(QString defaultScriptPath READ defaultScriptPath CONSTANT)
    Q_PROPERTY(bool scriptRunning READ scriptRunning NOTIFY scriptRunningChanged)
    Q_PROPERTY(QString scriptOutput READ scriptOutput NOTIFY scriptOutputChanged)

public:
    explicit SnapshotManager(QObject *parent = nullptr);
    ~SnapshotManager() override;

    SnapshotModel *snapshots() const { return m_model; }
    QString activeSnapshotId() const { return m_activeSnapshotId; }
    bool busy() const { return m_busy; }
    QString statusMessage() const { return m_statusMessage; }
    QString defaultScriptPath() const;
    bool scriptRunning() const { return m_scriptProcess != nullptr; }
    QString scriptOutput() const { return m_scriptOutput; }

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void createSnapshot(const QString &name,
                                    const QString &description,
                                    bool includeThemes,
                                    bool includeIcons,
                                    bool captureScreenshot = true);
    Q_INVOKABLE void retakeScreenshot(const QString &id);
    Q_INVOKABLE void setCustomPreview(const QString &id, const QString &imagePath);
    Q_INVOKABLE void applySnapshot(const QString &id);
    Q_INVOKABLE void deleteSnapshot(const QString &id);
    Q_INVOKABLE void renameSnapshot(const QString &id,
                                    const QString &newName,
                                    const QString &newDescription);
    Q_INVOKABLE void reloadPlasma();
    Q_INVOKABLE void runCustomizationScript(const QString &scriptPath, bool createBackupFirst);
    Q_INVOKABLE void stopCustomizationScript();
    Q_INVOKABLE void clearScriptOutput();
    Q_INVOKABLE QVariantMap inspectCurrentConfig() const;
    Q_INVOKABLE QString uiLanguage() const;
    Q_INVOKABLE void setUiLanguage(const QString &lang);

Q_SIGNALS:
    void activeSnapshotIdChanged();
    void busyChanged();
    void statusMessageChanged();
    void scriptRunningChanged();
    void scriptOutputChanged();
    void operationFinished(bool success, const QString &message);
    void scriptFinished(int exitCode);

private:
    QString snapshotsRootDir() const;
    QString stateFilePath() const;
    void loadState();
    void saveState() const;
    void setBusy(bool busy, const QString &message = {});
    void setActiveSnapshotId(const QString &id);

    static SnapshotInfo readSnapshotMetadata(const QString &snapshotDir);
    static bool writeSnapshotMetadata(const QString &snapshotDir, const SnapshotInfo &info);
    static SnapshotInfo extractConfigSummary(const QString &configDir);
    static qint64 directorySize(const QString &path);
    static bool copyPathRecursively(const QString &src, const QString &dst);
    static QStringList trackedConfigFiles();
    static QStringList trackedOptionalCleanFiles();
    static QStringList trackedConfigDirs();
    static QStringList trackedLocalShareDirs(bool includeThemes, bool includeIcons);
    static QStringList extractWallpaperPaths(const QString &appletsRcPath, const QString &screenLockerRcPath);

    static void stopPlasmaShell();
    static void startPlasmaShell();
    static void notifyPlasmaReload(const QString &colorScheme,
                                   const QString &plasmaTheme,
                                   const QString &cursorTheme,
                                   const QString &cursorSize);
    static bool captureDesktopPreview(const QString &outputPath, const QString &fallbackWallpaper = {});

    SnapshotModel *m_model = nullptr;
    QString m_activeSnapshotId;
    bool m_busy = false;
    QString m_statusMessage;
    QProcess *m_scriptProcess = nullptr;
    QString m_scriptOutput;
};
