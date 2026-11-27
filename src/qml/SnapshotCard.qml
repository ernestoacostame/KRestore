import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

Item {
    id: card

    signal applyRequested()
    signal retakeScreenshotRequested()
    signal pickCustomImageRequested()
    signal renameRequested()
    signal deleteRequested()
    signal detailsRequested()

    property bool hovered: hoverHandler.hovered

    implicitHeight: layout.implicitHeight + Kirigami.Units.smallSpacing * 2

    HoverHandler {
        id: hoverHandler
    }

    ColumnLayout {
        id: layout
        anchors.fill: parent
        anchors.margins: Kirigami.Units.smallSpacing
        spacing: Kirigami.Units.smallSpacing

        // Thumbnail frame (Global Theme style)
        Rectangle {
            id: thumbFrame
            Layout.fillWidth: true
            Layout.preferredHeight: Math.round(width * 0.60)
            radius: Kirigami.Units.smallSpacing
            color: Kirigami.Theme.backgroundColor
            border.width: model.isActive ? 3 : (card.hovered ? 2 : 1)
            border.color: model.isActive
                ? Kirigami.Theme.highlightColor
                : (card.hovered ? Kirigami.Theme.hoverColor : Qt.rgba(Kirigami.Theme.textColor.r, Kirigami.Theme.textColor.g, Kirigami.Theme.textColor.b, 0.2))
            clip: true

            Image {
                id: previewImg
                anchors.fill: parent
                anchors.margins: thumbFrame.border.width
                source: model.previewPath
                cache: false
                asynchronous: true
                fillMode: Image.PreserveAspectCrop
                visible: model.previewPath.length > 0 && status === Image.Ready
            }

            // Fallback placeholder when no screenshot exists yet
            ColumnLayout {
                anchors.centerIn: parent
                visible: !previewImg.visible
                spacing: Kirigami.Units.smallSpacing

                Kirigami.Icon {
                    source: "preferences-desktop-theme"
                    Layout.alignment: Qt.AlignHCenter
                    Layout.preferredWidth: Kirigami.Units.iconSizes.huge
                    Layout.preferredHeight: Kirigami.Units.iconSizes.huge
                    opacity: 0.6
                }
                QQC2.Label {
                    text: i18n("Sin captura previa")
                    opacity: 0.6
                    font: Kirigami.Theme.smallFont
                    Layout.alignment: Qt.AlignHCenter
                }
            }

            // Double-click thumbnail to apply
            TapHandler {
                onDoubleTapped: {
                    if (!snapshotManager.busy) {
                        card.applyRequested()
                    }
                }
            }

            // Active badge (top-left)
            Rectangle {
                visible: model.isActive
                anchors.top: parent.top
                anchors.left: parent.left
                anchors.margins: Kirigami.Units.smallSpacing + 2
                radius: 4
                color: Kirigami.Theme.highlightColor
                implicitWidth: activeLbl.implicitWidth + 12
                implicitHeight: activeLbl.implicitHeight + 4

                QQC2.Label {
                    id: activeLbl
                    anchors.centerIn: parent
                    text: i18n("Activo")
                    color: Kirigami.Theme.highlightedTextColor
                    font.bold: true
                    font.pointSize: Kirigami.Theme.smallFont.pointSize
                }
            }

            // Overlay action buttons (bottom-right on hover, just like Global Theme KCM)
            RowLayout {
                anchors.bottom: parent.bottom
                anchors.right: parent.right
                anchors.margins: Kirigami.Units.smallSpacing + 2
                spacing: 4
                visible: card.hovered
                opacity: card.hovered ? 1.0 : 0.0

                Behavior on opacity {
                    NumberAnimation { duration: 120 }
                }

                QQC2.RoundButton {
                    icon.name: "camera-photo"
                    implicitWidth: 32
                    implicitHeight: 32
                    enabled: !snapshotManager.busy
                    QQC2.ToolTip.visible: hovered
                    QQC2.ToolTip.text: i18n("Tomar nueva captura del escritorio")
                    onClicked: card.retakeScreenshotRequested()
                }

                QQC2.RoundButton {
                    icon.name: "insert-image"
                    implicitWidth: 32
                    implicitHeight: 32
                    enabled: !snapshotManager.busy
                    QQC2.ToolTip.visible: hovered
                    QQC2.ToolTip.text: i18n("Elegir imagen personalizada")
                    onClicked: card.pickCustomImageRequested()
                }

                QQC2.RoundButton {
                    icon.name: "edit-rename"
                    implicitWidth: 32
                    implicitHeight: 32
                    enabled: !snapshotManager.busy
                    QQC2.ToolTip.visible: hovered
                    QQC2.ToolTip.text: i18n("Renombrar / Editar")
                    onClicked: card.renameRequested()
                }

                QQC2.RoundButton {
                    icon.name: "edit-delete"
                    implicitWidth: 32
                    implicitHeight: 32
                    enabled: !snapshotManager.busy
                    QQC2.ToolTip.visible: hovered
                    QQC2.ToolTip.text: i18n("Eliminar snapshot")
                    onClicked: card.deleteRequested()
                }
            }
        }

        // Centered title & metadata (Global Theme style)
        QQC2.Label {
            Layout.fillWidth: true
            text: model.name
            font.bold: model.isActive
            horizontalAlignment: Text.AlignHCenter
            elide: Text.ElideRight
        }

        QQC2.Label {
            Layout.fillWidth: true
            text: i18n("%1 • %2", model.createdAtDisplay, model.sizeDisplay)
            font: Kirigami.Theme.smallFont
            opacity: 0.65
            horizontalAlignment: Text.AlignHCenter
            elide: Text.ElideRight
        }

        // Apply + Details row
        RowLayout {
            Layout.fillWidth: true
            spacing: Kirigami.Units.smallSpacing

            QQC2.Button {
                Layout.fillWidth: true
                text: model.isActive ? i18n("Reaplicar") : i18n("Aplicar")
                icon.name: "dialog-ok-apply"
                highlighted: !model.isActive
                enabled: !snapshotManager.busy
                onClicked: card.applyRequested()
            }

            QQC2.ToolButton {
                icon.name: "documentinfo"
                QQC2.ToolTip.visible: hovered
                QQC2.ToolTip.text: i18n("Ver detalles del snapshot")
                onClicked: card.detailsRequested()
            }
        }
    }
}
