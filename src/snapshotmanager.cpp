#include "snapshotmanager.h"

#include <KConfig>
#include <KConfigGroup>
#include <KLocalizedString>

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusMessage>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QFutureWatcher>
#include <QImage>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QThread>
#include <QUrl>
#include <QUuid>
#include <QtConcurrent>

#include <algorithm>

namespace {

QString homeConfigDir()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation);
}

QString homeDataDir()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation);
}

bool isSystemdServiceActive(const QString &service)
{
    QProcess proc;
    proc.start(QStringLiteral("systemctl"), {QStringLiteral("--user"), QStringLiteral("is-active"), QStringLiteral("--quiet"), service});
    proc.waitForFinished(3000);
    return proc.exitStatus() == QProcess::NormalExit && proc.exitCode() == 0;
}

} // namespace

SnapshotManager::SnapshotManager(QObject *parent)
    : QObject(parent)
    , m_model(new SnapshotModel(this))
{
    QDir().mkpath(snapshotsRootDir());
    loadState();
    refresh();
}

SnapshotManager::~SnapshotManager()
{
    if (m_scriptProcess) {
        m_scriptProcess->kill();
        m_scriptProcess->waitForFinished(2000);
    }
}

QString SnapshotManager::snapshotsRootDir() const
{
    return homeDataDir() + QStringLiteral("/krestore/snapshots");
}

QString SnapshotManager::stateFilePath() const
{
    return homeDataDir() + QStringLiteral("/krestore/state.json");
}

QString SnapshotManager::defaultScriptPath() const
{
    const QStringList candidates = {
        QStringLiteral("/home/elav/Developer/KRestore/macos-golden-gate-liquid-kde/install"),
        QCoreApplication::applicationDirPath() + QStringLiteral("/../macos-golden-gate-liquid-kde/install"),
        QDir::currentPath() + QStringLiteral("/macos-golden-gate-liquid-kde/install"),
    };
    for (const QString &candidate : candidates) {
        if (QFileInfo::exists(candidate)) {
            return QFileInfo(candidate).absoluteFilePath();
        }
    }
    return {};
}

void SnapshotManager::loadState()
{
    QFile file(stateFilePath());
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }
    const auto doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isObject()) {
        return;
    }
    m_activeSnapshotId = doc.object().value(QStringLiteral("activeSnapshotId")).toString();
    m_model->setActiveSnapshotId(m_activeSnapshotId);
}

void SnapshotManager::saveState() const
{
    QDir().mkpath(QFileInfo(stateFilePath()).absolutePath());
    QFile file(stateFilePath());
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return;
    }
    QJsonObject obj;
    obj[QStringLiteral("activeSnapshotId")] = m_activeSnapshotId;
    file.write(QJsonDocument(obj).toJson(QJsonDocument::Indented));
}

void SnapshotManager::setBusy(bool busy, const QString &message)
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

void SnapshotManager::setActiveSnapshotId(const QString &id)
{
    if (m_activeSnapshotId == id) {
        return;
    }
    m_activeSnapshotId = id;
    m_model->setActiveSnapshotId(id);
    saveState();
    Q_EMIT activeSnapshotIdChanged();
}

void SnapshotManager::refresh()
{
    QList<SnapshotInfo> list;
    QDir root(snapshotsRootDir());
    const auto entries = root.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QFileInfo &entry : entries) {
        const QString dirPath = entry.absoluteFilePath();
        if (!QFileInfo::exists(dirPath + QStringLiteral("/metadata.json"))) {
            continue;
        }
        SnapshotInfo info = readSnapshotMetadata(dirPath);
        if (info.id.isEmpty()) {
            info.id = entry.fileName();
        }
        list.append(info);
    }

    std::sort(list.begin(), list.end(), [](const SnapshotInfo &a, const SnapshotInfo &b) {
        return a.createdAt > b.createdAt;
    });

    m_model->setSnapshots(list);
}

QStringList SnapshotManager::trackedConfigFiles()
{
    return {
        QStringLiteral("kdeglobals"),
        QStringLiteral("plasmarc"),
        QStringLiteral("plasmashellrc"),
        QStringLiteral("plasma-org.kde.plasma.desktop-appletsrc"),
        QStringLiteral("kwinrc"),
        QStringLiteral("kwinrulesrc"),
        QStringLiteral("kwinoutputconfig.json"),
        QStringLiteral("kcminputrc"),
        QStringLiteral("ksplashrc"),
        QStringLiteral("kscreenlockerrc"),
        QStringLiteral("kglobalshortcutsrc"),
        QStringLiteral("plasmanotifyrc"),
        QStringLiteral("plasma-localerc"),
        QStringLiteral("breezerc"),
        QStringLiteral("klassyrc"),
        QStringLiteral("lightlyrc"),
        QStringLiteral("auroraerc"),
        QStringLiteral("oxygenrc"),
        QStringLiteral("Trolltech.conf"),
        QStringLiteral("kded6rc"),
        QStringLiteral("kded5rc"),
        QStringLiteral("gtkrc"),
        QStringLiteral("gtkrc-2.0"),
        QStringLiteral("xsettingsd/xsettingsd.conf"),
    };
}

QStringList SnapshotManager::trackedOptionalCleanFiles()
{
    return {
        QStringLiteral("breezerc"),
        QStringLiteral("klassyrc"),
        QStringLiteral("lightlyrc"),
        QStringLiteral("auroraerc"),
        QStringLiteral("oxygenrc"),
        QStringLiteral("kwinrulesrc"),
        QStringLiteral("ksplashrc"),
        QStringLiteral("gtkrc"),
        QStringLiteral("gtkrc-2.0"),
        QStringLiteral("xsettingsd/xsettingsd.conf"),
    };
}

