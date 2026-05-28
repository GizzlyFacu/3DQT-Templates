import QtQuick
import QtQuick.Controls.Basic
import QtQuick3D
import QtQuick3D.Helpers
import com.facu
Window {
    width: 640
    height: 480
    visible: true
    title: qsTr("Hello World")
    View3D {
        anchors.fill: parent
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
        Model {
            id: modelGeometry
            x:0
            y:10
            pickable: true
            scale: Qt.vector3d(100, 100, 100)
            geometry: MeshQT
            materials: [
                PrincipledMaterial {
                    opacity: 1
                    baseColor: "blue"
                }
            ]
        }

        OrbitCameraController {
            acceptedButtons: Qt.MiddleButton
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
}
