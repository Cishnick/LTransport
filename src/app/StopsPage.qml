import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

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

    TabBar {
        id: tab_bar
        anchors.top: toolbar.bottom
        anchors.left: parent.left
        anchors.right: parent.right

        TabButton {
            text: "Направление A"
        }

        TabButton {
            text: "Направление B"
        }
    }

    StackLayout {
        id: stack
        currentIndex: tab_bar.currentIndex

        anchors.top: tab_bar.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom

        ListView {
            model: AppModel.stops_model_a
            clip: true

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

        ListView {
            model: AppModel.stops_model_b
            clip: true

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
    }


    Component.onCompleted: {
        AppModel.load_stops(routeName)
    }

    Component.onDestruction: {
        AppModel.return_context();
    }
}