QStringList SnapshotManager::trackedConfigDirs()
{
    return {
        QStringLiteral("gtk-3.0"),
        QStringLiteral("gtk-4.0"),
        QStringLiteral("Kvantum"),
    };
}

QStringList SnapshotManager::trackedLocalShareDirs(bool includeThemes, bool includeIcons)
{
    QStringList dirs;
    if (includeThemes) {
        dirs << QStringLiteral("color-schemes")
             << QStringLiteral("plasma/desktoptheme")
             << QStringLiteral("plasma/look-and-feel")
             << QStringLiteral("plasma/plasmoids")
             << QStringLiteral("plasma/layout-templates")
             << QStringLiteral("aurorae")
             << QStringLiteral("kwin")
             << QStringLiteral("wallpapers");
    }
    if (includeIcons) {
        dirs << QStringLiteral("icons");
    }
    return dirs;
}

QStringList SnapshotManager::extractWallpaperPaths(const QString &appletsRcPath, const QString &screenLockerRcPath)
{
    QStringList paths;
    auto scanFile = [&paths](const QString &filePath) {
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            return;
        }
        bool inWallpaperGroup = false;
        while (!file.atEnd()) {
            const QString line = QString::fromUtf8(file.readLine()).trimmed();
            if (line.startsWith(QLatin1Char('['))) {
                inWallpaperGroup = line.contains(QStringLiteral("[Wallpaper]"));
                continue;
            }
            if (inWallpaperGroup && line.startsWith(QStringLiteral("Image="))) {
                QString val = line.mid(6).trimmed();
                if (val.startsWith(QStringLiteral("file://"))) {
                    val = QUrl(val).toLocalFile();
                }
                if (!val.isEmpty() && QFileInfo::exists(val) && !paths.contains(val)) {
                    paths.append(val);
                }
            }
        }
    };
    scanFile(appletsRcPath);
    scanFile(screenLockerRcPath);
    return paths;
}

SnapshotInfo SnapshotManager::extractConfigSummary(const QString &configDir)
{
    SnapshotInfo info;

    const QString kdeglobalsPath = configDir + QStringLiteral("/kdeglobals");
    if (QFileInfo::exists(kdeglobalsPath)) {
        KConfig cfg(kdeglobalsPath, KConfig::SimpleConfig);
        info.lookAndFeel = cfg.group(QStringLiteral("KDE")).readEntry(QStringLiteral("LookAndFeelPackage"));
        info.colorScheme = cfg.group(QStringLiteral("General")).readEntry(QStringLiteral("ColorScheme"));
        info.iconTheme = cfg.group(QStringLiteral("Icons")).readEntry(QStringLiteral("Theme"));
    }

    const QString plasmarcPath = configDir + QStringLiteral("/plasmarc");
    if (QFileInfo::exists(plasmarcPath)) {
        KConfig cfg(plasmarcPath, KConfig::SimpleConfig);
        info.plasmaTheme = cfg.group(QStringLiteral("Theme")).readEntry(QStringLiteral("name"));
    }
    if (info.plasmaTheme.isEmpty()) {
        if (info.lookAndFeel.contains(QStringLiteral("dark"), Qt::CaseInsensitive)) {
            info.plasmaTheme = i18n("Breeze Oscuro (predeterminado)");
        } else {
            info.plasmaTheme = i18n("Breeze (predeterminado)");
        }
    }

    const QString kcminputPath = configDir + QStringLiteral("/kcminputrc");
    if (QFileInfo::exists(kcminputPath)) {
        KConfig cfg(kcminputPath, KConfig::SimpleConfig);
        const KConfigGroup mouse = cfg.group(QStringLiteral("Mouse"));
        const QString theme = mouse.readEntry(QStringLiteral("cursorTheme"));
        const QString size = mouse.readEntry(QStringLiteral("cursorSize"));
        if (!theme.isEmpty()) {
            info.cursorTheme = size.isEmpty() ? theme : QStringLiteral("%1 (%2px)").arg(theme, size);
        }
    }

    const QString kwinrcPath = configDir + QStringLiteral("/kwinrc");
    if (QFileInfo::exists(kwinrcPath)) {
        KConfig cfg(kwinrcPath, KConfig::SimpleConfig);
        const KConfigGroup deco = cfg.group(QStringLiteral("org.kde.kdecoration2"));
        const QString theme = deco.readEntry(QStringLiteral("theme"));
        const QString library = deco.readEntry(QStringLiteral("library"));
        info.windowDecoration = !theme.isEmpty() ? theme : library;
    }
    if (info.windowDecoration.isEmpty()) {
        info.windowDecoration = i18n("Breeze (predeterminado)");
    }

    const QString appletsPath = configDir + QStringLiteral("/plasma-org.kde.plasma.desktop-appletsrc");
    if (QFileInfo::exists(appletsPath)) {
        QFile file(appletsPath);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            bool inContainmentHeader = false;
            bool inWallpaperGroup = false;
            const QRegularExpression containmentRe(QStringLiteral("^\\[Containments\\]\\[\\d+\\]$"));
            while (!file.atEnd()) {
                const QString line = QString::fromUtf8(file.readLine()).trimmed();
                if (line.startsWith(QLatin1Char('['))) {
                    inContainmentHeader = containmentRe.match(line).hasMatch();
                    inWallpaperGroup = line.contains(QStringLiteral("[Wallpaper]"));
                    continue;
                }
                if (inContainmentHeader && line == QStringLiteral("plugin=org.kde.panel")) {
                    info.panelCount++;
                } else if (inWallpaperGroup && info.wallpaper.isEmpty() && line.startsWith(QStringLiteral("Image="))) {
                    QString val = line.mid(6).trimmed();
                    if (val.startsWith(QStringLiteral("file://"))) {
                        val = QUrl(val).toLocalFile();
                    }
                    if (!val.isEmpty()) {
                        while (val.size() > 1 && val.endsWith(QLatin1Char('/'))) {
                            val.chop(1);
                        }
                        info.wallpaper = QFileInfo(val).fileName();
                        if (info.wallpaper.isEmpty()) {
                            info.wallpaper = val;
                        }
                    }
                }
            }
        }
    }

    return info;
}

