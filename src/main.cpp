#include "snapshotmanager.h"
#include "wallpaperlayoutmanager.h"

#include <KAboutData>
#include <KIconTheme>
#include <KLocalizedContext>
#include <KLocalizedString>

#include <QApplication>
#include <QIcon>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>

int main(int argc, char *argv[])
{
    KIconTheme::initTheme();
    QApplication app(argc, argv);

    KLocalizedString::setApplicationDomain("krestore");

    KAboutData aboutData(
        QStringLiteral("krestore"),
        i18n("KRestore"),
        QStringLiteral("1.0.0"),
        i18n("Gestor de snapshots y restauración para KDE Plasma"),
        KAboutLicense::GPL_V3,
        i18n("© 2026 KRestore"));
    KAboutData::setApplicationData(aboutData);

    QApplication::setWindowIcon(QIcon::fromTheme(QStringLiteral("document-revert")));

    if (qEnvironmentVariableIsEmpty("QT_QUICK_CONTROLS_STYLE")) {
        QQuickStyle::setStyle(QStringLiteral("org.kde.desktop"));
    }

    SnapshotManager manager;
    WallpaperLayoutManager wlManager;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextObject(new KLocalizedContext(&engine));
    engine.rootContext()->setContextProperty(QStringLiteral("snapshotManager"), &manager);
    engine.rootContext()->setContextProperty(QStringLiteral("wallpaperLayoutManager"), &wlManager);

    engine.loadFromModule(QStringLiteral("org.kde.krestore"), QStringLiteral("Main"));
    if (engine.rootObjects().isEmpty()) {
        return -1;
    }

    return app.exec();
}
