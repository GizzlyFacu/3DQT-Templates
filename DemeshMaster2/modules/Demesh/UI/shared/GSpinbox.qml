//en qml main se le asigna el sus ses sis
import QtQuick
import QtQuick.Controls
import com.demesh.themes
Item{
    id:root
    property alias value: spinBox.value
    signal onValueChanged()
    signal valueModified()
    SpinBox {
        id: spinBox
        anchors.fill: parent
        visible: true
        from: -1000000
        to: 1000000
        stepSize: 1
        editable: true
        down.indicator: Rectangle{
            height: root.height
            width: root.width/4
            opacity: spinBox.down.hovered? 0.1:0
            color: Theme.grayIcons
        }
        up.indicator: Rectangle{
            x:root.width-(root.width/4)
            height: root.height
            width: root.width/4
            opacity: spinBox.up.hovered? 0.1:0
            color: Theme.grayIcons

        }
        background: Rectangle{
            color:"transparent"
        }
        font{
            family: Theme.font
            weight: Theme.fontWeight
            pixelSize: Theme.fontPixelSizeButtons
        }

        onValueChanged: root.onValueChanged()
        onValueModified: root.valueModified()
        Keys.onReturnPressed: {
            focus=false
        }
        Keys.onEscapePressed: {
            focus=false
        }
    }
}

// A custom control that behaves like Blender's numeric input fields.