qint64 SnapshotManager::directorySize(const QString &path)
{
    qint64 total = 0;
    QDirIterator it(path, QDir::Files | QDir::Hidden, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        it.next();
        total += it.fileInfo().size();
    }
    return total;
}

bool SnapshotManager::copyPathRecursively(const QString &src, const QString &dst)
{
    QFileInfo srcInfo(src);
    if (!srcInfo.exists()) {
        return true;
    }
    if (srcInfo.isDir()) {
        QDir().mkpath(dst);
        QDir srcDir(src);
        const auto entries = srcDir.entryInfoList(QDir::Files | QDir::Dirs | QDir::Hidden | QDir::NoDotAndDotDot);
        for (const QFileInfo &entry : entries) {
            if (!copyPathRecursively(entry.absoluteFilePath(), dst + QLatin1Char('/') + entry.fileName())) {
                return false;
            }
        }
        return true;
    }
    QDir().mkpath(QFileInfo(dst).absolutePath());
    if (QFileInfo::exists(dst)) {
        QFile::remove(dst);
    }
    return QFile::copy(src, dst);
}

SnapshotInfo SnapshotManager::readSnapshotMetadata(const QString &snapshotDir)
{
    SnapshotInfo info;
    QFile file(snapshotDir + QStringLiteral("/metadata.json"));
    if (!file.open(QIODevice::ReadOnly)) {
        return info;
    }
    const auto obj = QJsonDocument::fromJson(file.readAll()).object();
    info.id = obj.value(QStringLiteral("id")).toString();
    info.name = obj.value(QStringLiteral("name")).toString();
    info.description = obj.value(QStringLiteral("description")).toString();
    info.createdAt = QDateTime::fromString(obj.value(QStringLiteral("createdAt")).toString(), Qt::ISODate);
    info.includeThemes = obj.value(QStringLiteral("includeThemes")).toBool(true);
    info.includeIcons = obj.value(QStringLiteral("includeIcons")).toBool(false);
    info.sizeBytes = obj.value(QStringLiteral("sizeBytes")).toVariant().toLongLong();

    const QJsonObject summary = obj.value(QStringLiteral("summary")).toObject();
    info.lookAndFeel = summary.value(QStringLiteral("lookAndFeel")).toString();
    info.colorScheme = summary.value(QStringLiteral("colorScheme")).toString();
    info.plasmaTheme = summary.value(QStringLiteral("plasmaTheme")).toString();
    info.iconTheme = summary.value(QStringLiteral("iconTheme")).toString();
    info.cursorTheme = summary.value(QStringLiteral("cursorTheme")).toString();
    info.windowDecoration = summary.value(QStringLiteral("windowDecoration")).toString();
    info.wallpaper = summary.value(QStringLiteral("wallpaper")).toString();
    while (info.wallpaper.size() > 1 && info.wallpaper.endsWith(QLatin1Char('/'))) {
        info.wallpaper.chop(1);
    }
    if (info.wallpaper.contains(QLatin1Char('/'))) {
        const QString base = QFileInfo(info.wallpaper).fileName();
        if (!base.isEmpty()) {
            info.wallpaper = base;
        }
    }
    if (info.plasmaTheme.isEmpty()) {
        info.plasmaTheme = info.lookAndFeel.contains(QStringLiteral("dark"), Qt::CaseInsensitive)
            ? i18n("Breeze Oscuro (predeterminado)")
            : i18n("Breeze (predeterminado)");
    }
    if (info.windowDecoration.isEmpty()) {
        info.windowDecoration = i18n("Breeze (predeterminado)");
    }
    info.panelCount = summary.value(QStringLiteral("panelCount")).toInt();

    const QString previewFile = snapshotDir + QStringLiteral("/preview.png");
    if (QFileInfo::exists(previewFile)) {
        info.previewPath = QUrl::fromLocalFile(previewFile).toString();
    }
    return info;
}

bool SnapshotManager::writeSnapshotMetadata(const QString &snapshotDir, const SnapshotInfo &info)
{
    QJsonObject summary;
    summary[QStringLiteral("lookAndFeel")] = info.lookAndFeel;
    summary[QStringLiteral("colorScheme")] = info.colorScheme;
    summary[QStringLiteral("plasmaTheme")] = info.plasmaTheme;
    summary[QStringLiteral("iconTheme")] = info.iconTheme;
    summary[QStringLiteral("cursorTheme")] = info.cursorTheme;
    summary[QStringLiteral("windowDecoration")] = info.windowDecoration;
    summary[QStringLiteral("wallpaper")] = info.wallpaper;
    summary[QStringLiteral("panelCount")] = info.panelCount;

    QJsonObject obj;
    obj[QStringLiteral("id")] = info.id;
    obj[QStringLiteral("name")] = info.name;
    obj[QStringLiteral("description")] = info.description;
    obj[QStringLiteral("createdAt")] = info.createdAt.toString(Qt::ISODate);
    obj[QStringLiteral("includeThemes")] = info.includeThemes;
    obj[QStringLiteral("includeIcons")] = info.includeIcons;
    obj[QStringLiteral("sizeBytes")] = info.sizeBytes;
    obj[QStringLiteral("summary")] = summary;

    QFile file(snapshotDir + QStringLiteral("/metadata.json"));
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return false;
    }
    file.write(QJsonDocument(obj).toJson(QJsonDocument::Indented));
    return true;
}

