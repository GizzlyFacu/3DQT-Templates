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
