import QtQuick
import QtQuick.Controls

Item {
    visible: true
    id: root

    TextField {
        id: find_field
        text: AppModel.filter_text

        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right

        onTextChanged: {
            AppModel.filter_text = find_field.text
        }
    }

    BusyIndicator {
        visible: AppModel.is_loading

        anchors.centerIn: parent
        width: 64
        height: 64
    }

    ListView {
        id: list_view
        model: AppModel.routes_proxy
        clip: true

        anchors.top: find_field.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom

        delegate: Rectangle{
            Text {
                text: name
                anchors.centerIn: parent
                font.pixelSize: 30
            }
            height: 100
            width: ListView.view.width

            MouseArea {
                anchors.fill: parent
                onClicked: {
                    root.StackView.view.push(Qt.resolvedUrl("StopsPage.qml"), {routeName: name})
                }
            }
        }
    }

    Component.onCompleted: {
        AppModel.load_routes()
    }
}
