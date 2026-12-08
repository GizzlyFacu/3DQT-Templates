import QtQuick
import Demesh.UI
import QtQuick.Controls.Basic
import QtQuick3D
import QtQuick3D.Helpers
import com.demesh.core
Window {
    width: 640
    height: 480
    visible: true
    title: qsTr("Hello World")
    SplitView{
        id:mainSplitview
        anchors.fill: parent
        orientation: Qt.Horizontal
        View3D {
            SplitView.minimumWidth: 50
            SplitView.preferredWidth: 400
            environment: SceneEnvironment {
                antialiasingMode: SceneEnvironment.MSAA
                tonemapMode: SceneEnvironment.TonemapModeFilmic
                backgroundMode: SceneEnvironment.Color
                clearColor: "#D9D8D7"
                InfiniteGrid {
                    gridInterval: 100
                }

            }
            Node {
                id: originNode
                eulerRotation.x: -25
                PerspectiveCamera {
                    id: cameraNode
                    z: 300
                }
                DirectionalLight {
                }
            }

            ListModel{
                id:pene
                ListElement{
                    color:"red"
                    source:"#Sphere"
                    y:0
                }
                ListElement{
                    color:"blue"
                    source:"#Cube"
                    y:100
                }
                ListElement{
                    color:"yellow"
                    source:"#Cylinder"
                    y:200
                }
            }

            Repeater3D{
                delegate: hitIndicator
                model: ModelManager.managerUI//pene
            }
            Component {
                id: hitIndicator
                Model {
                    id: root
                    geometry: model.geometry
                    position: model.position
                    scale: Qt.vector3d(100,100,100)
                    materials:PrincipledMaterial {
                        baseColor: "blue"
                    }
                }
            }
            /*
        Model{
            id:mode
            source: "#Cube"
            materials: PrincipledMaterial{baseColor: "blue"}
        }
*/
            OrbitCameraController {
                origin: originNode
                camera: cameraNode
            }
            OriginGizmo {
                targetNode: cameraNode
                anchors.top: parent.top
                anchors.right: parent.right
                width: 100
                height: 100
            }
        }
        SplitView{
            id:toolsSplitview
            SplitView.minimumWidth: 50
            SplitView.preferredWidth: 200
            orientation: Qt.Vertical
            /*
            Rectangle{
                SplitView.minimumHeight: 50
                SplitView.preferredHeight: 160
                color: "red"
            }*/

            ListView{
                id:sceneManager
                SplitView.minimumHeight: 50
                SplitView.preferredHeight: 160
                model: ModelManager.managerUI
                delegate:SceneManagerDelegate{}
            }

            Rectangle{
                SplitView.minimumHeight: 50
                SplitView.preferredHeight: 320
                color: "white"
            }
        }


    }

    Button{
        id:but
        height: 100
        width: 200
        text:"tocame todo"
        onClicked:ModelManager.cambiarATri()
    }
    Slider {
        id:slider2
        height: 10
        width: 200
        anchors.top:but.bottom
        anchors.left: but.left

        from: 1
        value: 25
        to: 100
        onValueChanged: {
            console.log(ModelManager.get(0).position);
            ModelManager.managerUI.updatePosition(0,
                                                  Qt.vector3d(0,value,0));
        }
    }

}
