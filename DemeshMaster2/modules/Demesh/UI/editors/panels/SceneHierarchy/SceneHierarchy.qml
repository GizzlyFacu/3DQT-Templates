import QtQuick 2.15
import QtQuick.Controls.Basic
import QtQuick.Dialogs
import QtCore
import com.demesh.io
import com.demesh.themes
import com.demesh.core
import com.demesh.editors
import Demesh.UI
Rectangle{
    id:root
    property int borderWidth:1
    color: Theme.background
    radius:5
    border{
        width: 1
        color:Qt.darker(Theme.grayIcons)
    }
    Column{
        id:column
        property int distance: 10
        spacing:10
        anchors{
            top:parent.top
            bottom: parent.bottom
            right: parent.right
            left: parent.left
            topMargin: distance
            bottomMargin: distance
            rightMargin: distance
            leftMargin: distance
        }
        Item{
            id:sceneHierarchyTitle
            width: parent.width
            height: 35
            Text{
                id:title
                anchors.verticalCenter: parent.verticalCenter
                height: parent.height
                text:"Scene Elements"
                color:Theme.white
                font{
                    family: Theme.font
                    weight: Theme.fontWeight
                    pixelSize: Theme.fontPixelSizeTitles
                }
                verticalAlignment: Text.AlignVCenter
            }

            Button{
                id:addButton
                anchors.right: parent.right
                width: parent.height*0.8
                height: parent.height*0.8
                anchors.verticalCenter: parent.verticalCenter
                display: AbstractButton.IconOnly
                icon{
                    source:"qrc:/Demesh/UI/assets/plus.svg"
                    color:addButton.hovered ? Theme.highlighted : Theme.white
                    height: parent.height
                    width: parent.width
                }
                background: Rectangle{
                    color:Theme.buttonOff
                    radius:5
                    border{
                        color:addButton.hovered ? Qt.lighter(Theme.grayIcons):Theme.grayIcons
                        width:root.borderWidth
                    }
                }
                onClicked: fileDialog.open()


            }
            FileDialog{
                property url documentFolder:StandardPaths.writableLocation(StandardPaths.DocumentsLocation)

                id: fileDialog
                fileMode: FileDialog.OpenFile
                nameFilters: ["OBJ Files (*.obj)"]
                currentFolder: documentFolder
                onAccepted: {
                    //AssetIO.importAsset(selectedFile);
                    EditorController.onAddObjectRequested(selectedFile);
                }
            }
        }

        ListView{
            id:listview
            height: parent.height-title.height
            width: parent.width
            spacing:2
            model: ModelManager.managerUI
            clip:true
            delegate: SceneObjectsDelegate{
                height: 35
                width:listview.width
                onRightClicked: {
                    contextMenu.popup();
                }
            }
        }
    }
    Menu {
        id: contextMenu
        font{
            family: Theme.font
            pixelSize: Theme.fontPixelSizeButtons
        }

        background: Rectangle {
            implicitWidth: 120
            implicitHeight: 40
            color:Qt.darker(Theme.background)
            border.color: Theme.grayIcons
            radius: 5
        }
        clip:true
        MenuItem {
            id:item1
            text: "Rename"

            background: Rectangle{
                color:item1.hovered ? Qt.lighter(Theme.background):"transparent"
                border.color: item1.hovered ? Theme.highlighted:"transparent"
                radius: 5
            }
            onTriggered: {
                console.log("Iniciando renombrado para el índice:", model.index);
                // Aquí activarías tu lógica de renombrado
            }
        }

        MenuItem {
            id:item2
            text: "Delete"

            background: Rectangle{
                color:item2.hovered ? Qt.lighter(Theme.background):"transparent"
                border.color: item2.hovered ? Theme.highlighted:"transparent"
                radius: 5
            }
            onTriggered: {
                EditorController.onDeleteObjectRequested()
            }
        }
    }
}
