import QtQuick 2.15
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Effects
import Demesh.UI
import com.demesh.themes
import com.demesh.core
Rectangle{
    id:root
    property var listModel
    color: Theme.background
    //despues en el orignial se puede cambiar root.listModel por el Manager Original
    //esto ya que el Manager es Singleton en C++ asi que esta en todos lados, no es necesario inyectarlo
    radius:5
    border{
        width: 1
        color:Qt.darker(Theme.grayIcons)
    }
    Column{
        id:column
        property int distance: 10
        clip:true
        anchors{
            top:parent.top
            right: parent.right
            left: parent.left
            topMargin: distance
            rightMargin: distance
            leftMargin: distance
        }
        Text{
            id:title
            width: parent.width
            height:35
            text:"Element Properties"
            color:Theme.white
            font{
                family: Theme.font
                weight: Theme.fontWeight
                pixelSize: Theme.fontPixelSizeTitles
            }

            verticalAlignment: Text.AlignVCenter

        }
        Item{
            id:subTitle
            width: parent.width
            height:25
            visible:SelectionManager.selectedIndex >= 0
            Button{
                id:icon2
                enabled: false
                width: parent.height
                anchors.verticalCenter: parent.verticalCenter
                display: AbstractButton.IconOnly
                icon{
                    source:"qrc:/Demesh/UI/assets/cube.svg"
                    color:Theme.highlighted
                }
                background:null
            }
            Text{
                id:objectName
                anchors{
                    left:icon2.right
                    leftMargin: -2
                    verticalCenter: parent.verticalCenter
                    verticalCenterOffset: 1
                    //el texto queda un poquito arriba y me saca de onda
                }
                text:{
                    if(SelectionManager.selectedIndex >= 0){
                        return ModelManager.get(SelectionManager.selectedIndex).name
                    }
                    else return "Null"
                }

                color:Theme.white
                font{
                    family: Theme.font
                    pixelSize:Theme.fontPixelSizeButtons
                }
            }
        }

        TabBar {
            id: bar
            width: parent.width
            clip: true
            visible:SelectionManager.selectedIndex >= 0
            background:Rectangle{
                color:Theme.buttonOff
                border{
                    width: 1
                    color:Theme.grayIcons
                }
                radius: 5
            }
            GTabButton{
                id:transformButton
                height: 22
                sourceIcon: "qrc:/Demesh/UI/assets/transform.svg"
                tooltipText: "Transform the selected object"
            }
            GTabButton{
                id:exportButton
                height: 22
                sourceIcon: "qrc:/Demesh/UI/assets/export.svg"
                tooltipText: "Export the selected object"

            }

            /*
            TabButton {
                id:exportButtonSection
                height: 22
                icon{
                    source:"qrc:/DemeshUI/assets/export.svg"
                    color:{
                        if(exportButtonSection.checked || exportButtonSection.hovered){
                            return Theme.highlighted;
                        }
                        else{
                            return Theme.white
                        }
                    }
                }
                background:null
            }*/
        }
    }

    StackLayout {
        visible: SelectionManager.selectedIndex>=0 ? true : false
        anchors{
            top:column.bottom
            bottom: parent.bottom
            right: parent.right
            left: parent.left
            topMargin: column.distance+10
            rightMargin: column.distance
            leftMargin: column.distance
            bottomMargin: column.distance
        }
        currentIndex: bar.currentIndex


        SectionTransform{
            Layout.fillWidth: true
            Layout.fillHeight: true

        }
        SectionExport{
            Layout.fillWidth: true
            Layout.fillHeight: true
        }
        //Binding
    }

}
