import QtQuick 2.15
import QtQuick.Controls.Basic
import QtQuick.Effects
import Demesh.UI
import com.demesh.editors
import com.demesh.themes
import com.demesh.core

Rectangle{
    id:root
    signal rightClicked()
    property bool isSelected: SelectionManager.selectedIndex===model.index
    color:root.isSelected? Qt.lighter(Theme.background) : "transparent"
    clip:true
    border{
        color:{
            //root.isSelected? Theme.grayIcons : "transparent"
            if(root.isSelected || mouseArea.containsMouse)return Qt.darker(Theme.grayIcons);
            else{return "transparent";}

        }
        width: 1
    }
    radius: 5
    MouseArea{
        id:mouseArea

        anchors.fill: parent
        hoverEnabled: true
        onClicked: (mouse) => {
                       if (mouse.button === Qt.LeftButton) {
                           SelectionManager.selectedIndex = model.index;
                       }
                   }
        onPressed: (mouse) =>{
            if (mouse.button === Qt.RightButton){
                root.rightClicked();
                SelectionManager.selectedIndex = model.index;
            }
        }
        acceptedButtons: Qt.LeftButton | Qt.RightButton
    }
    Item{
        id:highlightedLine
        visible: isSelected
        height: parent.height
        width: 3
        clip:true
        Rectangle{
            id:lightRect
            height: root.height
            width: root.width
            color:Theme.highlighted
            radius:5
            z:-1
        }

    }
    Rectangle{
        id:lightRect2
        visible:false
        anchors.left: parent.left
        height: root.height
        width: 5
        color:Theme.highlighted
        radius:5
        z:-1
    }

    MultiEffect {
        id:highlightedLineGlow
        enabled: SelectionManager.selectedIndex === model.index
        opacity: SelectionManager.selectedIndex === model.index? 1:0
        visible:SelectionManager.selectedIndex === model.index
        source: lightRect2
        anchors.fill: lightRect2
        brightness: 1
        saturation: 0.2
        blurEnabled: true
        blurMax: 64
        blur: 1.0
        Behavior on opacity {
            NumberAnimation { duration: 1000 }
        }
    }

    Row{
        id:row
        height: parent.height
        spacing: -14
        Button{
            id:icon
            enabled: false
            width: parent.height*0.8
            height: parent.height*0.8
            anchors.verticalCenter: parent.verticalCenter
            display: AbstractButton.IconOnly
            icon{
                source:"qrc:/Demesh/UI/assets/arrow_play.svg"
                color:root.isSelected? Theme.highlighted : Theme.white
            }
            background:null
        }
        Button{
            id:icon2
            enabled: false
            width: parent.height*0.8
            height: parent.height*0.8
            anchors.verticalCenter: parent.verticalCenter
            display: AbstractButton.IconOnly
            icon{
                source:"qrc:/Demesh/UI/assets/cube.svg"
                color:root.isSelected? Theme.highlighted : Theme.white
            }
            background:null
            /*
            Rectangle{
                anchors.fill: parent
                color:"red"
            }*/
        }
    }
    Text{
        id:objectName
        anchors{
            left:row.right
            leftMargin: -2
            verticalCenter: parent.verticalCenter
            verticalCenterOffset: 1
            //el texto queda un poquito arriba y me saca de onda
        }
        text:ModelManager.get(model.index) ? ModelManager.get(model.index).name : ""
        color:mouseArea.containsMouse? Theme.highlighted:Theme.white
        font{
            family: Theme.font
            pixelSize:Theme.fontPixelSizeButtons
        }
    }
    Button{
        id:icon3
        enabled: false
        width: parent.height*0.8
        height: parent.height*0.8
        anchors{
            verticalCenter: parent.verticalCenter
            right: parent.right
        }
        display: AbstractButton.IconOnly
        icon{
            source:"qrc:/Demesh/UI/assets/eye.svg"
            color:Theme.white
        }
        background:null
    }

}
