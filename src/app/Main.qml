import QtQuick
import QtQuick.Controls

ApplicationWindow {
    visible: true

    StackView {
        id: stackView
        anchors.fill: parent
        initialItem: RoutesPage{}
    }

    onClosing: (close) => {
        if (stackView.depth > 1) {
            close.accepted = false
            stackView.pop()
        }
    }
    
    
}
