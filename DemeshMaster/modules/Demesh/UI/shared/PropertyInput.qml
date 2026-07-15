import QtQuick 2.15
import Demesh.UI
import QtQuick.Controls.Basic
import com.demesh.themes
Rectangle{
    id:root
    //los heighs y width estan puestos afuera
    property alias text: textId.text
    property alias spinbox:spinBox
    color:"transparent"
    /*
    border{
        color:Theme.grayIcons
        width: 1
    }*/
    radius:2
    Text{
        id:textId
        height: parent.height
        width: 18
        anchors{
            left: parent.left
        }

        color:Theme.highlighted
        text:"X"
        font{
            family: Theme.font
            weight: Theme.fontWeight
            pixelSize: Theme.fontPixelSizeButtons
        }

        verticalAlignment: Text.AlignVCenter
        horizontalAlignment: Text.AlignHCenter
    }
    GSpinbox{
        id:spinBox
        anchors{
            left: textId.right
            right:icons.left
        }

        height: parent.height
    }
    Button{
        id:icons
        enabled: false
        anchors.right: parent.right
        width: parent.height
        height: parent.height
        anchors.verticalCenter: parent.verticalCenter
        display: AbstractButton.IconOnly
        icon{
            source:"qrc:/Demesh/UI/assets/plus.svg"//"qrc:/Demesh.UI/assets/two_arrows.svg"
            color:icons.hovered ? Theme.highlighted : Theme.white
            height: parent.height
            width: parent.width
        }
        background: Rectangle{
            color:"transparent"
        }
    }
}
