#pragma once

#include <QObject>
#include <QStringList>
#include <QVariantList>

class WallpaperLayoutManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantList wallpapers READ wallpapers NOTIFY wallpapersChanged)
    Q_PROPERTY(QVariantList monitors READ monitors NOTIFY monitorsChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
    Q_PROPERTY(QString statusMessage READ statusMessage NOTIFY statusMessageChanged)

public:
    explicit WallpaperLayoutManager(QObject *parent = nullptr);

    QVariantList wallpapers() const { return m_wallpapers; }
    QVariantList monitors() const { return m_monitors; }
    bool busy() const { return m_busy; }
    QString statusMessage() const { return m_statusMessage; }

    Q_INVOKABLE void refreshWallpapers();
    Q_INVOKABLE void refreshMonitors();
    Q_INVOKABLE void addCustomWallpaper(const QString &fileUrlOrPath);
    Q_INVOKABLE void applyWallpaper(const QString &imagePath,
                                    int monitorIndex,
                                    bool applyDesktop,
                                    bool applyLockScreen,
                                    bool applyLoginScreen);
    Q_INVOKABLE void applyLayout(const QString &layoutId, bool preserveTaskManager = true);

Q_SIGNALS:
    void wallpapersChanged();
    void monitorsChanged();
    void busyChanged();
    void statusMessageChanged();
    void operationFinished(bool success, const QString &message);

private:
    void setBusy(bool busy, const QString &message = {});
    static QString resolvePackageImage(const QString &packageDir);
    static QString customWallpapersDir();
    static bool applyDesktopWallpaperScript(const QString &imagePath, int monitorIndex);
    static bool applyLockScreenWallpaper(const QString &imagePath);
    static bool applyLoginScreenWallpaper(const QString &imagePath, QString *errorOut);

    QVariantList m_wallpapers;
    QVariantList m_monitors;
    bool m_busy = false;
    QString m_statusMessage;
};
