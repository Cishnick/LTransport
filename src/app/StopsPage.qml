import QtQuick
import QtQuick.Controls

Item {
    id: root
    required property string routeName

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
                text: routeName
                font.pixelSize: 25
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }


    ListView {
        id: list_view
        model: AppModel.stops_model
        clip: true

        anchors.top: toolbar.bottom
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

            MouseArea {
                anchors.fill: parent
                onClicked: {
                    root.StackView.view.push(Qt.resolvedUrl("ForecastPage.qml"), {stopName: name})
                }
            }
        }
    }

    Component.onCompleted: {
        AppModel.load_stops(routeName)
    }

    Component.onDestruction: {
        AppModel.return_context();
    }
}