void SnapshotManager::createSnapshot(const QString &name,
                                     const QString &description,
                                     bool includeThemes,
                                     bool includeIcons,
                                     bool captureScreenshot)
{
    if (m_busy) {
        return;
    }
    const QString cleanName = name.trimmed().isEmpty()
        ? i18n("Snapshot %1", QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm")))
        : name.trimmed();

    setBusy(true, i18n("Creando snapshot «%1»…", cleanName));

    const QString rootDir = snapshotsRootDir();
    const QString id = QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd-HHmmss"))
        + QLatin1Char('-') + QUuid::createUuid().toString(QUuid::Id128).left(6);
    const QString snapDir = rootDir + QLatin1Char('/') + id;

    auto *watcher = new QFutureWatcher<QPair<bool, QString>>(this);
    connect(watcher, &QFutureWatcher<QPair<bool, QString>>::finished, this, [this, watcher, id, cleanName]() {
        const auto result = watcher->result();
        watcher->deleteLater();
        refresh();
        if (result.first) {
            setActiveSnapshotId(id);
            setBusy(false, QString());
            Q_EMIT operationFinished(true, i18n("Snapshot «%1» guardado correctamente.", cleanName));
        } else {
            setBusy(false, QString());
            Q_EMIT operationFinished(false, result.second);
        }
    });

    watcher->setFuture(QtConcurrent::run([=]() -> QPair<bool, QString> {
        const QString cfgSrc = homeConfigDir();
        const QString dataSrc = homeDataDir();
        const QString cfgDst = snapDir + QStringLiteral("/config");
        const QString dataDst = snapDir + QStringLiteral("/local_share");

        QDir().mkpath(cfgDst);

        // Copy tracked config files
        QStringList filesToCopy = trackedConfigFiles();
        QDir cfgDir(cfgSrc);
        const auto extraPlasma = cfgDir.entryList({
            QStringLiteral("plasma*"),
            QStringLiteral("kwin*"),
            QStringLiteral("breeze*"),
            QStringLiteral("klassy*"),
            QStringLiteral("lightly*"),
            QStringLiteral("aurorae*"),
            QStringLiteral("oxygen*"),
        }, QDir::Files);
        for (const QString &f : extraPlasma) {
            if (f == QStringLiteral("plasma-nm") || f.endsWith(QStringLiteral(".lock"))) {
                continue;
            }
            if (!filesToCopy.contains(f)) {
                filesToCopy.append(f);
            }
        }

        for (const QString &rel : filesToCopy) {
            const QString srcFile = cfgSrc + QLatin1Char('/') + rel;
            if (QFileInfo::exists(srcFile)) {
                copyPathRecursively(srcFile, cfgDst + QLatin1Char('/') + rel);
            }
        }

        // Copy tracked config directories (GTK, Kvantum)
        for (const QString &relDir : trackedConfigDirs()) {
            const QString srcDir = cfgSrc + QLatin1Char('/') + relDir;
            if (QFileInfo::exists(srcDir)) {
                copyPathRecursively(srcDir, cfgDst + QLatin1Char('/') + relDir);
            }
        }

        // Copy referenced wallpaper files (so even single-file custom wallpapers survive)
        const QStringList wallpapers = extractWallpaperPaths(
            cfgDst + QStringLiteral("/plasma-org.kde.plasma.desktop-appletsrc"),
            cfgDst + QStringLiteral("/kscreenlockerrc"));
        if (!wallpapers.isEmpty()) {
            QJsonArray wpMap;
            const QString wpDir = dataDst + QStringLiteral("/referenced_wallpapers");
            QDir().mkpath(wpDir);
            int idx = 0;
            for (const QString &wp : wallpapers) {
                QFileInfo fi(wp);
                if (fi.isFile() && fi.size() < 100LL * 1024 * 1024) {
                    const QString storedName = QStringLiteral("%1_%2").arg(idx++).arg(fi.fileName());
                    if (copyPathRecursively(wp, wpDir + QLatin1Char('/') + storedName)) {
                        QJsonObject entry;
                        entry[QStringLiteral("originalPath")] = wp;
                        entry[QStringLiteral("storedName")] = storedName;
                        wpMap.append(entry);
                    }
                }
            }
            QFile mapFile(wpDir + QStringLiteral("/wallpapers_map.json"));
            if (mapFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
                mapFile.write(QJsonDocument(wpMap).toJson(QJsonDocument::Indented));
            }
        }

        // Copy local share theme/icon directories if requested
        const QStringList shareDirs = trackedLocalShareDirs(includeThemes, includeIcons);
        for (const QString &rel : shareDirs) {
            const QString srcPath = dataSrc + QLatin1Char('/') + rel;
            if (QFileInfo::exists(srcPath)) {
                copyPathRecursively(srcPath, dataDst + QLatin1Char('/') + rel);
            }
        }

        // Capture desktop preview screenshot (or fallback to wallpaper)
        if (captureScreenshot) {
            const QString fallbackWp = wallpapers.isEmpty() ? QString() : wallpapers.first();
            captureDesktopPreview(snapDir + QStringLiteral("/preview.png"), fallbackWp);
        }

        SnapshotInfo info = extractConfigSummary(cfgDst);
        info.id = id;
        info.name = cleanName;
        info.description = description.trimmed();
        info.createdAt = QDateTime::currentDateTime();
        info.includeThemes = includeThemes;
        info.includeIcons = includeIcons;
        info.sizeBytes = directorySize(snapDir);

        if (!writeSnapshotMetadata(snapDir, info)) {
            return {false, i18n("No se pudo escribir metadata.json del snapshot.")};
        }
        return {true, QString()};
    }));
}

bool SnapshotManager::captureDesktopPreview(const QString &outputPath, const QString &fallbackWallpaper)
{
    QDir().mkpath(QFileInfo(outputPath).absolutePath());

    QProcess proc;
    proc.start(QStringLiteral("spectacle"),
               {QStringLiteral("-b"), QStringLiteral("-n"), QStringLiteral("-m"), QStringLiteral("-o"), outputPath});
    const bool finished = proc.waitForFinished(8000);

    if (finished && proc.exitStatus() == QProcess::NormalExit && proc.exitCode() == 0 && QFileInfo::exists(outputPath)) {
        QImage img(outputPath);
        if (!img.isNull() && img.width() > 960) {
            img = img.scaledToWidth(960, Qt::SmoothTransformation);
            img.save(outputPath, "PNG");
        }
        return true;
    }

    if (!fallbackWallpaper.isEmpty() && QFileInfo::exists(fallbackWallpaper)) {
        QImage wp(fallbackWallpaper);
        if (!wp.isNull()) {
            if (wp.width() > 960) {
                wp = wp.scaledToWidth(960, Qt::SmoothTransformation);
            }
            return wp.save(outputPath, "PNG");
        }
    }
    return false;
}

void SnapshotManager::retakeScreenshot(const QString &id)
{
    if (m_busy || id.isEmpty()) {
        return;
    }
    const QString snapDir = snapshotsRootDir() + QLatin1Char('/') + id;
    if (!QFileInfo::exists(snapDir + QStringLiteral("/metadata.json"))) {
        return;
    }
    setBusy(true, i18n("Capturando vista previa del escritorio…"));

    auto *watcher = new QFutureWatcher<bool>(this);
    connect(watcher, &QFutureWatcher<bool>::finished, this, [this, watcher]() {
        const bool ok = watcher->result();
        watcher->deleteLater();
        refresh();
        setBusy(false, QString());
        Q_EMIT operationFinished(ok, ok
            ? i18n("Captura de vista previa actualizada.")
            : i18n("No se pudo capturar la pantalla con Spectacle."));
    });

    watcher->setFuture(QtConcurrent::run([snapDir]() {
        const QString previewPath = snapDir + QStringLiteral("/preview.png");
        QFile::remove(previewPath);
        return captureDesktopPreview(previewPath);
    }));
}

void SnapshotManager::setCustomPreview(const QString &id, const QString &imagePath)
{
    if (id.isEmpty() || imagePath.isEmpty()) {
        return;
    }
    const QString snapDir = snapshotsRootDir() + QLatin1Char('/') + id;
    if (!QFileInfo::exists(snapDir + QStringLiteral("/metadata.json"))) {
        return;
    }
    QString localPath = imagePath;
    if (localPath.startsWith(QStringLiteral("file://"))) {
        localPath = QUrl(localPath).toLocalFile();
    }
    QImage img(localPath);
    if (img.isNull()) {
        Q_EMIT operationFinished(false, i18n("No se pudo cargar la imagen seleccionada."));
        return;
    }
    if (img.width() > 960) {
        img = img.scaledToWidth(960, Qt::SmoothTransformation);
    }
    const QString previewPath = snapDir + QStringLiteral("/preview.png");
    if (img.save(previewPath, "PNG")) {
        refresh();
        Q_EMIT operationFinished(true, i18n("Vista previa personalizada guardada."));
    } else {
        Q_EMIT operationFinished(false, i18n("No se pudo guardar la vista previa."));
    }
}

void SnapshotManager::stopPlasmaShell()
{
    if (isSystemdServiceActive(QStringLiteral("plasma-plasmashell.service"))) {
        QProcess proc;
        proc.start(QStringLiteral("systemctl"), {QStringLiteral("--user"), QStringLiteral("stop"), QStringLiteral("plasma-plasmashell.service")});
        proc.waitForFinished(6000);
    } else {
        QProcess proc;
        proc.start(QStringLiteral("kquitapp6"), {QStringLiteral("plasmashell")});
        proc.waitForFinished(4000);
        QThread::msleep(500);
    }
}

void SnapshotManager::startPlasmaShell()
{
    QProcess check;
    check.start(QStringLiteral("systemctl"), {QStringLiteral("--user"), QStringLiteral("cat"), QStringLiteral("plasma-plasmashell.service")});
    check.waitForFinished(2000);
    if (check.exitStatus() == QProcess::NormalExit && check.exitCode() == 0) {
        QProcess::execute(QStringLiteral("systemctl"), {QStringLiteral("--user"), QStringLiteral("reset-failed"), QStringLiteral("plasma-plasmashell.service")});
        QProcess proc;
        proc.start(QStringLiteral("systemctl"), {QStringLiteral("--user"), QStringLiteral("start"), QStringLiteral("plasma-plasmashell.service")});
        proc.waitForFinished(6000);
    } else {
        QProcess::startDetached(QStringLiteral("plasmashell"), {});
    }
}

void SnapshotManager::notifyPlasmaReload(const QString &colorScheme,
                                         const QString &plasmaTheme,
                                         const QString &cursorTheme,
                                         const QString &cursorSize)
{
    QProcess::execute(QStringLiteral("kbuildsycoca6"), {});

    // Apply color scheme live (clear cached key first so plasma-apply-colorscheme never skips)
    QString effectiveScheme = colorScheme;
    if (effectiveScheme.isEmpty()) {
        KConfig cfg(homeConfigDir() + QStringLiteral("/kdeglobals"), KConfig::SimpleConfig);
        const QString lnf = cfg.group(QStringLiteral("KDE")).readEntry(QStringLiteral("LookAndFeelPackage"));
        if (!lnf.isEmpty()) {
            effectiveScheme = lnf.contains(QStringLiteral("dark"), Qt::CaseInsensitive)
                ? QStringLiteral("BreezeDark")
                : QStringLiteral("BreezeLight");
        }
    }
    if (!effectiveScheme.isEmpty()) {
        {
            KConfig cfg(homeConfigDir() + QStringLiteral("/kdeglobals"), KConfig::SimpleConfig);
            KConfigGroup general = cfg.group(QStringLiteral("General"));
            general.deleteEntry(QStringLiteral("ColorScheme"));
            general.deleteEntry(QStringLiteral("ColorSchemeHash"));
            cfg.sync();
        }
        QProcess::execute(QStringLiteral("plasma-apply-colorscheme"), {effectiveScheme});
    }

    // Apply Plasma desktop theme live if explicitly set
    if (!plasmaTheme.isEmpty()) {
        {
            KConfig cfg(homeConfigDir() + QStringLiteral("/plasmarc"), KConfig::SimpleConfig);
            cfg.group(QStringLiteral("Theme")).deleteEntry(QStringLiteral("name"));
            cfg.sync();
        }
        QProcess::execute(QStringLiteral("plasma-apply-desktoptheme"), {plasmaTheme});
    }

    // Apply cursor theme live on Wayland (clear cached key first so plasma-apply-cursortheme never skips)
    if (!cursorTheme.isEmpty()) {
        {
            KConfig cfg(homeConfigDir() + QStringLiteral("/kcminputrc"), KConfig::SimpleConfig);
            cfg.group(QStringLiteral("Mouse")).deleteEntry(QStringLiteral("cursorTheme"));
            cfg.sync();
        }
        QStringList args{cursorTheme};
        if (!cursorSize.isEmpty()) {
            args << QStringLiteral("--size") << cursorSize;
        }
        QProcess::execute(QStringLiteral("plasma-apply-cursortheme"), args);
    }

    // Broadcast KDE global settings change signals (0=Palette, 3=Settings, 4=Icons) before KWin reconfigure
    auto bus = QDBusConnection::sessionBus();
    auto broadcastChanges = [&bus]() {
        for (int type : {0, 3, 4}) {
            QDBusMessage sig = QDBusMessage::createSignal(
                QStringLiteral("/KGlobalSettings"),
                QStringLiteral("org.kde.KGlobalSettings"),
                QStringLiteral("notifyChange"));
            sig << type << 0;
            bus.send(sig);
        }
    };
    broadcastChanges();

    // Reload KWin (window decorations, blur, effects, rules, shadows, button layout)
    QDBusInterface kwin(QStringLiteral("org.kde.KWin"), QStringLiteral("/KWin"), QStringLiteral("org.kde.KWin"));
    if (kwin.isValid()) {
        kwin.call(QDBus::Block, QStringLiteral("reconfigure"));
    }

    // Reload kded6
    QDBusInterface kded(QStringLiteral("org.kde.kded6"), QStringLiteral("/kded"), QStringLiteral("org.kde.kded6"));
    if (kded.isValid()) {
        kded.call(QDBus::Block, QStringLiteral("reconfigure"));
    }

    broadcastChanges();
}

void SnapshotManager::applySnapshot(const QString &id)
{
    if (m_busy || id.isEmpty()) {
        return;
    }

    const QString snapDir = snapshotsRootDir() + QLatin1Char('/') + id;
    if (!QFileInfo::exists(snapDir + QStringLiteral("/metadata.json"))) {
        Q_EMIT operationFinished(false, i18n("No se encontró el snapshot seleccionado."));
        return;
    }

    const SnapshotInfo meta = readSnapshotMetadata(snapDir);
    setBusy(true, i18n("Aplicando snapshot «%1» y recargando Plasma…", meta.name));

    auto *watcher = new QFutureWatcher<QPair<bool, QString>>(this);
    connect(watcher, &QFutureWatcher<QPair<bool, QString>>::finished, this, [this, watcher, id, meta]() {
        const auto result = watcher->result();
        watcher->deleteLater();
        if (result.first) {
            setActiveSnapshotId(id);
            setBusy(false, QString());
            Q_EMIT operationFinished(true, i18n("Snapshot «%1» aplicado y Plasma recargado.", meta.name));
        } else {
            setBusy(false, QString());
            Q_EMIT operationFinished(false, result.second);
        }
    });

    watcher->setFuture(QtConcurrent::run([=]() -> QPair<bool, QString> {
        const QString cfgSrc = snapDir + QStringLiteral("/config");
        const QString dataSrc = snapDir + QStringLiteral("/local_share");
        const QString cfgDst = homeConfigDir();
        const QString dataDst = homeDataDir();

        // 1. Stop plasmashell before overwriting appletsrc/plasmashellrc so it doesn't flush stale state on exit
        stopPlasmaShell();

        // 2. Clean optional config files & tracked config dirs that were added after the snapshot
        for (const QString &rel : trackedOptionalCleanFiles()) {
            if (!QFileInfo::exists(cfgSrc + QLatin1Char('/') + rel)) {
                QFile::remove(cfgDst + QLatin1Char('/') + rel);
            }
        }
        for (const QString &relDir : trackedConfigDirs()) {
            QDir(cfgDst + QLatin1Char('/') + relDir).removeRecursively();
        }

        // Restore config files & dirs
        if (QFileInfo::exists(cfgSrc)) {
            if (!copyPathRecursively(cfgSrc, cfgDst)) {
                startPlasmaShell();
                return {false, i18n("Error al restaurar archivos de configuración en ~/.config.")};
            }
        }

        // 3. Clean & restore local_share themes/icons if present
        if (meta.includeThemes) {
            for (const QString &rel : trackedLocalShareDirs(true, false)) {
                QDir(dataDst + QLatin1Char('/') + rel).removeRecursively();
            }
        }
        if (QFileInfo::exists(dataSrc)) {
            QDir srcDataDir(dataSrc);
            const auto subdirs = srcDataDir.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot);
            for (const QFileInfo &sub : subdirs) {
                if (sub.fileName() == QStringLiteral("referenced_wallpapers")) {
                    continue;
                }
                if (sub.fileName() == QStringLiteral("icons") && meta.includeIcons) {
                    QDir(dataDst + QStringLiteral("/icons")).removeRecursively();
                }
                copyPathRecursively(sub.absoluteFilePath(), dataDst + QLatin1Char('/') + sub.fileName());
            }

            // Restore referenced wallpapers if their original paths are missing
            const QString wpDir = dataSrc + QStringLiteral("/referenced_wallpapers");
            QFile mapFile(wpDir + QStringLiteral("/wallpapers_map.json"));
            if (mapFile.open(QIODevice::ReadOnly)) {
                const auto arr = QJsonDocument::fromJson(mapFile.readAll()).array();
                for (const QJsonValue &val : arr) {
                    const QJsonObject obj = val.toObject();
                    const QString orig = obj.value(QStringLiteral("originalPath")).toString();
                    const QString stored = wpDir + QLatin1Char('/') + obj.value(QStringLiteral("storedName")).toString();
                    if (!orig.isEmpty() && !QFileInfo::exists(orig) && QFileInfo::exists(stored)) {
                        copyPathRecursively(stored, orig);
                    }
                }
            }
        }

        // Read colorScheme, plasmaTheme, cursorTheme & cursorSize from restored configs
        QString colorScheme;
        const QString kdeglobalsPath = cfgDst + QStringLiteral("/kdeglobals");
        if (QFileInfo::exists(kdeglobalsPath)) {
            KConfig cfg(kdeglobalsPath, KConfig::SimpleConfig);
            colorScheme = cfg.group(QStringLiteral("General")).readEntry(QStringLiteral("ColorScheme"));
        }

        QString plasmaTheme;
        const QString plasmarcPath = cfgDst + QStringLiteral("/plasmarc");
        if (QFileInfo::exists(plasmarcPath)) {
            KConfig cfg(plasmarcPath, KConfig::SimpleConfig);
            plasmaTheme = cfg.group(QStringLiteral("Theme")).readEntry(QStringLiteral("name"));
        }

        QString cursorTheme;
        QString cursorSize;
        const QString kcminputPath = cfgDst + QStringLiteral("/kcminputrc");
        if (QFileInfo::exists(kcminputPath)) {
            KConfig cfg(kcminputPath, KConfig::SimpleConfig);
            const KConfigGroup mouse = cfg.group(QStringLiteral("Mouse"));
            cursorTheme = mouse.readEntry(QStringLiteral("cursorTheme"));
            cursorSize = mouse.readEntry(QStringLiteral("cursorSize"));
        }

        // 4. Notify KDE/KWin and restart plasmashell
        notifyPlasmaReload(colorScheme, plasmaTheme, cursorTheme, cursorSize);
        startPlasmaShell();

        return {true, QString()};
    }));
}

