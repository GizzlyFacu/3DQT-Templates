import QtQuick 2.15
import QtQuick.Controls.Basic
import QtQuick.Dialogs
import QtCore
import Demesh.UI
import com.demesh.themes
import com.demesh.io
import com.demesh.core
Column{
    id:root
    Button{
        id:exportButton
        text:"Export"
        height: 100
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
                    AssetIO.exportAsset(selectedFile,
                                        SelectionManager.selectedIndex)
                }
            }
        }
    }
}
