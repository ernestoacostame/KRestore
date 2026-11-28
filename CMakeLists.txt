cmake_minimum_required(VERSION 3.20)

project(krestore VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(ECM 6.0.0 REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

include(KDEInstallDirs)
include(KDECMakeSettings)
include(KDECompilerSettings NO_POLICY_SCOPE)
include(ECMFindQmlModule)

find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Qml
    Quick
    QuickControls2
    Widgets
    DBus
    Concurrent
)

find_package(KF6 REQUIRED COMPONENTS
    CoreAddons
    I18n
    Config
    IconThemes
    Kirigami
)

ecm_find_qmlmodule(org.kde.kirigami REQUIRED)

add_executable(krestore
    src/main.cpp
    src/snapshotmanager.h
    src/snapshotmanager.cpp
    src/snapshotmodel.h
    src/snapshotmodel.cpp
    src/wallpaperlayoutmanager.h
    src/wallpaperlayoutmanager.cpp
)

qt_policy(SET QTP0001 NEW)
qt_policy(SET QTP0004 NEW)

set_source_files_properties(
    src/qml/Main.qml
    PROPERTIES QT_RESOURCE_ALIAS Main.qml
)
set_source_files_properties(
    src/qml/SnapshotCard.qml
    PROPERTIES QT_RESOURCE_ALIAS SnapshotCard.qml
)
set_source_files_properties(
    src/qml/CreateSnapshotDialog.qml
    PROPERTIES QT_RESOURCE_ALIAS CreateSnapshotDialog.qml
)
set_source_files_properties(
    src/qml/ApplyScriptDialog.qml
    PROPERTIES QT_RESOURCE_ALIAS ApplyScriptDialog.qml
)
set_source_files_properties(
    src/qml/WallpapersPage.qml
    PROPERTIES QT_RESOURCE_ALIAS WallpapersPage.qml
)
set_source_files_properties(
    src/qml/LayoutPage.qml
    PROPERTIES QT_RESOURCE_ALIAS LayoutPage.qml
)

qt_add_qml_module(krestore
    URI org.kde.krestore
    VERSION 1.0
    QML_FILES
        src/qml/Main.qml
        src/qml/SnapshotCard.qml
        src/qml/CreateSnapshotDialog.qml
        src/qml/ApplyScriptDialog.qml
        src/qml/WallpapersPage.qml
        src/qml/LayoutPage.qml
)

target_link_libraries(krestore PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Widgets
    Qt6::DBus
    Qt6::Concurrent
    KF6::CoreAddons
    KF6::I18n
    KF6::ConfigCore
    KF6::IconThemes
    KF6::Kirigami
)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/org.kde.krestore.desktop.in
    ${CMAKE_CURRENT_BINARY_DIR}/org.kde.krestore.desktop
    @ONLY
)

install(TARGETS krestore ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/org.kde.krestore.desktop DESTINATION ${KDE_INSTALL_APPDIR})

ki18n_install(po)