void SnapshotManager::reloadPlasma()
{
    if (m_busy) {
        return;
    }
    setBusy(true, i18n("Recargando Plasma y KWin…"));

    auto *watcher = new QFutureWatcher<void>(this);
    connect(watcher, &QFutureWatcher<void>::finished, this, [this, watcher]() {
        watcher->deleteLater();
        setBusy(false, QString());
        Q_EMIT operationFinished(true, i18n("Plasma y KWin recargados."));
    });

    watcher->setFuture(QtConcurrent::run([]() {
        stopPlasmaShell();

        QString colorScheme;
        if (QFileInfo::exists(homeConfigDir() + QStringLiteral("/kdeglobals"))) {
            KConfig cfg(homeConfigDir() + QStringLiteral("/kdeglobals"), KConfig::SimpleConfig);
            colorScheme = cfg.group(QStringLiteral("General")).readEntry(QStringLiteral("ColorScheme"));
        }
        QString plasmaTheme;
        if (QFileInfo::exists(homeConfigDir() + QStringLiteral("/plasmarc"))) {
            KConfig cfg(homeConfigDir() + QStringLiteral("/plasmarc"), KConfig::SimpleConfig);
            plasmaTheme = cfg.group(QStringLiteral("Theme")).readEntry(QStringLiteral("name"));
        }
        QString cursorTheme;
        QString cursorSize;
        if (QFileInfo::exists(homeConfigDir() + QStringLiteral("/kcminputrc"))) {
            KConfig cfg(homeConfigDir() + QStringLiteral("/kcminputrc"), KConfig::SimpleConfig);
            const KConfigGroup mouse = cfg.group(QStringLiteral("Mouse"));
            cursorTheme = mouse.readEntry(QStringLiteral("cursorTheme"));
            cursorSize = mouse.readEntry(QStringLiteral("cursorSize"));
        }

        notifyPlasmaReload(colorScheme, plasmaTheme, cursorTheme, cursorSize);
        startPlasmaShell();
    }));
}

