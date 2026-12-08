//burguer menu only for Transform: Rotation,Scale and Location
import QtQuick 2.15
import Demesh.UI
import QtQuick.Controls.Basic
import QtQuick.Layouts
import com.demesh.themes
import com.demesh.core
Item {
    id:root
    implicitHeight: itemss.implicitHeight
    implicitWidth: 214

    // Header (The clickable button)
    Column{
        id:itemss
        anchors.left: parent.left
        anchors.right: parent.right
        spacing: 5

        // Header (The clickable button)
        Button {
            id: header
            property bool expanded: false
            height: 20
            width: parent.width
            text: " Transform"
            contentItem: Text {
                id:itemTexto
                height:parent.height
                text: parent.text
                color:header.hovered? Theme.highlighted : Theme.white
                verticalAlignment: Text.AlignBottom
                font{
                    pixelSize:Theme.fontPixelSizeSubTitles//esta poronga siempre se cambia a 0 nose xq ptm
                    family: Theme.font
                    weight: Theme.fontWeight
                }
                Component.onCompleted: itemTexto.font.pixelSize=Theme.fontPixelSizeSubTitles
            }
            background: Rectangle{
                anchors.fill: parent
                color:"transparent"
            }
            // Optional: Add a rotating arrow indicator
            onClicked: expanded = !expanded
            indicator: Text {
                text: "▶"
                color:header.hovered? Theme.highlighted : Theme.white
                x:0
                y:-3
                verticalAlignment: Text.AlignBottom
                rotation: header.expanded ? 90 : 0
                Behavior on rotation { NumberAnimation { duration: 150 } }
            }
        }

        // Accordion Section
        Rectangle {
            id: expandibleArea
            width: parent.width
            color: "transparent"
            clip: true
            implicitHeight: innerContent.implicitHeight+5
            // Dynamic height based on expansion state
            height: header.expanded ? implicitHeight : 0
            Behavior on height {
                NumberAnimation { duration: 200; easing.type: Easing.InOutQuad }
            }

            ColumnLayout {
                id: innerContent
                width: parent.width
                spacing: 5
                TriPropertyInputs{
                    //2026 14 de nov
                    //modifique TriPropertyInputs y ahora se modifican los valores
                    //utilizando onValueModified: en vez de onValueChanged:
                    id:location
                    Layout.fillWidth: true
                    text:"Location"
                    property1{
                        spinbox.value:{
                            if(SelectionManager.selectedIndex >= 0){
                                return ModelManager.get(SelectionManager.selectedIndex).position.x
                            }
                            return -1;
                        }
                        spinbox.onValueChanged: {
                            if(SelectionManager.selectedIndex >= 0){
                                ModelManager.managerUI.updatePosition(
                                            SelectionManager.selectedIndex,
                                            "x",
                                            location.property1.spinbox.value
                                );
                            }
                        }
                    }
                    property2{
                        spinbox.value:{
                            if(SelectionManager.selectedIndex >= 0){
                                return ModelManager.get(SelectionManager.selectedIndex).position.y
                            }
                            return -1;
                        }
                        spinbox.onValueChanged: {
                            if(SelectionManager.selectedIndex >= 0){
                                ModelManager.managerUI.updatePosition(
                                            SelectionManager.selectedIndex,
                                            "y",
                                            location.property2.spinbox.value
                                );
                            }
                        }
                    }
                    property3{
                        spinbox.value:{
                            if(SelectionManager.selectedIndex >= 0){
                                return ModelManager.get(SelectionManager.selectedIndex).position.z
                            }
                            return -1;
                        }
                        spinbox.onValueChanged: {
                            if(SelectionManager.selectedIndex >= 0){
                                ModelManager.managerUI.updatePosition(
                                            SelectionManager.selectedIndex,
                                            "z",
                                            location.property3.spinbox.value
                                );
                            }
                        }
                    }
                }
            }
        }
    }
}