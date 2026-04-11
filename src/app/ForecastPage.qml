import QtQuick
import QtQuick.Controls

Item {
    id: root
    required property string stopName

    ToolBar {
        id: toolbar
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right

        Row {
            anchors.fill: parent

            ToolButton {
                text: "<"
                onClicked: {
                    root.StackView.view.pop()
                }
            }

            Text {
                text: stopName
                font.pixelSize: 25
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }

    SpinBox {
        id: spinbox
        from: 1
        to: 30
        value: AppSettings.leadMinutes

        anchors.top: toolbar.bottom
        anchors.left: parent.left
        anchors.right: parent.right

        onValueModified: {
            AppSettings.leadMinutes = spinbox.value
        }
    }

    ListView {
        id: list_view
        model: AppModel.forecast_model
        clip: true

        anchors.top: spinbox.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom

        delegate: Rectangle{
            Text {
                text: name
                anchors.centerIn: parent
                font.pixelSize:18
            }
            height: 100
            width: ListView.view.width
        }
    }

    Component.onCompleted: {
        AppModel.load_forecasts(stopName)
    }

    Component.onDestruction: {
        AppModel.stop_forecast_polling()
        AppModel.return_context();
    }
}