void SnapshotManager::deleteSnapshot(const QString &id)
{
    if (m_busy || id.isEmpty()) {
        return;
    }
    const QString snapDir = snapshotsRootDir() + QLatin1Char('/') + id;
    QDir dir(snapDir);
    if (dir.exists() && dir.removeRecursively()) {
        if (m_activeSnapshotId == id) {
            setActiveSnapshotId(QString());
        }
        refresh();
        Q_EMIT operationFinished(true, i18n("Snapshot eliminado."));
    } else {
        Q_EMIT operationFinished(false, i18n("No se pudo eliminar el snapshot."));
    }
}

void SnapshotManager::renameSnapshot(const QString &id,
                                     const QString &newName,
                                     const QString &newDescription)
{
    if (id.isEmpty()) {
        return;
    }
    const QString snapDir = snapshotsRootDir() + QLatin1Char('/') + id;
    if (!QFileInfo::exists(snapDir + QStringLiteral("/metadata.json"))) {
        return;
    }
    SnapshotInfo info = readSnapshotMetadata(snapDir);
    if (!newName.trimmed().isEmpty()) {
        info.name = newName.trimmed();
    }
    info.description = newDescription.trimmed();
    writeSnapshotMetadata(snapDir, info);
    refresh();
}

void SnapshotManager::runCustomizationScript(const QString &scriptPath, bool createBackupFirst)
{
    if (m_scriptProcess) {
        return;
    }
    const QString trimmed = scriptPath.trimmed();
    if (trimmed.isEmpty() || !QFileInfo::exists(trimmed)) {
        Q_EMIT operationFinished(false, i18n("La ruta del script o ejecutable no existe: %1", trimmed));
        return;
    }

    auto startProcess = [this, trimmed]() {
        m_scriptOutput.clear();
        m_scriptOutput += i18n("▶ Ejecutando: %1\n\n", trimmed);
        Q_EMIT scriptOutputChanged();

        m_scriptProcess = new QProcess(this);
        m_scriptProcess->setProcessChannelMode(QProcess::MergedChannels);
        m_scriptProcess->setWorkingDirectory(QFileInfo(trimmed).absolutePath());

        connect(m_scriptProcess, &QProcess::readyReadStandardOutput, this, [this]() {
            if (!m_scriptProcess) {
                return;
            }
            m_scriptOutput += QString::fromLocal8Bit(m_scriptProcess->readAllStandardOutput());
            Q_EMIT scriptOutputChanged();
        });

        connect(m_scriptProcess, qOverload<int, QProcess::ExitStatus>(&QProcess::finished),
                this, [this](int exitCode, QProcess::ExitStatus status) {
            const bool ok = (status == QProcess::NormalExit && exitCode == 0);
            m_scriptOutput += ok
                ? i18n("\n✔ Proceso finalizado con código %1.\n", exitCode)
                : i18n("\n✖ Proceso terminado con error (código %1).\n", exitCode);
            Q_EMIT scriptOutputChanged();

            m_scriptProcess->deleteLater();
            m_scriptProcess = nullptr;
            Q_EMIT scriptRunningChanged();
            Q_EMIT scriptFinished(exitCode);
        });

        Q_EMIT scriptRunningChanged();

        QFileInfo fi(trimmed);
        if (fi.isExecutable() && !fi.isDir()) {
            m_scriptProcess->start(trimmed, {});
        } else if (trimmed.endsWith(QStringLiteral(".py"))) {
            m_scriptProcess->start(QStringLiteral("python3"), {trimmed});
        } else {
            m_scriptProcess->start(QStringLiteral("bash"), {trimmed});
        }
    };

    if (createBackupFirst) {
        const QString autoName = i18n("Respaldo automático (%1)", QDateTime::currentDateTime().toString(QStringLiteral("dd/MM HH:mm")));
        const QString autoDesc = i18n("Creado automáticamente antes de ejecutar %1", QFileInfo(trimmed).fileName());
        auto *conn = new QMetaObject::Connection;
        *conn = connect(this, &SnapshotManager::operationFinished, this, [this, conn, startProcess](bool ok, const QString &) {
            QObject::disconnect(*conn);
            delete conn;
            if (ok) {
                startProcess();
            }
        });
        createSnapshot(autoName, autoDesc, true, false);
    } else {
        startProcess();
    }
}

