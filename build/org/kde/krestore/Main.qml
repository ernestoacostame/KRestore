import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Dialogs
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

Kirigami.ApplicationWindow {
    id: root

    title: i18n("KRestore — Snapshots de Plasma")
    width: 980
    height: 700
    minimumWidth: 640
    minimumHeight: 500

    property var currentSummary: snapshotManager.inspectCurrentConfig()

    function refreshCurrentSummary() {
        currentSummary = snapshotManager.inspectCurrentConfig()
    }

    Connections {
        target: snapshotManager
        function onOperationFinished(success, message) {
            feedbackBanner.type = success ? Kirigami.MessageType.Positive : Kirigami.MessageType.Error
            feedbackBanner.text = message
            feedbackBanner.visible = true
            refreshCurrentSummary()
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

            QQC2.Label {
                text: i18n("Nombre:")
            }
            QQC2.TextField {
                id: renameNameField
                Layout.fillWidth: true
            }
            QQC2.Label {
                text: i18n("Descripción (opcional):")
            }
            QQC2.TextField {
                id: renameDescField
                Layout.fillWidth: true
            }
        }

        onAccepted: {
            snapshotManager.renameSnapshot(targetId, renameNameField.text, renameDescField.text)
        }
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

                QQC2.Label {
                    Kirigami.FormData.label: i18n("Tema Plasma:")
                    text: detailsDialog.snapData.plasmaTheme || "—"
                }
                QQC2.Label {
                    Kirigami.FormData.label: i18n("Esquema de colores:")
                    text: detailsDialog.snapData.colorScheme || "—"
                }
                QQC2.Label {
                    Kirigami.FormData.label: i18n("Iconos:")
                    text: detailsDialog.snapData.iconTheme || "—"
                }
                QQC2.Label {
                    Kirigami.FormData.label: i18n("Cursores:")
                    text: detailsDialog.snapData.cursorTheme || "—"
                }
                QQC2.Label {
                    Kirigami.FormData.label: i18n("Decoración:")
                    text: detailsDialog.snapData.windowDecoration || "—"
                }
                QQC2.Label {
                    Kirigami.FormData.label: i18n("Fondo de pantalla:")
                    text: detailsDialog.snapData.wallpaper || "—"
                }
                QQC2.Label {
                    Kirigami.FormData.label: i18n("Paneles:")
                    text: String(detailsDialog.snapData.panelCount ?? 0)
                }
                QQC2.Label {
                    Kirigami.FormData.label: i18n("Look & Feel:")
                    text: detailsDialog.snapData.lookAndFeel || "—"
                }
            }
        }
    }

    pageStack.initialPage: Kirigami.ScrollablePage {
        id: mainPage
        title: i18n("Snapshots de Plasma")

        actions: [
            Kirigami.Action {
                text: i18n("Crear Snapshot")
                icon.name: "list-add"
                enabled: !snapshotManager.busy
                onTriggered: createDialog.openForCreate()
            },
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

        header: ColumnLayout {
            spacing: Kirigami.Units.smallSpacing

            Kirigami.InlineMessage {
                id: feedbackBanner
                Layout.fillWidth: true
                Layout.margins: Kirigami.Units.smallSpacing
                showCloseButton: true
                visible: false
            }

            QQC2.ProgressBar {
                Layout.fillWidth: true
                Layout.leftMargin: Kirigami.Units.smallSpacing
                Layout.rightMargin: Kirigami.Units.smallSpacing
                indeterminate: true
                visible: snapshotManager.busy
            }

            QQC2.Label {
                Layout.fillWidth: true
                Layout.leftMargin: Kirigami.Units.smallSpacing
                Layout.rightMargin: Kirigami.Units.smallSpacing
                text: snapshotManager.statusMessage
                font.italic: true
                opacity: 0.8
                visible: snapshotManager.busy && snapshotManager.statusMessage.length > 0
            }
        }

        ColumnLayout {
            width: parent.width
            spacing: Kirigami.Units.largeSpacing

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

            // Global Theme-style grid of snapshot cards
            GridLayout {
                id: snapshotsGrid
                Layout.fillWidth: true
                columns: Math.max(1, Math.floor((mainPage.width - Kirigami.Units.largeSpacing * 2) / 250))
                columnSpacing: Kirigami.Units.largeSpacing
                rowSpacing: Kirigami.Units.largeSpacing

                Repeater {
                    model: snapshotManager.snapshots

                    delegate: SnapshotCard {
                        Layout.fillWidth: true
                        Layout.preferredWidth: 240
                        Layout.maximumWidth: 340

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

            Kirigami.PlaceholderMessage {
                Layout.fillWidth: true
                Layout.topMargin: Kirigami.Units.gridUnit * 2
                visible: snapshotManager.snapshots.count === 0
                icon.name: "document-revert"
                text: i18n("No hay snapshots guardados")
                explanation: i18n("Crea un snapshot para guardar una captura visual y toda tu configuración actual de Plasma (paneles, fondo, temas, iconos, cursores y KWin).")
                helpfulAction: Kirigami.Action {
                    text: i18n("Crear primer Snapshot")
                    icon.name: "list-add"
                    onTriggered: createDialog.openForCreate()
                }
            }
        }
    }
}
