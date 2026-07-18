# AppTheme
### Details
*Hold the entire App Theme like:Color, Font and Font Sizes*

- Highly modeable, like using a time library for change the theme if we are in chrismas season or wathever, or just dark-light theme.
- this class is extremly messy: may be I will design a better class later, but right now we have this.
### Registered as:
```C++
//UI
AppTheme appTheme;
qmlRegisterSingletonInstance<AppTheme>("com.demesh.themes", 1, 0, "Theme", &appTheme);
```
??? note "Code .h"
    ```C++ title="apptheme.h"
    #ifndef APPTHEME_H
    #define APPTHEME_H
    
    #include <QObject>
    #include <QColor>
    #include <QFontDatabase>
    #include <QDebug>
    struct ThemeDefault
    {
        ThemeDefault(): background(19,24,29),
                        highlighted(244,172,19),
                        white(252,251,252),
                        grayIcons(90,91,95),
                        floatInputs(16,19,24),
                        buttonOff(17,20,25)
    
        {
            font="Poppins";
            fontWeight=600;//Poppins Semi-Bold
            fontPixelSizeTitles=12;
            fontPixelSizeSubTitles=10;
            fontPixelSizeButtons=8;
        }
        QColor background;
        QColor floatInputs;
        QColor highlighted;
        QColor buttonOff;
        QColor white;
        QColor grayIcons;
    
        QString font;
        int fontWeight;
        int fontPixelSizeTitles;
        int fontPixelSizeButtons;
        int fontPixelSizeSubTitles;
    };
    class AppTheme : public QObject
    {
        Q_OBJECT
        Q_PROPERTY(QColor floatInputs READ floatInputs NOTIFY floatInputsChanged FINAL)
        Q_PROPERTY(QColor grayIcons READ grayIcons NOTIFY grayIconsChanged FINAL)
        Q_PROPERTY(QColor background READ background NOTIFY backgroundChanged FINAL)
        Q_PROPERTY(QColor white READ white NOTIFY whiteChanged FINAL)
        Q_PROPERTY(QColor highlighted READ highlighted NOTIFY highlightedChanged FINAL)
        Q_PROPERTY(QColor buttonOff READ buttonOff NOTIFY buttonOffChanged FINAL)
        Q_PROPERTY(QString font READ font NOTIFY fontChanged FINAL)
        Q_PROPERTY(int fontWeight READ fontWeight NOTIFY fontWeightChanged FINAL)
        Q_PROPERTY(int fontPixelSizeTitles READ fontPixelSizeTitles NOTIFY fontPixelSizeTitlesChanged FINAL)
        Q_PROPERTY(int fontPixelSizeSubTitles READ fontPixelSizeSubTitles NOTIFY fontPixelSizeSubTitlesChanged FINAL)
        Q_PROPERTY(int fontPixelSizeButtons READ fontPixelSizeButtons NOTIFY fontPixelSizeButtonsChanged FINAL)
    public:
        explicit AppTheme(QObject *parent = nullptr);
    
        QColor floatInputs() const;
        QColor background() const;
    
        QString font() const;
    
        int fontWeight() const;
    
        int fontPixelSizeTitles() const;
    
        int fontPixelSizeButtons() const;
    
        QColor white() const;
    
        QColor grayIcons() const;
    
        QColor highlighted() const;
    
        QColor buttonOff() const;
    
        int fontPixelSizeSubTitles() const;
    
    signals:
        void floatInputsChanged();
        void backgroundChanged();
    
        void fontChanged();
    
        void fontWeightChanged();
    
        void fontPixelSizeTitlesChanged();
    
        void fontPixelSizeButtonsChanged();
    
        void whiteChanged();
    
        void grayIconsChanged();
    
        void highlightedChanged();
    
        void buttonOffChanged();
    
        void fontPixelSizeSubTitlesChanged();
    
    private:
        void loadFont(QString url){
            int fontId = QFontDatabase::addApplicationFont(url);
            if (fontId == -1) {
                qWarning() << "Failed to load Inter font!";
                return;
            }
            QStringList fontFamilies = QFontDatabase::applicationFontFamilies(fontId);
            if (!fontFamilies.isEmpty()) {
                QString fontFamily = fontFamilies.at(0);
                //qDebug()<<"[APPTHEME]NewFontLoaded: "<<fontFamily;
            }
        }
        QColor m_floatInputs;
        QColor m_background;
        QString m_font;
        int m_fontWeight;
        int m_fontPixelSizeTitles;
        int m_fontPixelSizeButtons;
        QColor m_white;
        QColor m_grayIcons;
        QColor m_highlighted;
        QColor m_buttonOff;
        int m_fontPixelSizeSubTitles;
    };
    
    #endif // APPTHEME_H
    ```
??? note "Code .cpp"
    ```C++ title="apptheme.cpp"
    #include "apptheme.h"
    
    AppTheme::AppTheme(QObject *parent)
        : QObject{parent}
    {
        ThemeDefault themeDefault;
        m_floatInputs=themeDefault.floatInputs;
        m_background=themeDefault.background;
        m_white=themeDefault.white;
        m_grayIcons=themeDefault.grayIcons;
        m_highlighted=themeDefault.highlighted;
        m_buttonOff=themeDefault.buttonOff;
        //DemeshBasic
        loadFont(":/Demesh/UI/assets/Poppins/Poppins-Regular.ttf");
        loadFont(":/Demesh/UI/assets/Poppins/Poppins-SemiBold.ttf");
    
        m_font=themeDefault.font;
        m_fontWeight=themeDefault.fontWeight;
        m_fontPixelSizeTitles=themeDefault.fontPixelSizeTitles;
        m_fontPixelSizeSubTitles=themeDefault.fontPixelSizeSubTitles;
        m_fontPixelSizeButtons=themeDefault.fontPixelSizeButtons;
    }
    
    QColor AppTheme::floatInputs() const
    {
        return m_floatInputs;
    }
    
    QColor AppTheme::background() const
    {
        return m_background;
    }
    
    QString AppTheme::font() const
    {
        return m_font;
    }
    
    int AppTheme::fontWeight() const
    {
        return m_fontWeight;
    }
    
    int AppTheme::fontPixelSizeTitles() const
    {
        return m_fontPixelSizeTitles;
    }
    
    int AppTheme::fontPixelSizeButtons() const
    {
        return m_fontPixelSizeButtons;
    }
    
    QColor AppTheme::white() const
    {
        return m_white;
    }
    
    QColor AppTheme::grayIcons() const
    {
        return m_grayIcons;
    }
    
    QColor AppTheme::highlighted() const
    {
        return m_highlighted;
    }
    
    QColor AppTheme::buttonOff() const
    {
        return m_buttonOff;
    }
    
    int AppTheme::fontPixelSizeSubTitles() const
    {
        return m_fontPixelSizeSubTitles;
    }    
    ```


### Usage:

??? note "Example of usage"
    ```js title="PanelProperties.qml"
    Rectangle{
        id:root
        color: Theme.background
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
    
    ```   