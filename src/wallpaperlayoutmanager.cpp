#include "wallpaperlayoutmanager.h"

#include <KConfig>
#include <KConfigGroup>
#include <KLocalizedString>

#include <QDBusInterface>
#include <QDBusReply>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QFutureWatcher>
#include <QGuiApplication>
#include <QProcess>
#include <QRegularExpression>
#include <QScreen>
#include <QStandardPaths>
#include <QTemporaryFile>
#include <QThread>
#include <QUrl>
#include <QtConcurrent>

WallpaperLayoutManager::WallpaperLayoutManager(QObject *parent)
    : QObject(parent)
{
    QDir().mkpath(customWallpapersDir());
    refreshMonitors();
    refreshWallpapers();
}

void WallpaperLayoutManager::setBusy(bool busy, const QString &message)
{
    if (m_busy != busy) {
        m_busy = busy;
        Q_EMIT busyChanged();
    }
    if (m_statusMessage != message) {
        m_statusMessage = message;
        Q_EMIT statusMessageChanged();
    }
}

QString WallpaperLayoutManager::customWallpapersDir()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) + QStringLiteral("/wallpapers");
}

void WallpaperLayoutManager::refreshMonitors()
{
    m_monitors.clear();
    m_monitors.append(QVariantMap{
        {QStringLiteral("index"), -1},
        {QStringLiteral("name"), i18n("Todos los monitores")},
    });

    const auto screens = QGuiApplication::screens();
    for (int i = 0; i < screens.size(); ++i) {
        const QScreen *scr = screens.at(i);
        const QString label = QStringLiteral("%1 (%2×%3)")
            .arg(scr->name())
            .arg(scr->size().width())
            .arg(scr->size().height());
        m_monitors.append(QVariantMap{
            {QStringLiteral("index"), i},
            {QStringLiteral("name"), label},
        });
    }
    Q_EMIT monitorsChanged();
}

QString WallpaperLayoutManager::resolvePackageImage(const QString &packageDir)
{
    const QString imagesDir = packageDir + QStringLiteral("/contents/images");
    const QDir dir(imagesDir);
    if (!dir.exists()) {
        return {};
    }
    const QStringList files = dir.entryList({QStringLiteral("*.jpg"), QStringLiteral("*.jpeg"),
                                             QStringLiteral("*.png"), QStringLiteral("*.webp"),
                                             QStringLiteral("*.avif")},
                                            QDir::Files, QDir::Size | QDir::Reversed);
    if (!files.isEmpty()) {
        return dir.absoluteFilePath(files.first());
    }
    // Check dark variant if present
    const QDir darkDir(packageDir + QStringLiteral("/contents/images_dark"));
    if (darkDir.exists()) {
        const QStringList darkFiles = darkDir.entryList({QStringLiteral("*.jpg"), QStringLiteral("*.jpeg"),
                                                         QStringLiteral("*.png"), QStringLiteral("*.webp")},
                                                        QDir::Files, QDir::Size | QDir::Reversed);
        if (!darkFiles.isEmpty()) {
            return darkDir.absoluteFilePath(darkFiles.first());
        }
    }
    return {};
}

void WallpaperLayoutManager::refreshWallpapers()
{
    QVariantList list;
    QSet<QString> seenPaths;

    const QStringList searchRoots = {
        customWallpapersDir(),
        QStringLiteral("/usr/share/wallpapers"),
    };

    const QStringList imageExts = {
        QStringLiteral("png"), QStringLiteral("jpg"), QStringLiteral("jpeg"),
        QStringLiteral("webp"), QStringLiteral("avif"), QStringLiteral("heic"),
    };

    for (const QString &rootPath : searchRoots) {
        QDir root(rootPath);
        if (!root.exists()) {
            continue;
        }
        const auto entries = root.entryInfoList(QDir::Dirs | QDir::Files | QDir::NoDotAndDotDot, QDir::Name);
        for (const QFileInfo &entry : entries) {
            if (entry.isDir()) {
                const QString pkgImg = resolvePackageImage(entry.absoluteFilePath());
                if (!pkgImg.isEmpty() && !seenPaths.contains(pkgImg)) {
                    seenPaths.insert(pkgImg);
                    list.append(QVariantMap{
                        {QStringLiteral("name"), entry.fileName()},
                        {QStringLiteral("path"), pkgImg},
                        {QStringLiteral("previewUrl"), QUrl::fromLocalFile(pkgImg).toString()},
                        {QStringLiteral("isCustom"), rootPath == customWallpapersDir()},
                    });
                }
            } else if (entry.isFile() && imageExts.contains(entry.suffix().toLower())) {
                const QString abs = entry.absoluteFilePath();
                if (!seenPaths.contains(abs)) {
                    seenPaths.insert(abs);
                    list.append(QVariantMap{
                        {QStringLiteral("name"), entry.completeBaseName()},
                        {QStringLiteral("path"), abs},
                        {QStringLiteral("previewUrl"), QUrl::fromLocalFile(abs).toString()},
                        {QStringLiteral("isCustom"), rootPath == customWallpapersDir()},
                    });
                }
            }
        }
    }

    m_wallpapers = list;
    Q_EMIT wallpapersChanged();
}

