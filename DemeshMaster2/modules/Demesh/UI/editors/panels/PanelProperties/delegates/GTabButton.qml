import QtQuick 2.15
import QtQuick.Controls.Basic
import QtQuick.Effects
import com.demesh.themes

TabButton {
    id:root
    property string sourceIcon:"qrc:/Demesh/UI/assets/transform.svg"
    property string tooltipText:"A TabButton for Tabbutting"

    icon{
        source:root.sourceIcon
        color:{
            if(root.checked || root.hovered){
                return Theme.highlighted;
            }
            else{
                return Theme.white
            }
        }
    }
    background:null

    MultiEffect {
        id:highlightedLineGlow
        opacity: 0
        source: root
        anchors.fill: root
        colorization: 1
        colorizationColor: Qt.lighter(Theme.highlighted)
        brightness: 2
        saturation: 0.2
        blurEnabled: true
        blurMax: 64
        blur: 1.0
        Behavior on opacity {
            NumberAnimation { duration: 1000 }
        }
        Component.onCompleted: {
                opacity = Qt.binding(function() {
                    return root.checked || root.pressed ? 0.8 : 0
                })
        }
    }
    ToolTip{
        id:tooltip
        parent: root
        visible: root.hovered
        delay: Application.styleHints.mousePressAndHoldInterval
        text: root.tooltipText
        background: Rectangle{
            color:Qt.darker(Theme.background)
            border.color: Theme.highlighted
            radius: 5
        }
        contentItem: Text {
            text: tooltip.text
            font{
                family: Theme.font
                pixelSize:Theme.fontPixelSizeButtons
            }
            color: Theme.white
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
    }
}
