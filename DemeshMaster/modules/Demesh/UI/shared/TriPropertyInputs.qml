import QtQuick
import com.demesh.themes
import com.demesh.core
Item{
    id:root
    property alias property1:x
    property alias property2:y
    property alias property3:z
    property string text:"Default"
    height: transformPanel.height
    Text{
        id:globalLocation
        anchors{
            top:parent.top
            left:parent.left
        }
        width: 60
        text:root.text
        color:Theme.white
        font{
            family: Theme.font
            weight: Theme.fontWeight
            pixelSize: Theme.fontPixelSizeButtons
        }
        Component.onCompleted: globalLocation.font.pixelSize=Theme.fontPixelSizeButtons

    }
    Column{
        id:transformPanel
        visible: SelectionManager.selectedIndex < 0 ? false : true
        anchors{
            right: parent.right
            left: globalLocation.right
        }
        z:1
        spacing:0
        PropertyInput{
            id:x
            text:"X"
            height: 20
            width: parent.width
            anchors.horizontalCenter: parent.horizontalCenter
            spinbox.value:100
        }
        PropertyInput{
            id:y
            text:"Y"
            height: 20
            width: parent.width
            anchors.horizontalCenter: parent.horizontalCenter
            spinbox.value:150
        }
        PropertyInput{
            id:z
            text:"Z"
            height: 20
            width: parent.width
            anchors.horizontalCenter: parent.horizontalCenter
            spinbox.value:150
        }
    }
    Rectangle{
        id:background
        anchors{
            right: parent.right
            left: globalLocation.right
        }
        border{
            width: 1
            color:Theme.grayIcons
        }

        height: transformPanel.implicitHeight
        color:Qt.lighter(Theme.background)
        radius:5
        z:0
    }
}
