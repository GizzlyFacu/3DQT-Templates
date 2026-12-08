import QtQuick 2.15
import QtQuick.Controls.Basic
import QtQuick.Dialogs
import QtCore
import Demesh.UI
import com.demesh.themes
import com.demesh.io
import com.demesh.core
import com.demesh.editors
Column{
    id:root
    spacing:5
    Button{
        id:exportButton
        text:"Export"
        width: parent.width
        onClicked:fileDialog.open()
        background: Rectangle{
            color:exportButton.pressed ? Qt.darker(Theme.grayIcons): "transparent"
            radius: 5
            border{
                width: 1
                color:exportButton.hovered?Theme.highlighted :Theme.grayIcons
            }
        }
        FileDialog{
            property url documentFolder:StandardPaths.writableLocation(StandardPaths.DocumentsLocation)
            id: fileDialog
            fileMode: FileDialog.SaveFile
            nameFilters: ["OBJ Files (*.obj)","All Files (*)"]
            currentFolder: documentFolder
            defaultSuffix: "obj"
            onAccepted: {
                if(SelectionManager.selectedIndex >=0){
                    EditorController.onExportObjectSimpleRequested(selectedFile);
                }
            }
        }
    }
    Button{
        id:exportButton2
        text:"Export Multi"
        width: parent.width
        onClicked:fileDialog2.open()
        background: Rectangle{
            color:exportButton2.pressed ? Qt.darker(Theme.grayIcons): "transparent"
            radius: 5
            border{
                width: 1
                color:exportButton2.hovered?Theme.highlighted :Theme.grayIcons
            }
        }
        FileDialog{
            property url documentFolder:StandardPaths.writableLocation(StandardPaths.DocumentsLocation)
            id: fileDialog2
            fileMode: FileDialog.SaveFile
            nameFilters: ["OBJ Files (*.obj)","All Files (*)"]
            currentFolder: documentFolder
            defaultSuffix: "obj"
            onAccepted: {
                if(SelectionManager.selectedIndex >=0){
                    EditorController.onExportObjectMultiRequested(selectedFile);
                }
            }
        }
    }
}
