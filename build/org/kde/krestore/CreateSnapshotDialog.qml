import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

Kirigami.PromptDialog {
    id: dialog

    title: i18n("Crear Nuevo Snapshot")
    subtitle: i18n("Guarda tu configuración actual de Plasma y toma una captura de pantalla para la vista previa.")
    standardButtons: Kirigami.Dialog.Ok | Kirigami.Dialog.Cancel

    function openForCreate() {
        nameField.text = ""
        descField.text = ""
        screenshotCheck.checked = true
        themesCheck.checked = true
        iconsCheck.checked = false
        open()
        nameField.forceActiveFocus()
    }

    ColumnLayout {
        spacing: Kirigami.Units.smallSpacing

        QQC2.Label {
            text: i18n("Nombre del Snapshot:")
        }
        QQC2.TextField {
            id: nameField
            Layout.fillWidth: true
            placeholderText: i18n("Ej. Mi Plasma Original")
        }

        QQC2.Label {
            text: i18n("Descripción (opcional):")
        }
        QQC2.TextField {
            id: descField
            Layout.fillWidth: true
            placeholderText: i18n("Ej. Configuración estable antes de probar temas")
        }

        QQC2.CheckBox {
            id: screenshotCheck
            text: i18n("Capturar vista previa del escritorio automáticamente (Spectacle)")
            checked: true
        }

        QQC2.CheckBox {
            id: themesCheck
            text: i18n("Incluir temas, esquemas de color, Aurorae y fondos locales (~/.local/share)")
            checked: true
        }

        QQC2.CheckBox {
            id: iconsCheck
            text: i18n("Incluir paquetes de iconos locales (~/.local/share/icons) — puede ocupar más espacio")
            checked: false
        }
    }

    onAccepted: {
        snapshotManager.createSnapshot(nameField.text, descField.text, themesCheck.checked, iconsCheck.checked, screenshotCheck.checked)
    }
}
