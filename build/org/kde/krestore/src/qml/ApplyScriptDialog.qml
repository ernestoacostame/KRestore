import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Dialogs
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

Kirigami.Dialog {
    id: dialog

    title: i18n("Aplicar Personalización / Script")
    preferredWidth: 640
    preferredHeight: 460
    standardButtons: Kirigami.Dialog.Close

    FileDialog {
        id: filePicker
        title: i18n("Seleccionar script o ejecutable")
        onAccepted: {
            var path = selectedFile.toString()
            if (path.startsWith("file://")) {
                path = path.substring(7)
            }
            scriptPathField.text = path
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: Kirigami.Units.largeSpacing
        spacing: Kirigami.Units.smallSpacing

        QQC2.Label {
            text: i18n("Ejecuta un instalador o script de personalización (por ejemplo, el de esta carpeta).")
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: Kirigami.Units.smallSpacing

            QQC2.TextField {
                id: scriptPathField
                Layout.fillWidth: true
                text: snapshotManager.defaultScriptPath
                placeholderText: i18n("/ruta/al/script/install")
                enabled: !snapshotManager.scriptRunning
            }

            QQC2.Button {
                text: i18n("Examinar…")
                icon.name: "document-open"
                enabled: !snapshotManager.scriptRunning
                onClicked: filePicker.open()
            }
        }

        QQC2.CheckBox {
            id: backupCheck
            text: i18n("Crear snapshot de seguridad automáticamente antes de ejecutar")
            checked: true
            enabled: !snapshotManager.scriptRunning
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: Kirigami.Units.smallSpacing

            QQC2.Button {
                text: i18n("Ejecutar")
                icon.name: "system-run"
                highlighted: true
                enabled: !snapshotManager.scriptRunning && !snapshotManager.busy && scriptPathField.text.length > 0
                onClicked: snapshotManager.runCustomizationScript(scriptPathField.text, backupCheck.checked)
            }

            QQC2.Button {
                text: i18n("Detener")
                icon.name: "process-stop"
                enabled: snapshotManager.scriptRunning
                onClicked: snapshotManager.stopCustomizationScript()
            }

            Item { Layout.fillWidth: true }

            QQC2.Button {
                text: i18n("Recargar Plasma")
                icon.name: "view-refresh"
                enabled: !snapshotManager.scriptRunning && !snapshotManager.busy
                onClicked: snapshotManager.reloadPlasma()
            }
        }

        QQC2.ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true

            QQC2.TextArea {
                id: logArea
                readOnly: true
                text: snapshotManager.scriptOutput
                font.family: "monospace"
                wrapMode: TextEdit.Wrap
                placeholderText: i18n("La salida del script aparecerá aquí…")
                onTextChanged: cursorPosition = length
            }
        }
    }
}
