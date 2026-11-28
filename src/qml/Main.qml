import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Dialogs
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

Kirigami.ApplicationWindow {
    id: root

    title: i18n("KRestore — Snapshots de Plasma")
    width: 1120
    height: 740
    minimumWidth: 720
    minimumHeight: 520

    property int currentSection: 0 // 0 = Global, 1 = Wallpapers, 2 = Layout
    property var currentSummary: snapshotManager.inspectCurrentConfig()
    property bool bannerVisible: false
    property string bannerText: ""
    property int bannerType: Kirigami.MessageType.Information

    function refreshCurrentSummary() {
        currentSummary = snapshotManager.inspectCurrentConfig()
    }

    function showFeedback(success, message) {
        bannerType = success ? Kirigami.MessageType.Positive : Kirigami.MessageType.Error
        bannerText = message
        bannerVisible = true
    }

    Connections {
        target: snapshotManager
        function onOperationFinished(success, message) {
            root.showFeedback(success, message)
            root.refreshCurrentSummary()
        }
    }

    Connections {
        target: wallpaperLayoutManager
        function onOperationFinished(success, message) {
            root.showFeedback(success, message)
            root.refreshCurrentSummary()
        }
    }

    globalDrawer: Kirigami.GlobalDrawer {
        id: drawer
        title: i18n("KRestore")
        titleIcon: "document-revert"
        modal: !root.wideScreen
        collapsible: false
        width: 220

        actions: [
            Kirigami.Action {
                text: i18n("Global")
                icon.name: "preferences-desktop-theme"
                checked: root.currentSection === 0
                onTriggered: {
                    root.currentSection = 0
                    root.pageStack.replace(globalPageComponent)
                }
            },
            Kirigami.Action {
                text: i18n("Wallpapers")
                icon.name: "preferences-desktop-wallpaper"
                checked: root.currentSection === 1
                onTriggered: {
                    root.currentSection = 1
                    root.pageStack.replace(wallpapersPageComponent)
                }
            },
            Kirigami.Action {
                text: i18n("Layout")
                icon.name: "preferences-desktop-display"
                checked: root.currentSection === 2
                onTriggered: {
                    root.currentSection = 2
                    root.pageStack.replace(layoutPageComponent)
                }
            }
        ]

        footer: Item {
            implicitHeight: langCol.implicitHeight + Kirigami.Units.largeSpacing * 2
            ColumnLayout {
                id: langCol
                anchors.fill: parent
                anchors.leftMargin: Kirigami.Units.largeSpacing
                anchors.rightMargin: Kirigami.Units.largeSpacing
                anchors.topMargin: Kirigami.Units.smallSpacing
                anchors.bottomMargin: Kirigami.Units.largeSpacing
                spacing: 4

                QQC2.Label {
                    text: i18n("Idioma / Language:")
                    font: Kirigami.Theme.smallFont
                    opacity: 0.75
                }
                QQC2.ComboBox {
                    id: langCombo
                    Layout.fillWidth: true
                    textRole: "label"
                    valueRole: "code"
                    model: [
                        { code: "system", label: i18n("Sistema") },
                        { code: "es", label: "Español" },
                        { code: "en", label: "English" }
                    ]
                    Component.onCompleted: {
                        var cur = snapshotManager.uiLanguage()
                        for (var i = 0; i < model.length; i++) {
                            if (model[i].code === cur) {
                                currentIndex = i
                                break
                            }
                        }
                    }
                    onActivated: {
                        var chosen = model[currentIndex].code
                        if (chosen !== snapshotManager.uiLanguage()) {
                            snapshotManager.setUiLanguage(chosen)
                        }
                    }
                }
            }
        }
    }

    CreateSnapshotDialog {
        id: createDialog
    }

    ApplyScriptDialog {
        id: scriptDialog
    }

    FileDialog {
        id: previewImagePicker
        property string targetId: ""
        title: i18n("Seleccionar imagen de vista previa")
        nameFilters: [i18n("Imágenes (*.png *.jpg *.jpeg *.webp)")]
        onAccepted: {
            snapshotManager.setCustomPreview(targetId, selectedFile.toString())
        }
    }

    Kirigami.PromptDialog {
        id: renameDialog
        property string targetId: ""
        title: i18n("Editar Snapshot")
        standardButtons: Kirigami.Dialog.Save | Kirigami.Dialog.Cancel

        ColumnLayout {
            spacing: Kirigami.Units.smallSpacing
            QQC2.Label { text: i18n("Nombre:") }
            QQC2.TextField { id: renameNameField; Layout.fillWidth: true }
            QQC2.Label { text: i18n("Descripción (opcional):") }
            QQC2.TextField { id: renameDescField; Layout.fillWidth: true }
        }

        onAccepted: snapshotManager.renameSnapshot(targetId, renameNameField.text, renameDescField.text)
    }

    Kirigami.PromptDialog {
        id: deleteDialog
        property string targetId: ""
        property string targetName: ""
        title: i18n("Eliminar Snapshot")
        subtitle: i18n("¿Seguro que deseas eliminar «%1»? Esta acción no se puede deshacer.", targetName)
        standardButtons: Kirigami.Dialog.Ok | Kirigami.Dialog.Cancel
        onAccepted: snapshotManager.deleteSnapshot(targetId)
    }

    Kirigami.PromptDialog {
        id: detailsDialog
        property var snapData: ({})
        title: snapData.name || i18n("Detalles del Snapshot")
        standardButtons: Kirigami.Dialog.Close

        ColumnLayout {
            spacing: Kirigami.Units.smallSpacing
            QQC2.Label {
                visible: (detailsDialog.snapData.description || "").length > 0
                text: detailsDialog.snapData.description || ""
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
                opacity: 0.85
            }
            Kirigami.FormLayout {
                Layout.fillWidth: true
                QQC2.Label { Kirigami.FormData.label: i18n("Tema Plasma:"); text: detailsDialog.snapData.plasmaTheme || "—" }
                QQC2.Label { Kirigami.FormData.label: i18n("Esquema de colores:"); text: detailsDialog.snapData.colorScheme || "—" }
                QQC2.Label { Kirigami.FormData.label: i18n("Iconos:"); text: detailsDialog.snapData.iconTheme || "—" }
                QQC2.Label { Kirigami.FormData.label: i18n("Cursores:"); text: detailsDialog.snapData.cursorTheme || "—" }
                QQC2.Label { Kirigami.FormData.label: i18n("Decoración:"); text: detailsDialog.snapData.windowDecoration || "—" }
                QQC2.Label { Kirigami.FormData.label: i18n("Fondo de pantalla:"); text: detailsDialog.snapData.wallpaper || "—" }
                QQC2.Label { Kirigami.FormData.label: i18n("Paneles:"); text: String(detailsDialog.snapData.panelCount ?? 0) }
                QQC2.Label { Kirigami.FormData.label: i18n("Look & Feel:"); text: detailsDialog.snapData.lookAndFeel || "—" }
            }
        }
    }

    pageStack.initialPage: globalPageComponent

    Component {
        id: globalPageComponent

        Kirigami.ScrollablePage {
            id: globalPage
            title: i18n("Global — Snapshots de Plasma")

            titleDelegate: RowLayout {
                spacing: Kirigami.Units.smallSpacing
                QQC2.ToolButton {
                    icon.name: drawer.drawerOpen ? "sidebar-collapse-left" : "sidebar-expand-left"
                    QQC2.ToolTip.visible: hovered
                    QQC2.ToolTip.text: drawer.drawerOpen ? i18n("Ocultar panel lateral") : i18n("Mostrar panel lateral")
                    onClicked: drawer.drawerOpen = !drawer.drawerOpen
                }
                Kirigami.Heading {
                    text: globalPage.title
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }
            }

            actions: [
                Kirigami.Action {
                    text: i18n("Aplicar Script / Carpeta")
                    icon.name: "system-software-install"
                    enabled: !snapshotManager.busy
                    onTriggered: scriptDialog.open()
                },
                Kirigami.Action {
                    text: i18n("Recargar Plasma")
                    icon.name: "view-refresh"
                    enabled: !snapshotManager.busy
                    onTriggered: snapshotManager.reloadPlasma()
                }
            ]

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

                // Compact current Plasma state bar
                Kirigami.AbstractCard {
                    Layout.fillWidth: true

                    contentItem: RowLayout {
                        spacing: Kirigami.Units.mediumSpacing

                        Kirigami.Icon {
                            source: "plasma"
                            Layout.preferredWidth: Kirigami.Units.iconSizes.medium
                            Layout.preferredHeight: Kirigami.Units.iconSizes.medium
                        }

                        QQC2.Label {
                            Layout.fillWidth: true
                            wrapMode: Text.WordWrap
                            text: i18n("<b>Actual:</b> Plasma %1 • Colores %2 • Iconos %3 • Cursores %4 • Paneles: %5",
                                       root.currentSummary.plasmaTheme || "—",
                                       root.currentSummary.colorScheme || "—",
                                       root.currentSummary.iconTheme || "—",
                                       root.currentSummary.cursorTheme || "—",
                                       root.currentSummary.panelCount ?? 0)
                        }

                        QQC2.ToolButton {
                            icon.name: "view-refresh"
                            QQC2.ToolTip.visible: hovered
                            QQC2.ToolTip.text: i18n("Actualizar lectura actual")
                            onClicked: root.refreshCurrentSummary()
                        }
                    }
                }

                // Global Theme-style grid of snapshot cards + "+ Nuevo Snapshot" card
                GridLayout {
                    id: snapshotsGrid
                    Layout.fillWidth: true
                    columns: Math.max(1, Math.floor((globalPage.width - Kirigami.Units.largeSpacing * 2) / 250))
                    columnSpacing: Kirigami.Units.largeSpacing
                    rowSpacing: Kirigami.Units.largeSpacing

                    // "+ Nuevo Snapshot" square-like card matching thumbnail size
                    Item {
                        id: newSnapshotTile
                        Layout.fillWidth: true
                        Layout.preferredWidth: 240
                        Layout.maximumWidth: 340
                        Layout.alignment: Qt.AlignTop
                        implicitHeight: newSnapCol.implicitHeight + Kirigami.Units.smallSpacing * 2

                        property bool hovered: newSnapHover.hovered

                        HoverHandler {
                            id: newSnapHover
                        }

                        ColumnLayout {
                            id: newSnapCol
                            anchors.fill: parent
                            anchors.margins: Kirigami.Units.smallSpacing
                            spacing: Kirigami.Units.smallSpacing

                            Rectangle {
                                Layout.fillWidth: true
                                Layout.preferredHeight: Math.round(width * 0.60)
                                radius: Kirigami.Units.smallSpacing
                                color: newSnapshotTile.hovered
                                    ? Qt.rgba(Kirigami.Theme.highlightColor.r, Kirigami.Theme.highlightColor.g, Kirigami.Theme.highlightColor.b, 0.12)
                                    : Qt.rgba(Kirigami.Theme.textColor.r, Kirigami.Theme.textColor.g, Kirigami.Theme.textColor.b, 0.04)
                                border.width: 2
                                border.color: newSnapshotTile.hovered
                                    ? Kirigami.Theme.highlightColor
                                    : Qt.rgba(Kirigami.Theme.textColor.r, Kirigami.Theme.textColor.g, Kirigami.Theme.textColor.b, 0.25)

                                Kirigami.Icon {
                                    anchors.centerIn: parent
                                    source: "list-add"
                                    Layout.preferredWidth: Kirigami.Units.iconSizes.huge
                                    Layout.preferredHeight: Kirigami.Units.iconSizes.huge
                                    width: Kirigami.Units.iconSizes.huge
                                    height: Kirigami.Units.iconSizes.huge
                                    opacity: newSnapshotTile.hovered ? 1.0 : 0.7
                                }

                                TapHandler {
                                    enabled: !snapshotManager.busy
                                    onTapped: createDialog.openForCreate()
                                }
                            }

                            QQC2.Label {
                                Layout.fillWidth: true
                                text: i18n("Nuevo Snapshot")
                                font.bold: true
                                horizontalAlignment: Text.AlignHCenter
                            }

                            QQC2.Label {
                                Layout.fillWidth: true
                                text: i18n("Capturar estado actual")
                                font: Kirigami.Theme.smallFont
                                opacity: 0.65
                                horizontalAlignment: Text.AlignHCenter
                            }
                        }
                    }

                    Repeater {
                        model: snapshotManager.snapshots

                        delegate: SnapshotCard {
                            Layout.fillWidth: true
                            Layout.preferredWidth: 240
                            Layout.maximumWidth: 340
                            Layout.alignment: Qt.AlignTop

                            onApplyRequested: snapshotManager.applySnapshot(model.snapshotId)
                            onRetakeScreenshotRequested: snapshotManager.retakeScreenshot(model.snapshotId)
                            onPickCustomImageRequested: {
                                previewImagePicker.targetId = model.snapshotId
                                previewImagePicker.open()
                            }
                            onRenameRequested: {
                                renameDialog.targetId = model.snapshotId
                                renameNameField.text = model.name
                                renameDescField.text = model.description
                                renameDialog.open()
                            }
                            onDeleteRequested: {
                                deleteDialog.targetId = model.snapshotId
                                deleteDialog.targetName = model.name
                                deleteDialog.open()
                            }
                            onDetailsRequested: {
                                detailsDialog.snapData = {
                                    name: model.name,
                                    description: model.description,
                                    plasmaTheme: model.plasmaTheme,
                                    colorScheme: model.colorScheme,
                                    iconTheme: model.iconTheme,
                                    cursorTheme: model.cursorTheme,
                                    windowDecoration: model.windowDecoration,
                                    wallpaper: model.wallpaper,
                                    panelCount: model.panelCount,
                                    lookAndFeel: model.lookAndFeel
                                }
                                detailsDialog.open()
                            }
                        }
                    }
                }
            }
        }
    }

    Component {
        id: wallpapersPageComponent
        WallpapersPage {}
    }

    Component {
        id: layoutPageComponent
        LayoutPage {}
    }
}
