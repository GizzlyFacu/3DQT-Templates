import QtQuick 2.15
import QtQuick3D
import QtQuick3D.Helpers
import Demesh.UI
import QtQuick.Controls.Basic
import com.demesh.themes
import com.demesh.core
import com.demesh.editors
Rectangle{
    id:root
    color:Theme.background
    radius: 5
    border{
        width: 1
        color:Qt.darker(Theme.grayIcons)
    }

    View3D {
        anchors.fill: parent
        environment: SceneEnvironment {
            antialiasingMode: SceneEnvironment.MSAA
            tonemapMode: SceneEnvironment.TonemapModeFilmic
            backgroundMode: SceneEnvironment.Color
            clearColor: Theme.background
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
                //scale: Qt.vector3d(100,100,100)
                materials:PrincipledMaterial {
                    baseColor: Theme.highlighted
                }
            }
        }

        OrbitCameraController {
            anchors.fill: parent
            acceptedButtons: Qt.MiddleButton
            origin: originNode
            camera: cameraNode
        }

        OriginGizmo {
            targetNode: cameraNode
            anchors.top: parent.top
            anchors.right: parent.right
            width: 70
            height: 70
        }
    }
}
