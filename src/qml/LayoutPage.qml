import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

Kirigami.ScrollablePage {
    id: page
    title: i18n("Layout del Escritorio")

    titleDelegate: RowLayout {
        spacing: Kirigami.Units.smallSpacing
        QQC2.ToolButton {
            icon.name: globalDrawer.drawerOpen ? "sidebar-collapse-left" : "sidebar-expand-left"
            QQC2.ToolTip.visible: hovered
            QQC2.ToolTip.text: globalDrawer.drawerOpen ? i18n("Ocultar panel lateral") : i18n("Mostrar panel lateral")
            onClicked: globalDrawer.drawerOpen = !globalDrawer.drawerOpen
        }
        Kirigami.Heading {
            text: page.title
            elide: Text.ElideRight
            Layout.fillWidth: true
        }
    }

    property var layouts: [
        {
            id: "plasma",
            name: i18n("Plasma por defecto"),
            subtitle: i18n("Panel inferior estándar de KDE Plasma con lanzador de aplicaciones, paginador de escritorios, gestor de tareas solo iconos, bandeja del sistema y reloj.")
        },
        {
            id: "macos",
            name: i18n("Estilo macOS"),
            subtitle: i18n("Panel superior con menú de aplicaciones, menú global, separador y bandeja del sistema. Dock inferior flotante con gestor de tareas solo iconos.")
        },
        {
            id: "win11",
            name: i18n("Estilo Windows 11"),
            subtitle: i18n("Panel inferior con menú de aplicaciones y gestor de tareas solo iconos centrados, más bandeja del sistema y reloj a la derecha.")
        },
        {
            id: "win10",
            name: i18n("Estilo Windows 10"),
            subtitle: i18n("Panel inferior clásico con lanzador de aplicaciones a la izquierda, gestor de tareas tradicional con etiquetas y bandeja a la derecha.")
        }
    ]

    property string pendingLayoutId: ""

    Connections {
        target: snapshotManager
        function onOperationFinished(success, message) {
            if (page.pendingLayoutId.length > 0) {
                var lid = page.pendingLayoutId
                page.pendingLayoutId = ""
                if (success) {
                    wallpaperLayoutManager.applyLayout(lid, preserveTaskManagerCheck.checked)
                }
            }
        }
    }

    function applySelectedLayout(layoutId, layoutName) {
        if (backupBeforeLayout.checked) {
            page.pendingLayoutId = layoutId
            var now = new Date()
            var pad = function(n) { return n < 10 ? "0" + n : String(n) }
            var snapName = i18n("Antes de %1 (%2/%3 %4:%5)",
                                layoutName,
                                pad(now.getDate()), pad(now.getMonth() + 1),
                                pad(now.getHours()), pad(now.getMinutes()))
            snapshotManager.createSnapshot(snapName, i18n("Respaldo automático antes de cambiar layout"), false, false, true)
        } else {
            wallpaperLayoutManager.applyLayout(layoutId, preserveTaskManagerCheck.checked)
        }
    }

    ColumnLayout {
        width: parent.width
        spacing: Kirigami.Units.largeSpacing

        Kirigami.InlineMessage {
            Layout.fillWidth: true
            type: root.bannerType
            text: root.bannerText
            visible: root.bannerVisible
            showCloseButton: true
            onVisibleChanged: if (!visible) root.bannerVisible = false
        }

        QQC2.ProgressBar {
            Layout.fillWidth: true
            indeterminate: true
            visible: snapshotManager.busy || wallpaperLayoutManager.busy
        }

        QQC2.Label {
            Layout.fillWidth: true
            text: snapshotManager.busy ? snapshotManager.statusMessage : wallpaperLayoutManager.statusMessage
            font.italic: true
            opacity: 0.8
            visible: (snapshotManager.busy && snapshotManager.statusMessage.length > 0)
                  || (wallpaperLayoutManager.busy && wallpaperLayoutManager.statusMessage.length > 0)
        }

        Kirigami.AbstractCard {
            Layout.fillWidth: true
            contentItem: ColumnLayout {
                spacing: Kirigami.Units.smallSpacing

                RowLayout {
                    Layout.fillWidth: true
                    spacing: Kirigami.Units.mediumSpacing
                    Kirigami.Icon {
                        source: "preferences-desktop-display"
                        Layout.preferredWidth: Kirigami.Units.iconSizes.medium
                        Layout.preferredHeight: Kirigami.Units.iconSizes.medium
                    }
                    QQC2.CheckBox {
                        id: backupBeforeLayout
                        Layout.fillWidth: true
                        text: i18n("Crear snapshot rápido de respaldo antes de cambiar el layout")
                        checked: true
                    }
                }

                QQC2.CheckBox {
                    id: preserveTaskManagerCheck
                    Layout.fillWidth: true
                    text: i18n("Conservar aplicaciones fijadas y configuración del gestor de tareas (desmarcar para crear desde cero)")
                    checked: true
                }
            }
        }

        GridLayout {
            Layout.fillWidth: true
            columns: Math.max(1, Math.floor((page.width - Kirigami.Units.largeSpacing * 2) / 300))
            columnSpacing: Kirigami.Units.largeSpacing
            rowSpacing: Kirigami.Units.largeSpacing

            Repeater {
                model: page.layouts

                delegate: Kirigami.AbstractCard {
                    Layout.fillWidth: true
                    Layout.preferredWidth: 300
                    Layout.alignment: Qt.AlignTop

                    contentItem: ColumnLayout {
                        spacing: Kirigami.Units.mediumSpacing

                        // Visual wireframe preview of the layout
                        Rectangle {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 160
                            radius: Kirigami.Units.smallSpacing
                            color: Qt.rgba(Kirigami.Theme.highlightColor.r, Kirigami.Theme.highlightColor.g, Kirigami.Theme.highlightColor.b, 0.14)
                            border.width: 1
                            border.color: Qt.rgba(Kirigami.Theme.textColor.r, Kirigami.Theme.textColor.g, Kirigami.Theme.textColor.b, 0.2)
                            clip: true

                            // Top bar (macOS only)
                            Rectangle {
                                visible: modelData.id === "macos"
                                anchors.top: parent.top
                                anchors.left: parent.left
                                anchors.right: parent.right
                                height: 18
                                color: Qt.rgba(Kirigami.Theme.backgroundColor.r, Kirigami.Theme.backgroundColor.g, Kirigami.Theme.backgroundColor.b, 0.9)

                                RowLayout {
                                    anchors.fill: parent
                                    anchors.leftMargin: 6
                                    anchors.rightMargin: 6
                                    spacing: 6
                                    Rectangle { width: 10; height: 10; radius: 5; color: Kirigami.Theme.highlightColor }
                                    Rectangle { width: 42; height: 6; radius: 2; color: Kirigami.Theme.textColor; opacity: 0.5 }
                                    Item { Layout.fillWidth: true }
                                    Rectangle { width: 28; height: 6; radius: 2; color: Kirigami.Theme.textColor; opacity: 0.5 }
                                }
                            }

                            // Fake window in the middle
                            Rectangle {
                                anchors.centerIn: parent
                                width: parent.width * 0.55
                                height: parent.height * 0.45
                                radius: 6
                                color: Kirigami.Theme.backgroundColor
                                border.width: 1
                                border.color: Qt.rgba(Kirigami.Theme.textColor.r, Kirigami.Theme.textColor.g, Kirigami.Theme.textColor.b, 0.25)
                                opacity: 0.85
                            }

                            // macOS floating bottom dock
                            Rectangle {
                                visible: modelData.id === "macos"
                                anchors.bottom: parent.bottom
                                anchors.bottomMargin: 8
                                anchors.horizontalCenter: parent.horizontalCenter
                                width: 120
                                height: 24
                                radius: 8
                                color: Qt.rgba(Kirigami.Theme.backgroundColor.r, Kirigami.Theme.backgroundColor.g, Kirigami.Theme.backgroundColor.b, 0.92)
                                border.width: 1
                                border.color: Qt.rgba(Kirigami.Theme.textColor.r, Kirigami.Theme.textColor.g, Kirigami.Theme.textColor.b, 0.2)

                                Row {
                                    anchors.centerIn: parent
                                    spacing: 6
                                    Repeater {
                                        model: 5
                                        Rectangle { width: 14; height: 14; radius: 4; color: Kirigami.Theme.highlightColor; opacity: 0.85 }
                                    }
                                }
                            }

                            // Windows 11 centered bottom panel
                            Rectangle {
                                visible: modelData.id === "win11"
                                anchors.bottom: parent.bottom
                                anchors.left: parent.left
                                anchors.right: parent.right
                                height: 24
                                color: Qt.rgba(Kirigami.Theme.backgroundColor.r, Kirigami.Theme.backgroundColor.g, Kirigami.Theme.backgroundColor.b, 0.92)

                                Row {
                                    anchors.centerIn: parent
                                    spacing: 6
                                    Rectangle { width: 14; height: 14; radius: 3; color: Kirigami.Theme.highlightColor }
                                    Repeater {
                                        model: 4
                                        Rectangle { width: 14; height: 14; radius: 3; color: Kirigami.Theme.textColor; opacity: 0.45 }
                                    }
                                }
                                Rectangle {
                                    anchors.right: parent.right
                                    anchors.rightMargin: 8
                                    anchors.verticalCenter: parent.verticalCenter
                                    width: 28; height: 6; radius: 2
                                    color: Kirigami.Theme.textColor; opacity: 0.5
                                }
                            }

                            // Plasma default & Windows 10 left-aligned bottom panel
                            Rectangle {
                                visible: modelData.id === "win10" || modelData.id === "plasma"
                                anchors.bottom: parent.bottom
                                anchors.left: parent.left
                                anchors.right: parent.right
                                height: 24
                                color: Qt.rgba(Kirigami.Theme.backgroundColor.r, Kirigami.Theme.backgroundColor.g, Kirigami.Theme.backgroundColor.b, 0.92)

                                Row {
                                    anchors.left: parent.left
                                    anchors.leftMargin: 8
                                    anchors.verticalCenter: parent.verticalCenter
                                    spacing: 6
                                    Rectangle { width: 14; height: 14; radius: modelData.id === "plasma" ? 7 : 2; color: Kirigami.Theme.highlightColor }
                                    Repeater {
                                        model: modelData.id === "plasma" ? 4 : 3
                                        Rectangle {
                                            width: modelData.id === "plasma" ? 14 : 32
                                            height: modelData.id === "plasma" ? 14 : 12
                                            radius: modelData.id === "plasma" ? 3 : 2
                                            color: Kirigami.Theme.textColor
                                            opacity: 0.4
                                        }
                                    }
                                }
                                Rectangle {
                                    anchors.right: parent.right
                                    anchors.rightMargin: 8
                                    anchors.verticalCenter: parent.verticalCenter
                                    width: 28; height: 6; radius: 2
                                    color: Kirigami.Theme.textColor; opacity: 0.5
                                }
                            }
                        }

                        Kirigami.Heading {
                            level: 3
                            text: modelData.name
                        }

                        QQC2.Label {
                            Layout.fillWidth: true
                            text: modelData.subtitle
                            wrapMode: Text.WordWrap
                            opacity: 0.8
                        }

                        QQC2.Button {
                            Layout.fillWidth: true
                            text: i18n("Aplicar")
                            icon.name: "dialog-ok-apply"
                            highlighted: true
                            enabled: !wallpaperLayoutManager.busy && !snapshotManager.busy
                            onClicked: page.applySelectedLayout(modelData.id, modelData.name)
                        }
                    }
                }
            }
        }
    }
}
