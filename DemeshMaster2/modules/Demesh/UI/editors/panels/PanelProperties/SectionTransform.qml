import QtQuick 2.15
import Demesh.UI
import QtQuick.Controls.Basic
import QtQuick.Layouts
import com.demesh.themes
import com.demesh.core

ScrollView{
    id:root
    onWidthChanged: column.width=root.width
    Column{
        id:column
        BMenuTransform{
            width: parent.width
        }
        Item{
            id:separator
            width: parent.width
            height: 8
            Rectangle{
                width: parent.width
                height: 1
                anchors.top: parent.top
                color:Qt.darker(Theme.grayIcons)
            }
        }
    }
}