void WallpaperLayoutManager::addCustomWallpaper(const QString &fileUrlOrPath)
{
    QString localPath = fileUrlOrPath.trimmed();
    if (localPath.startsWith(QStringLiteral("file://"))) {
        localPath = QUrl(localPath).toLocalFile();
    }
    QFileInfo fi(localPath);
    if (!fi.exists() || !fi.isFile()) {
        Q_EMIT operationFinished(false, i18n("No se encontró la imagen seleccionada."));
        return;
    }

    QDir().mkpath(customWallpapersDir());
    const QString dest = customWallpapersDir() + QLatin1Char('/') + fi.fileName();
    if (QFileInfo::exists(dest)) {
        QFile::remove(dest);
    }
    if (!QFile::copy(localPath, dest)) {
        Q_EMIT operationFinished(false, i18n("No se pudo copiar el fondo a ~/.local/share/wallpapers."));
        return;
    }

    refreshWallpapers();
    Q_EMIT operationFinished(true, i18n("Wallpaper «%1» añadido.", fi.completeBaseName()));
}

bool WallpaperLayoutManager::applyDesktopWallpaperScript(const QString &imagePath, int monitorIndex)
{
    QString escaped = imagePath;
    escaped.replace(QLatin1Char('\\'), QStringLiteral("\\\\"));
    escaped.replace(QLatin1Char('"'), QStringLiteral("\\\""));

    const QString fileUrl = QStringLiteral("file://") + escaped;
    const QString script = QStringLiteral(
        "var allDesktops = desktops();"
        "var targetScreen = %1;"
        "for (var i = 0; i < allDesktops.length; i++) {"
        "  var d = allDesktops[i];"
        "  if (targetScreen >= 0 && d.screen !== targetScreen) { continue; }"
        "  d.wallpaperPlugin = 'org.kde.image';"
        "  d.currentConfigGroup = Array('Wallpaper', 'org.kde.image', 'General');"
        "  d.writeConfig('Image', \"%2\");"
        "}").arg(monitorIndex).arg(fileUrl);

    QDBusInterface plasma(QStringLiteral("org.kde.plasmashell"),
                          QStringLiteral("/PlasmaShell"),
                          QStringLiteral("org.kde.PlasmaShell"));
    if (!plasma.isValid()) {
        return false;
    }
    QDBusReply<void> reply = plasma.call(QStringLiteral("evaluateScript"), script);
    return reply.isValid();
}

bool WallpaperLayoutManager::applyLockScreenWallpaper(const QString &imagePath)
{
    const QString cfgPath = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation)
        + QStringLiteral("/kscreenlockerrc");
    KConfig cfg(cfgPath, KConfig::SimpleConfig);
    KConfigGroup greeter = cfg.group(QStringLiteral("Greeter"));
    greeter.writeEntry(QStringLiteral("WallpaperPlugin"), QStringLiteral("org.kde.image"));
    KConfigGroup general = greeter.group(QStringLiteral("Wallpaper"))
                                  .group(QStringLiteral("org.kde.image"))
                                  .group(QStringLiteral("General"));
    general.writeEntry(QStringLiteral("Image"), QUrl::fromLocalFile(imagePath).toString());
    return cfg.sync();
}

