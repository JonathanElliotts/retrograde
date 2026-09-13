#include "hud.h"
#include "cl_util.h"
#include "vgui_TeamFortressViewport.h"


CFirstMenu::CFirstMenu(int iTrans, int iRemoveMe, int x, int y, int wide, int tall) : CMenuPanel(iTrans, iRemoveMe, x, y, wide, tall)
{
    CSchemeManager* pSchemes = gViewPort->GetSchemeManager();
    SchemeHandle_t hTitleScheme = pSchemes->getSchemeHandle("Title Font");

    int r, g, b, a;

    m_pPanel = new CTransparentPanel(200, XRES(80), YRES(80), XRES(480), YRES(329));
    m_pPanel->setParent(this);
    m_pPanel->setBorder(new LineBorder(Color(255 * 0.7, 170 * 0.7, 0, 0)));

    m_pCancelButton = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("Cancel"),
        XRES(50), YRES(279), XRES(378), YRES(42));
    m_pCancelButton->setContentAlignment(vgui::Label::a_center);
    m_pCancelButton->setParent(m_pPanel);
    m_pCancelButton->addActionSignal(new CMenuHandler_TextWindow(HIDE_TEXTWINDOW));

    m_pTitle = new Label("", XRES(1), YRES(1), XRES(478), YRES(58));
    m_pTitle->setParent(m_pPanel);
    m_pTitle->setFont(pSchemes->getFont(hTitleScheme));
    pSchemes->getFgColor(hTitleScheme, r, g, b, a);
    m_pTitle->setFgColor(r, g, b, a);
    pSchemes->getBgColor(hTitleScheme, r, g, b, a);
    m_pTitle->setBgColor(r, g, b, a);
    m_pTitle->setContentAlignment(vgui::Label::a_center);
    m_pTitle->setText("Your First Menu");

    m_pSpeak = new CommandButton("Say something", XRES(1), YRES(61), XRES(478), YRES(58));
    m_pSpeak->setContentAlignment(vgui::Label::a_center);
    m_pSpeak->setParent(m_pPanel);
    m_pSpeak->setBoundKey('s');
    m_pSpeak->addActionSignal(new CMenuHandler_StringCommand("test_say"));

    // Start - VGUI Tutorial 2
    m_pText = new Label("", XRES(1), YRES(181), XRES(478), YRES(58));
    m_pText->setParent(m_pPanel);
    m_pText->setFont(pSchemes->getFont(hTitleScheme));
    pSchemes->getFgColor(hTitleScheme, r, g, b, a);
    m_pText->setFgColor(r, g, b, a);
    pSchemes->getBgColor(hTitleScheme, r, g, b, a);
    m_pText->setBgColor(r, g, b, a);
    m_pText->setContentAlignment(vgui::Label::a_center);
    m_pText->setText("BOO! Scared you?");
    m_pText->setVisible(false);

    m_pShowButton = new CommandButton("Show text", XRES(1), YRES(121), XRES(230), YRES(58));
    m_pShowButton->setContentAlignment(vgui::Label::a_center);
    m_pShowButton->setParent(m_pPanel);
    m_pShowButton->addInputSignal(new CHandler_MenuButtonOver(this, 1));

    m_pHideButton = new CommandButton("Hide text", XRES(239), YRES(121), XRES(230), YRES(58));
    m_pHideButton->setContentAlignment(vgui::Label::a_center);
    m_pHideButton->setParent(m_pPanel);
    m_pHideButton->addInputSignal(new CHandler_MenuButtonOver(this, 0));
    // End - VGUI Tutorial 2
}

void CFirstMenu::SetActiveInfo(int iShowText)
{
    if (iShowText == 0)
    {
        m_pText->setVisible(false);
    }
    else
    {
        m_pText->setVisible(true);
    }
}