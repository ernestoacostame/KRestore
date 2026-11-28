import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Dialogs
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

Kirigami.ScrollablePage {
    id: page
    title: i18n("Wallpapers")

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

    actions: [
        Kirigami.Action {
            text: i18n("Actualizar lista")
            icon.name: "view-refresh"
            enabled: !wallpaperLayoutManager.busy
            onTriggered: {
                wallpaperLayoutManager.refreshMonitors()
                wallpaperLayoutManager.refreshWallpapers()
            }
        }
    ]

    FileDialog {
        id: addWallpaperDialog
        title: i18n("Seleccionar nuevo Wallpaper")
        nameFilters: [i18n("Imágenes (*.png *.jpg *.jpeg *.webp *.avif *.heic)")]
        onAccepted: {
            wallpaperLayoutManager.addCustomWallpaper(selectedFile.toString())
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

        // Target monitor + destination checkboxes (Desktop, Lock Screen, Login Screen)
        Kirigami.AbstractCard {
            Layout.fillWidth: true

            contentItem: ColumnLayout {
                spacing: Kirigami.Units.smallSpacing

                RowLayout {
                    Layout.fillWidth: true
                    spacing: Kirigami.Units.mediumSpacing

                    QQC2.Label {
                        text: i18n("<b>Monitor:</b>")
                    }

                    QQC2.ComboBox {
                        id: monitorCombo
                        Layout.preferredWidth: 260
                        model: wallpaperLayoutManager.monitors
                        textRole: "name"
                        valueRole: "index"
                        currentIndex: 0
                        enabled: !wallpaperLayoutManager.busy
                    }

                    Item { Layout.fillWidth: true }
                }

                Flow {
                    Layout.fillWidth: true
                    spacing: Kirigami.Units.largeSpacing

                    QQC2.Label {
                        text: i18n("<b>Aplicar en:</b>")
                        height: desktopCheck.height
                        verticalAlignment: Text.AlignVCenter
                    }

                    QQC2.CheckBox {
                        id: desktopCheck
                        text: i18n("Escritorio")
                        checked: true
                        enabled: !wallpaperLayoutManager.busy
                    }

                    QQC2.CheckBox {
                        id: lockCheck
                        text: i18n("Pantalla de bloqueo")
                        checked: true
                        enabled: !wallpaperLayoutManager.busy
                    }

                    QQC2.CheckBox {
                        id: loginCheck
                        text: i18n("Pantalla de login (pedirá contraseña)")
                        checked: true
                        enabled: !wallpaperLayoutManager.busy
                    }
                }
            }
        }

        // Wallpapers grid + "+ Nuevo Wallpaper" card
        GridLayout {
            Layout.fillWidth: true
            columns: Math.max(1, Math.floor((page.width - Kirigami.Units.largeSpacing * 2) / 230))
            columnSpacing: Kirigami.Units.largeSpacing
            rowSpacing: Kirigami.Units.largeSpacing

            // "+ Nuevo Wallpaper" card
            Item {
                id: newWpTile
                Layout.fillWidth: true
                Layout.preferredWidth: 220
                Layout.maximumWidth: 320
                Layout.alignment: Qt.AlignTop
                implicitHeight: newWpCol.implicitHeight + Kirigami.Units.smallSpacing * 2

                property bool hovered: newWpHover.hovered
                HoverHandler { id: newWpHover }

                ColumnLayout {
                    id: newWpCol
                    anchors.fill: parent
                    anchors.margins: Kirigami.Units.smallSpacing
                    spacing: Kirigami.Units.smallSpacing

                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: Math.round(width * 0.60)
                        radius: Kirigami.Units.smallSpacing
                        color: newWpTile.hovered
                            ? Qt.rgba(Kirigami.Theme.highlightColor.r, Kirigami.Theme.highlightColor.g, Kirigami.Theme.highlightColor.b, 0.12)
                            : Qt.rgba(Kirigami.Theme.textColor.r, Kirigami.Theme.textColor.g, Kirigami.Theme.textColor.b, 0.04)
                        border.width: 2
                        border.color: newWpTile.hovered
                            ? Kirigami.Theme.highlightColor
                            : Qt.rgba(Kirigami.Theme.textColor.r, Kirigami.Theme.textColor.g, Kirigami.Theme.textColor.b, 0.25)

                        Kirigami.Icon {
                            anchors.centerIn: parent
                            source: "list-add"
                            width: Kirigami.Units.iconSizes.huge
                            height: Kirigami.Units.iconSizes.huge
                            opacity: newWpTile.hovered ? 1.0 : 0.7
                        }

                        TapHandler {
                            enabled: !wallpaperLayoutManager.busy
                            onTapped: addWallpaperDialog.open()
                        }
                    }

                    QQC2.Label {
                        Layout.fillWidth: true
                        text: i18n("Nuevo Wallpaper")
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                    }

                    QQC2.Label {
                        Layout.fillWidth: true
                        text: i18n("Añadir imagen local")
                        font: Kirigami.Theme.smallFont
                        opacity: 0.65
                        horizontalAlignment: Text.AlignHCenter
                    }
                }
            }

            Repeater {
                model: wallpaperLayoutManager.wallpapers

                delegate: Item {
                    id: wpCard
                    Layout.fillWidth: true
                    Layout.preferredWidth: 220
                    Layout.maximumWidth: 320
                    Layout.alignment: Qt.AlignTop
                    implicitHeight: wpCol.implicitHeight + Kirigami.Units.smallSpacing * 2

                    property bool hovered: wpHover.hovered
                    HoverHandler { id: wpHover }

                    function applyThisWallpaper() {
                        var monIdx = monitorCombo.currentValue !== undefined ? monitorCombo.currentValue : -1
                        wallpaperLayoutManager.applyWallpaper(
                            modelData.path,
                            monIdx,
                            desktopCheck.checked,
                            lockCheck.checked,
                            loginCheck.checked
                        )
                    }

                    ColumnLayout {
                        id: wpCol
                        anchors.fill: parent
                        anchors.margins: Kirigami.Units.smallSpacing
                        spacing: Kirigami.Units.smallSpacing

                        Rectangle {
                            Layout.fillWidth: true
                            Layout.preferredHeight: Math.round(width * 0.60)
                            radius: Kirigami.Units.smallSpacing
                            color: Kirigami.Theme.backgroundColor
                            border.width: wpCard.hovered ? 2 : 1
                            border.color: wpCard.hovered
                                ? Kirigami.Theme.highlightColor
                                : Qt.rgba(Kirigami.Theme.textColor.r, Kirigami.Theme.textColor.g, Kirigami.Theme.textColor.b, 0.2)
                            clip: true

                            Image {
                                anchors.fill: parent
                                anchors.margins: parent.border.width
                                source: modelData.previewUrl
                                asynchronous: true
                                sourceSize.width: 480
                                fillMode: Image.PreserveAspectCrop
                            }

                            TapHandler {
                                onDoubleTapped: {
                                    if (!wallpaperLayoutManager.busy) {
                                        wpCard.applyThisWallpaper()
                                    }
                                }
                            }
                        }

                        QQC2.Label {
                            Layout.fillWidth: true
                            text: modelData.name
                            horizontalAlignment: Text.AlignHCenter
                            elide: Text.ElideRight
                        }

                        QQC2.Button {
                            Layout.fillWidth: true
                            text: i18n("Aplicar")
                            icon.name: "dialog-ok-apply"
                            enabled: !wallpaperLayoutManager.busy && (desktopCheck.checked || lockCheck.checked || loginCheck.checked)
                            onClicked: wpCard.applyThisWallpaper()
                        }
                    }
                }
            }
        }
    }
}
