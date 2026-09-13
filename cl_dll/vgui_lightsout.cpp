#include "hud.h"
#include "cl_util.h"
#include "vgui_TeamFortressViewport.h"


CLightsOutMenu::CLightsOutMenu(int iTrans, int iRemoveMe, int x, int y, int wide, int tall) : CMenuPanel(iTrans, iRemoveMe, x, y, wide, tall)
{
    CSchemeManager* pSchemes = gViewPort->GetSchemeManager();
    SchemeHandle_t hTitleScheme = pSchemes->getSchemeHandle("Title Font");

    int r, g, b, a;
    // End - VGUI Tutorial 2

    m_pPanel = new CTransparentPanel(200, XRES(200), YRES(75), XRES(240), YRES(330));
    m_pPanel->setParent(this);
    m_pPanel->setBorder(new LineBorder(Color(255 * 0.7, 170 * 0.7, 0, 0)));

    m_pCancelButton = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("Cancel"),
        XRES(10), YRES(280), XRES(220), YRES(40));
    m_pCancelButton->setContentAlignment(vgui::Label::a_center);
    m_pCancelButton->setParent(m_pPanel);
    m_pCancelButton->addActionSignal(new CMenuHandler_TextWindow(HIDE_TEXTWINDOW));

    /*
    	CommandButton* m_pNumberButton0;
	    CommandButton* m_pNumberButton1;
	    CommandButton* m_pNumberButton2;
	    CommandButton* m_pNumberButton3;
	    CommandButton* m_pNumberButton4;
	    CommandButton* m_pNumberButton5;
	    CommandButton* m_pNumberButton6;
	    CommandButton* m_pNumberButton7;
	    CommandButton* m_pNumberButton8;
	    CommandButton* m_pNumberButton9;
    */

    m_pNumberButton1 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("1      "),
        XRES(10), YRES(10), XRES(53), YRES(53));
    m_pNumberButton1->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton1->setParent(m_pPanel);

    m_pNumberButton2 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("2      "),
        XRES(93), YRES(10), XRES(53), YRES(53));
    m_pNumberButton2->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton2->setParent(m_pPanel);

    m_pNumberButton3 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("3      "),
        XRES(176), YRES(10), XRES(53), YRES(53));
    m_pNumberButton3->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton3->setParent(m_pPanel);

    //--

    m_pNumberButton4 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("4      "),
        XRES(10), YRES(93), XRES(53), YRES(53));
    m_pNumberButton4->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton4->setParent(m_pPanel);

    m_pNumberButton5 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("5      "),
        XRES(93), YRES(93), XRES(53), YRES(53));
    m_pNumberButton5->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton5->setParent(m_pPanel);

    m_pNumberButton6 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("6      "),
        XRES(176), YRES(93), XRES(53), YRES(53));
    m_pNumberButton6->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton6->setParent(m_pPanel);

    //--

    m_pNumberButton7 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("7      "),
        XRES(10), YRES(176), XRES(53), YRES(53));
    m_pNumberButton7->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton7->setParent(m_pPanel);

    m_pNumberButton8 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("8      "),
        XRES(93), YRES(176), XRES(53), YRES(53));
    m_pNumberButton8->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton8->setParent(m_pPanel);

    m_pNumberButton9 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("9      "),
        XRES(176), YRES(176), XRES(53), YRES(53));
    m_pNumberButton9->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton9->setParent(m_pPanel);

    
    // Start - VGUI Tutorial 2
    /*
    m_pTitle = new Label("", XRES(1), YRES(1), XRES(478), YRES(58));
    m_pTitle->setParent(m_pPanel);
    m_pTitle->setFont(pSchemes->getFont(hTitleScheme));
    pSchemes->getFgColor(hTitleScheme, r, g, b, a);
    m_pTitle->setFgColor(r, g, b, a);
    pSchemes->getBgColor(hTitleScheme, r, g, b, a);
    m_pTitle->setBgColor(r, g, b, a);
    m_pTitle->setContentAlignment(vgui::Label::a_center);
    m_pTitle->setText("Your First Menu");
    */
}