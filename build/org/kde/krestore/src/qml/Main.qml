import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

Kirigami.ApplicationWindow {
    id: root

    title: i18n("KRestore — Snapshots de Plasma")
    width: 880
    height: 680
    minimumWidth: 620
    minimumHeight: 480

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
            anchors.margins: Kirigami.Units.largeSpacing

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

            // Current Plasma state summary card
            Kirigami.AbstractCard {
                Layout.fillWidth: true

                contentItem: ColumnLayout {
                    spacing: Kirigami.Units.smallSpacing

                    RowLayout {
                        Layout.fillWidth: true
                        Kirigami.Icon {
                            source: "plasma"
                            Layout.preferredWidth: Kirigami.Units.iconSizes.medium
                            Layout.preferredHeight: Kirigami.Units.iconSizes.medium
                        }
                        Kirigami.Heading {
                            level: 3
                            text: i18n("Configuración actual de Plasma")
                            Layout.fillWidth: true
                        }
                        QQC2.ToolButton {
                            icon.name: "view-refresh"
                            QQC2.ToolTip.visible: hovered
                            QQC2.ToolTip.text: i18n("Actualizar lectura actual")
                            onClicked: root.refreshCurrentSummary()
                        }
                    }

                    GridLayout {
                        Layout.fillWidth: true
                        columns: root.width > 700 ? 4 : 2
                        columnSpacing: Kirigami.Units.largeSpacing
                        rowSpacing: Kirigami.Units.smallSpacing

                        QQC2.Label {
                            text: i18n("<b>Tema Plasma:</b> %1", root.currentSummary.plasmaTheme || i18n("Predeterminado"))
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                        QQC2.Label {
                            text: i18n("<b>Colores:</b> %1", root.currentSummary.colorScheme || i18n("Predeterminado"))
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                        QQC2.Label {
                            text: i18n("<b>Iconos:</b> %1", root.currentSummary.iconTheme || i18n("Predeterminado"))
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                        QQC2.Label {
                            text: i18n("<b>Cursores:</b> %1", root.currentSummary.cursorTheme || i18n("Predeterminado"))
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                        QQC2.Label {
                            text: i18n("<b>Decoración:</b> %1", root.currentSummary.windowDecoration || i18n("Breeze"))
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                        QQC2.Label {
                            text: i18n("<b>Fondo:</b> %1", root.currentSummary.wallpaper || i18n("Sin definir"))
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                        QQC2.Label {
                            text: i18n("<b>Paneles:</b> %1", root.currentSummary.panelCount ?? 0)
                            Layout.fillWidth: true
                        }
                        QQC2.Label {
                            text: i18n("<b>Look & Feel:</b> %1", root.currentSummary.lookAndFeel || i18n("Ninguno"))
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                    }
                }
            }

            // Snapshots list
            Repeater {
                model: snapshotManager.snapshots

                delegate: SnapshotCard {
                    Layout.fillWidth: true
                    onApplyRequested: snapshotManager.applySnapshot(model.snapshotId)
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
                }
            }

            Kirigami.PlaceholderMessage {
                Layout.fillWidth: true
                Layout.topMargin: Kirigami.Units.gridUnit * 2
                visible: snapshotManager.snapshots.rowCount() === 0
                icon.name: "document-revert"
                text: i18n("No hay snapshots guardados")
                explanation: i18n("Crea un snapshot para guardar tu configuración actual de Plasma (paneles, fondo, temas, iconos, cursores y KWin) antes de aplicar personalizaciones.")
                helpfulAction: Kirigami.Action {
                    text: i18n("Crear primer Snapshot")
                    icon.name: "list-add"
                    onTriggered: createDialog.openForCreate()
                }
            }
        }
    }
}