bool WallpaperLayoutManager::applyLoginScreenWallpaper(const QString &imagePath, QString *errorOut)
{
    QFileInfo fi(imagePath);
    if (!fi.exists()) {
        if (errorOut) *errorOut = i18n("La imagen no existe.");
        return false;
    }

    const QString ext = fi.suffix().isEmpty() ? QStringLiteral("png") : fi.suffix().toLower();
    const QString sysWallpaper = QStringLiteral("/usr/share/wallpapers/krestore-login-wallpaper.") + ext;

    // Prepare helper script for pkexec (Plasma Login Manager uses /etc/plasmalogin.conf)
    QString cmd;
    if (QFileInfo::exists(QStringLiteral("/usr/bin/plasmalogin"))) {
        cmd = QStringLiteral(
            "set -e\n"
            "cp -f \"$1\" \"$2\"\n"
            "chmod 644 \"$2\"\n"
            "kwriteconfig6 --file /etc/plasmalogin.conf --group Greeter --key WallpaperPluginId org.kde.image\n"
            "kwriteconfig6 --file /etc/plasmalogin.conf --group Greeter --group Wallpaper --group org.kde.image --group General --key Image \"$2\"\n"
            "chmod 644 /etc/plasmalogin.conf\n");
    } else {
        if (errorOut) *errorOut = i18n("No se detectó Plasma Login Manager (/usr/bin/plasmalogin).");
        return false;
    }

    QProcess proc;
    proc.start(QStringLiteral("pkexec"), {QStringLiteral("sh"), QStringLiteral("-c"), cmd, QStringLiteral("krestore-login"), imagePath, sysWallpaper});
    proc.waitForFinished(60000);
    if (proc.exitStatus() != QProcess::NormalExit || proc.exitCode() != 0) {
        if (errorOut) {
            const QString err = QString::fromLocal8Bit(proc.readAllStandardError()).trimmed();
            *errorOut = err.isEmpty() ? i18n("Permisos cancelados o error al actualizar pantalla de login.") : err;
        }
        return false;
    }
    return true;
}

void WallpaperLayoutManager::applyWallpaper(const QString &imagePath,
                                            int monitorIndex,
                                            bool applyDesktop,
                                            bool applyLockScreen,
                                            bool applyLoginScreen)
{
    if (m_busy || imagePath.isEmpty()) {
        return;
    }
    if (!applyDesktop && !applyLockScreen && !applyLoginScreen) {
        Q_EMIT operationFinished(false, i18n("Selecciona al menos un destino (Escritorio, Bloqueo o Login)."));
        return;
    }

    setBusy(true, i18n("Aplicando fondo de pantalla…"));

    auto *watcher = new QFutureWatcher<QPair<bool, QString>>(this);
    connect(watcher, &QFutureWatcher<QPair<bool, QString>>::finished, this, [this, watcher]() {
        const auto res = watcher->result();
        watcher->deleteLater();
        setBusy(false, QString());
        Q_EMIT operationFinished(res.first, res.second);
    });

    watcher->setFuture(QtConcurrent::run([=]() -> QPair<bool, QString> {
        QStringList applied;
        QStringList errors;

        if (applyDesktop) {
            if (applyDesktopWallpaperScript(imagePath, monitorIndex)) {
                applied << i18n("Escritorio");
            } else {
                errors << i18n("Escritorio");
            }
        }
        if (applyLockScreen) {
            if (applyLockScreenWallpaper(imagePath)) {
                applied << i18n("Pantalla de bloqueo");
            } else {
                errors << i18n("Pantalla de bloqueo");
            }
        }
        if (applyLoginScreen) {
            QString loginErr;
            if (applyLoginScreenWallpaper(imagePath, &loginErr)) {
                applied << i18n("Pantalla de login");
            } else {
                errors << i18n("Login (%1)", loginErr);
            }
        }

        if (errors.isEmpty()) {
            return {true, i18n("Fondo aplicado en: %1.", applied.join(QStringLiteral(", ")))};
        }
        if (applied.isEmpty()) {
            return {false, i18n("No se pudo aplicar el fondo: %1.", errors.join(QStringLiteral("; ")))};
        }
        return {false, i18n("Aplicado en %1. Error en: %2.", applied.join(QStringLiteral(", ")), errors.join(QStringLiteral("; ")))};
    }));
}

