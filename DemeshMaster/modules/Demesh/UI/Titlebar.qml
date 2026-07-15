import QtQuick
import QtQuick.Controls.Basic
import com.demesh.themes
import QtQuick.Effects
Rectangle{
    id:root
    color:Theme.buttonOff
    height: 30
    topLeftRadius:10
    topRightRadius: 10

    property string title:"El libro troll"
    property alias maximizedChecked:maximizeButton.checked
    property Window mainWindow
    // Drag handler so you can still move the window around
    TapHandler {
    id:titlebarMove
        onPressedChanged: {
            if (pressed) {
                mainWindow.startSystemMove();
            }
        }
    }

    // Window Icon
    Button{
        id:icon3
        enabled: false
        height: 30
        width: 30
        anchors{
            verticalCenter: parent.verticalCenter
            left: parent.left
            leftMargin: 4
        }
        display: AbstractButton.IconOnly
        icon{
            source:"qrc:/Demesh/UI/assets/logopt1.svg"
            color:Theme.white

        }
        background:null
    }
    Button{
        id:iconHighlighted
        enabled: false
        height: 30
        width: 30
        anchors{
            verticalCenter: parent.verticalCenter
            left: parent.left
            leftMargin: 4
        }
        display: AbstractButton.IconOnly
        icon{
            source:"qrc:/Demesh/UI/assets/logopt2.svg"
            color:iconHighlighted.hovered ? Qt.lighter(Theme.highlighted) : Theme.white
        }
        background:null
        Behavior on icon.color {
                ColorAnimation { duration: 1000 }
            }
    }
    MultiEffect {
        visible:true
        opacity:iconHighlighted.hovered? 1:0
        source: iconHighlighted
        anchors.fill: iconHighlighted
        colorization: 1
        colorizationColor: Theme.highlighted
        brightness: 5
        saturation: 0.2
        blurEnabled: true
        blurMax: 64
        blur: 1.0
        Behavior on opacity {
            NumberAnimation { duration: 1000 }
        }
    }
    // Window Title
    Text {
        height: parent.height
        text: root.title
        verticalAlignment: Text.AlignVCenter
        color: Theme.white
        anchors{
            left: icon3.right
            verticalCenter: parent.verticalCenter
        }
        font{
            family: Theme.font
            pixelSize:{
                return Theme.fontPixelSizeButtons
            }

            weight: Theme.fontWeight
            capitalization: Font.AllUppercase
        }
        Component.onCompleted: font.pixelSize=Theme.fontPixelSizeButtons

    }

    // 3. Window Controls (Minimize, Maximize, Close)
    Row {
        clip:true
        anchors.right: parent.right
        height: parent.height

        // Minimize Button
        Button {
            width: 45
            height: parent.height
            text: "—"
            onClicked: mainWindow.showMinimized()
            background: Rectangle {
                color: parent.hovered ? Qt.darker(Theme.grayIcons) : "transparent"
            }
            contentItem: Text {
                text: parent.text
                color: Theme.white
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        // Maximize / Restore Button
        Button {
            id:maximizeButton
            width: 45
            height: parent.height
            // Check if the window is currently maximized
            text: mainWindow.visibility===Window.FullScreen ? "▢": "❑"
            checkable: true
            Binding on checked { value: mainWindow.visibility === Window.FullScreen }
            background: Rectangle {
                color: parent.hovered ? Qt.darker(Theme.grayIcons) : "transparent"
            }
            contentItem: Text {
                text: parent.text
                color: "white"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }

        // Close Button
        Button {
            width: 45
            height: parent.height
            text: "✕"
            onClicked: mainWindow.close()

            background: Rectangle {
                topRightRadius: 10
                color: parent.hovered ? Qt.darker(Theme.grayIcons) : "transparent" // Classic Windows close red
            }
            contentItem: Text {
                text: parent.text
                color: "white"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
        }
    }
}
