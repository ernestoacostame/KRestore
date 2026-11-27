import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

Kirigami.AbstractCard {
    id: card

    signal applyRequested()
    signal renameRequested()
    signal deleteRequested()

    highlighted: model.isActive

    contentItem: ColumnLayout {
        spacing: Kirigami.Units.smallSpacing

        RowLayout {
            Layout.fillWidth: true
            spacing: Kirigami.Units.smallSpacing

            Kirigami.Icon {
                source: model.isActive ? "emblem-default" : "preferences-desktop-theme"
                Layout.preferredWidth: Kirigami.Units.iconSizes.medium
                Layout.preferredHeight: Kirigami.Units.iconSizes.medium
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 2

                RowLayout {
                    spacing: Kirigami.Units.smallSpacing

                    Kirigami.Heading {
                        level: 4
                        text: model.name
                        elide: Text.ElideRight
                    }

                    QQC2.Label {
                        visible: model.isActive
                        text: i18n("Activo")
                        font.bold: true
                        font.pointSize: Kirigami.Theme.smallFont.pointSize
                        color: Kirigami.Theme.positiveTextColor
                        padding: 4
                        background: Rectangle {
                            radius: 4
                            color: Qt.rgba(Kirigami.Theme.positiveTextColor.r,
                                           Kirigami.Theme.positiveTextColor.g,
                                           Kirigami.Theme.positiveTextColor.b, 0.15)
                        }
                    }
                }

                QQC2.Label {
                    text: i18n("Creado: %1  •  Tamaño: %2", model.createdAtDisplay, model.sizeDisplay)
                    opacity: 0.7
                    font: Kirigami.Theme.smallFont
                }
            }

            RowLayout {
                spacing: Kirigami.Units.smallSpacing

                QQC2.Button {
                    text: i18n("Aplicar")
                    icon.name: "dialog-ok-apply"
                    highlighted: !model.isActive
                    enabled: !snapshotManager.busy
                    onClicked: card.applyRequested()
                }

                QQC2.ToolButton {
                    icon.name: "edit-rename"
                    enabled: !snapshotManager.busy
                    QQC2.ToolTip.visible: hovered
                    QQC2.ToolTip.text: i18n("Renombrar / Editar descripción")
                    onClicked: card.renameRequested()
                }

                QQC2.ToolButton {
                    icon.name: "edit-delete"
                    enabled: !snapshotManager.busy
                    QQC2.ToolTip.visible: hovered
                    QQC2.ToolTip.text: i18n("Eliminar snapshot")
                    onClicked: card.deleteRequested()
                }
            }
        }

        QQC2.Label {
            visible: model.description.length > 0
            text: model.description
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
            opacity: 0.85
        }

        Kirigami.Separator {
            Layout.fillWidth: true
        }

        GridLayout {
            Layout.fillWidth: true
            columns: card.width > 650 ? 4 : 2
            columnSpacing: Kirigami.Units.largeSpacing
            rowSpacing: 2

            QQC2.Label {
                text: i18n("<b>Plasma:</b> %1", model.plasmaTheme || "—")
                font: Kirigami.Theme.smallFont
                elide: Text.ElideRight
                Layout.fillWidth: true
            }
            QQC2.Label {
                text: i18n("<b>Colores:</b> %1", model.colorScheme || "—")
                font: Kirigami.Theme.smallFont
                elide: Text.ElideRight
                Layout.fillWidth: true
            }
            QQC2.Label {
                text: i18n("<b>Iconos:</b> %1", model.iconTheme || "—")
                font: Kirigami.Theme.smallFont
                elide: Text.ElideRight
                Layout.fillWidth: true
            }
            QQC2.Label {
                text: i18n("<b>Cursores:</b> %1", model.cursorTheme || "—")
                font: Kirigami.Theme.smallFont
                elide: Text.ElideRight
                Layout.fillWidth: true
            }
            QQC2.Label {
                text: i18n("<b>Decoración:</b> %1", model.windowDecoration || "—")
                font: Kirigami.Theme.smallFont
                elide: Text.ElideRight
                Layout.fillWidth: true
            }
            QQC2.Label {
                text: i18n("<b>Fondo:</b> %1", model.wallpaper || "—")
                font: Kirigami.Theme.smallFont
                elide: Text.ElideRight
                Layout.fillWidth: true
            }
            QQC2.Label {
                text: i18n("<b>Paneles:</b> %1", model.panelCount)
                font: Kirigami.Theme.smallFont
                Layout.fillWidth: true
            }
            QQC2.Label {
                text: i18n("<b>Extras:</b> %1",
                           model.includeIcons ? i18n("Temas + Iconos")
                                              : (model.includeThemes ? i18n("Temas locales") : i18n("Solo config")))
                font: Kirigami.Theme.smallFont
                elide: Text.ElideRight
                Layout.fillWidth: true
            }
        }
    }
}