void WallpaperLayoutManager::applyLayout(const QString &layoutId, bool preserveTaskManager)
{
    if (m_busy) {
        return;
    }

    QString panelScript;
    QString label;

    if (layoutId == QStringLiteral("plasma")) {
        label = i18n("Plasma por defecto");
        panelScript = QStringLiteral(
            "var bar = new Panel('org.kde.panel');"
            "bar.location = 'bottom';"
            "bar.height = 44;"
            "bar.floating = false;"
            "bar.addWidget('org.kde.plasma.kickoff');"
            "bar.addWidget('org.kde.plasma.pager');"
            "var taskWidget = bar.addWidget('org.kde.plasma.icontasks');"
            "bar.addWidget('org.kde.plasma.marginsseparator');"
            "bar.addWidget('org.kde.plasma.systemtray');"
            "bar.addWidget('org.kde.plasma.digitalclock');"
            "bar.addWidget('org.kde.plasma.showdesktop');");
    } else if (layoutId == QStringLiteral("macos")) {
        label = i18n("Estilo macOS");
        panelScript = QStringLiteral(
            "var top = new Panel('org.kde.panel');"
            "top.location = 'top';"
            "top.height = 28;"
            "top.floating = false;"
            "top.addWidget('org.kde.plasma.kicker');"
            "top.addWidget('org.kde.plasma.appmenu');"
            "top.addWidget('org.kde.plasma.panelspacer');"
            "top.addWidget('org.kde.plasma.systemtray');"
            "top.addWidget('org.kde.plasma.digitalclock');"
            "var dock = new Panel('org.kde.panel');"
            "dock.location = 'bottom';"
            "dock.height = 54;"
            "dock.floating = true;"
            "dock.lengthMode = 'fit';"
            "dock.alignment = 'center';"
            "var taskWidget = dock.addWidget('org.kde.plasma.icontasks');");
    } else if (layoutId == QStringLiteral("win11")) {
        label = i18n("Estilo Windows 11");
        panelScript = QStringLiteral(
            "var bar = new Panel('org.kde.panel');"
            "bar.location = 'bottom';"
            "bar.height = 46;"
            "bar.floating = false;"
            "bar.addWidget('org.kde.plasma.panelspacer');"
            "bar.addWidget('org.kde.plasma.kickoff');"
            "var taskWidget = bar.addWidget('org.kde.plasma.icontasks');"
            "bar.addWidget('org.kde.plasma.panelspacer');"
            "bar.addWidget('org.kde.plasma.systemtray');"
            "bar.addWidget('org.kde.plasma.digitalclock');"
            "bar.addWidget('org.kde.plasma.showdesktop');");
    } else if (layoutId == QStringLiteral("win10")) {
        label = i18n("Estilo Windows 10");
        panelScript = QStringLiteral(
            "var bar = new Panel('org.kde.panel');"
            "bar.location = 'bottom';"
            "bar.height = 44;"
            "bar.floating = false;"
            "bar.addWidget('org.kde.plasma.kickoff');"
            "var taskWidget = bar.addWidget('org.kde.plasma.taskmanager');"
            "bar.addWidget('org.kde.plasma.panelspacer');"
            "bar.addWidget('org.kde.plasma.systemtray');"
            "bar.addWidget('org.kde.plasma.digitalclock');"
            "bar.addWidget('org.kde.plasma.showdesktop');");
    } else {
        return;
    }

    const QString script = QStringLiteral(
        "var savedGeneral = {};"
        "if (%1) {"
        "  var existingPanels = panels();"
        "  for (var i = 0; i < existingPanels.length; i++) {"
        "    var ws = existingPanels[i].widgets();"
        "    for (var j = 0; j < ws.length; j++) {"
        "      var w = ws[j];"
        "      if (w.type === 'org.kde.plasma.icontasks' || w.type === 'org.kde.plasma.taskmanager') {"
        "        w.currentConfigGroup = ['General'];"
        "        var keys = w.configKeys;"
        "        for (var k = 0; k < keys.length; k++) {"
        "          savedGeneral[keys[k]] = w.readConfig(keys[k]);"
        "        }"
        "        break;"
        "      }"
        "    }"
        "    if (Object.keys(savedGeneral).length > 0) break;"
        "  }"
        "}"
        "panels().forEach(function(p) { p.remove(); });"
        "%2"
        "if (%1 && typeof taskWidget !== 'undefined') {"
        "  taskWidget.currentConfigGroup = ['General'];"
        "  for (var key in savedGeneral) {"
        "    if (savedGeneral.hasOwnProperty(key)) {"
        "      var val = savedGeneral[key];"
        "      if (key === 'launchers' && typeof val === 'string') {"
        "        taskWidget.writeConfig(key, val.length > 0 ? val.split(',') : []);"
        "      } else {"
        "        taskWidget.writeConfig(key, val);"
        "      }"
        "    }"
        "  }"
        "  taskWidget.reloadConfig();"
        "}")
        .arg(preserveTaskManager ? QStringLiteral("true") : QStringLiteral("false"), panelScript);

    setBusy(true, i18n("Aplicando layout «%1»…", label));

    auto *watcher = new QFutureWatcher<bool>(this);
    connect(watcher, &QFutureWatcher<bool>::finished, this, [this, watcher, label]() {
        const bool ok = watcher->result();
        watcher->deleteLater();
        setBusy(false, QString());
        Q_EMIT operationFinished(ok, ok
            ? i18n("Layout «%1» aplicado.", label)
            : i18n("No se pudo aplicar el layout (¿plasmashell activo?)."));
    });

    watcher->setFuture(QtConcurrent::run([script, preserveTaskManager]() {
        const QString appletsRc = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation)
            + QStringLiteral("/plasma-org.kde.plasma.desktop-appletsrc");

        // Read existing icontasks/taskmanager General config directly from appletsrc as reliable backup
        QMap<QString, QString> savedTaskConfig;
        if (preserveTaskManager && QFileInfo::exists(appletsRc)) {
            KConfig cfg(appletsRc, KConfig::SimpleConfig);
            KConfigGroup containments(&cfg, QStringLiteral("Containments"));
            for (const QString &cid : containments.groupList()) {
                KConfigGroup appletsGroup = containments.group(cid).group(QStringLiteral("Applets"));
                for (const QString &aid : appletsGroup.groupList()) {
                    KConfigGroup aGroup = appletsGroup.group(aid);
                    const QString plugin = aGroup.readEntry(QStringLiteral("plugin"));
                    if (plugin == QStringLiteral("org.kde.plasma.icontasks")
                        || plugin == QStringLiteral("org.kde.plasma.taskmanager")) {
                        KConfigGroup genGroup = aGroup.group(QStringLiteral("Configuration"))
                                                      .group(QStringLiteral("General"));
                        const auto entries = genGroup.entryMap();
                        if (!entries.isEmpty()) {
                            savedTaskConfig = entries;
                            break;
                        }
                    }
                }
                if (!savedTaskConfig.isEmpty()) {
                    break;
                }
            }
        }

        QDBusInterface plasma(QStringLiteral("org.kde.plasmashell"),
                              QStringLiteral("/PlasmaShell"),
                              QStringLiteral("org.kde.PlasmaShell"));
        if (!plasma.isValid()) {
            return false;
        }
        QDBusReply<void> reply = plasma.call(QStringLiteral("evaluateScript"), script);
        if (!reply.isValid()) {
            return false;
        }

        // Ensure launchers & General config persist in appletsrc and reload plasmashell
        if (preserveTaskManager && !savedTaskConfig.isEmpty()) {
            QThread::msleep(400);
            QProcess stopProc;
            stopProc.start(QStringLiteral("systemctl"), {QStringLiteral("--user"), QStringLiteral("stop"), QStringLiteral("plasma-plasmashell.service")});
            stopProc.waitForFinished(5000);

            if (QFileInfo::exists(appletsRc)) {
                KConfig cfg(appletsRc, KConfig::SimpleConfig);
                KConfigGroup containments(&cfg, QStringLiteral("Containments"));
                for (const QString &cid : containments.groupList()) {
                    KConfigGroup appletsGroup = containments.group(cid).group(QStringLiteral("Applets"));
                    for (const QString &aid : appletsGroup.groupList()) {
                        KConfigGroup aGroup = appletsGroup.group(aid);
                        const QString plugin = aGroup.readEntry(QStringLiteral("plugin"));
                        if (plugin == QStringLiteral("org.kde.plasma.icontasks")
                            || plugin == QStringLiteral("org.kde.plasma.taskmanager")) {
                            KConfigGroup genGroup = aGroup.group(QStringLiteral("Configuration"))
                                                          .group(QStringLiteral("General"));
                            for (auto it = savedTaskConfig.cbegin(); it != savedTaskConfig.cend(); ++it) {
                                genGroup.writeEntry(it.key(), it.value());
                            }
                        }
                    }
                }
                cfg.sync();
            }

            QProcess::execute(QStringLiteral("systemctl"), {QStringLiteral("--user"), QStringLiteral("reset-failed"), QStringLiteral("plasma-plasmashell.service")});
            QProcess startProc;
            startProc.start(QStringLiteral("systemctl"), {QStringLiteral("--user"), QStringLiteral("start"), QStringLiteral("plasma-plasmashell.service")});
            startProc.waitForFinished(5000);
        }

        return true;
    }));
}