void SnapshotManager::stopCustomizationScript()
{
    if (m_scriptProcess) {
        m_scriptProcess->terminate();
        if (!m_scriptProcess->waitForFinished(2000)) {
            m_scriptProcess->kill();
        }
    }
}

void SnapshotManager::clearScriptOutput()
{
    m_scriptOutput.clear();
    Q_EMIT scriptOutputChanged();
}

QVariantMap SnapshotManager::inspectCurrentConfig() const
{
    const SnapshotInfo current = extractConfigSummary(homeConfigDir());
    return {
        {QStringLiteral("lookAndFeel"), current.lookAndFeel},
        {QStringLiteral("colorScheme"), current.colorScheme},
        {QStringLiteral("plasmaTheme"), current.plasmaTheme},
        {QStringLiteral("iconTheme"), current.iconTheme},
        {QStringLiteral("cursorTheme"), current.cursorTheme},
        {QStringLiteral("windowDecoration"), current.windowDecoration},
        {QStringLiteral("wallpaper"), current.wallpaper},
        {QStringLiteral("panelCount"), current.panelCount},
    };
}

QString SnapshotManager::uiLanguage() const
{
    KConfig cfg(QStringLiteral("krestorerc"), KConfig::SimpleConfig);
    return cfg.group(QStringLiteral("General")).readEntry(QStringLiteral("Language"), QStringLiteral("system"));
}

void SnapshotManager::setUiLanguage(const QString &lang)
{
    KConfig cfg(QStringLiteral("krestorerc"), KConfig::SimpleConfig);
    cfg.group(QStringLiteral("General")).writeEntry(QStringLiteral("Language"), lang);
    cfg.sync();

    QProcess::startDetached(QCoreApplication::applicationFilePath(), {});
    QCoreApplication::quit();
}
