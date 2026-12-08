import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import com.demesh.themes
import com.demesh.editors
import Demesh.UI
Window {
    id:mainWindow
    width: 874
    height: 546
    visible: true
    title: qsTr("Engravator")
    color: "transparent"
    flags: Qt.Window | Qt.FramelessWindowHint
    visibility:titlebar.maximizedChecked? Window.FullScreen : Window.Windowed
    onHeightChanged: console.log(height)
    onWidthChanged: console.log(width)
    // 3. Atajo para Rehacer (Ctrl + Y / Ctrl + Shift + Z)
    Shortcut {
        sequences: [StandardKey.Redo]
        enabled: true
        onActivated: {
            console.log("[QML] Solicitando Redo...");
            EditorController.redo()
        }
    }
    Shortcut {
        sequences: [StandardKey.Undo]
        // El atajo solo se activa si el backend dice que hay algo que deshacer
        enabled: true
        onActivated: {
            console.log("[QML] Solicitando Undo...");
            EditorController.undo()
        }
    }

    MouseArea {
        id:windowResizer
        width: 12
        height: 12
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        cursorShape: Qt.SizeFDiagCursor // Changes mouse cursor to ⤡

        onPressed: {
            // You can combine flags using the bitwise OR operator (|)
            mainWindow.startSystemResize(Qt.RightEdge | Qt.BottomEdge)
        }
    }
    ColumnLayout{
        id:windowContent
        height:mainWindow.height
        width: mainWindow.width
        spacing: 0
        Titlebar{
            id:titlebar
            Layout.fillWidth: true
            Layout.minimumHeight: 30
            Layout.maximumHeight: 30
            mainWindow: mainWindow
            title: mainWindow.title
        }
        Rectangle{
            id:backgroundApp
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: Theme.buttonOff
            SplitView{
                id:mainSplitview
                anchors.fill: parent
                orientation: Qt.Horizontal
                handle: Rectangle {
                    id: handleDelegate
                    implicitWidth: 4
                    implicitHeight: 4
                    color: SplitHandle.pressed ? Theme.grayIcons : "transparent"
                }
                Viewport{
                    id:viewport
                    SplitView.minimumWidth: 50
                    SplitView.preferredWidth: 400
                    SplitView.fillWidth: true
                }

                SplitView{
                    id:toolsSplitview
                    SplitView.minimumWidth: 150
                    SplitView.preferredWidth: 210
                    SplitView.fillWidth: false
                    orientation: Qt.Vertical
                    handle: Rectangle {
                        id: handleDelegate2
                        implicitWidth: 4
                        implicitHeight: 4
                        color: SplitHandle.pressed ? Theme.grayIcons : "transparent"
                    }

                    SceneHierarchy{
                        id:sceneHierarchy
                        SplitView.minimumHeight: 50
                        SplitView.preferredHeight: 153
                    }

                    PanelProperties{
                        id:panelProperties
                        SplitView.minimumHeight: 50
                        SplitView.preferredHeight: 320
                    }
                }
            }
        }
    }

}
