#include "hud.h"
#include "cl_util.h"
#include "vgui_TeamFortressViewport.h"

#define BUTTON_SIZE 60

CKeypadMenu::CKeypadMenu(int iTrans, int iRemoveMe, int x, int y, int wide, int tall) : CMenuPanel(iTrans, iRemoveMe, x, y, wide, tall)
{
    m_enteredCode[0] = '\0';
    m_iCodeLength = 0;

    CSchemeManager* pSchemes = gViewPort->GetSchemeManager();

    m_pPanel = new CTransparentPanel(200, XRES(200), YRES(75), XRES(240), YRES(330));
    m_pPanel->setParent(this);
    m_pPanel->setBorder(new LineBorder(Color(255 * 0.7, 170 * 0.7, 0, 0)));

    m_pCancelButton = new CommandButton("Cancel", XRES(10), YRES(280), XRES(220), YRES(40));
    m_pCancelButton->setContentAlignment(vgui::Label::a_center);
    m_pCancelButton->setParent(m_pPanel);
    m_pCancelButton->addActionSignal(new CMenuHandler_TextWindow(HIDE_TEXTWINDOW));

    m_pNumberButton1 = new CommandButton("1      ", XRES(20), YRES(20), XRES(BUTTON_SIZE), YRES(BUTTON_SIZE));
    m_pNumberButton1->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton1->setParent(m_pPanel);
    m_pNumberButton1->addActionSignal(new CMenuHandler_KeypadDigit(this, '1'));

    m_pNumberButton2 = new CommandButton("2      ", XRES(90), YRES(20), XRES(BUTTON_SIZE), YRES(BUTTON_SIZE));
    m_pNumberButton2->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton2->setParent(m_pPanel);
    m_pNumberButton2->addActionSignal(new CMenuHandler_KeypadDigit(this, '2'));

    m_pNumberButton3 = new CommandButton("3      ", XRES(160), YRES(20), XRES(BUTTON_SIZE), YRES(BUTTON_SIZE));
    m_pNumberButton3->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton3->setParent(m_pPanel);
    m_pNumberButton3->addActionSignal(new CMenuHandler_KeypadDigit(this, '3'));

    m_pNumberButton4 = new CommandButton("4      ", XRES(20), YRES(90), XRES(BUTTON_SIZE), YRES(BUTTON_SIZE));
    m_pNumberButton4->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton4->setParent(m_pPanel);
    m_pNumberButton4->addActionSignal(new CMenuHandler_KeypadDigit(this, '4'));

    m_pNumberButton5 = new CommandButton("5      ", XRES(90), YRES(90), XRES(BUTTON_SIZE), YRES(BUTTON_SIZE));
    m_pNumberButton5->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton5->setParent(m_pPanel);
    m_pNumberButton5->addActionSignal(new CMenuHandler_KeypadDigit(this, '5'));

    m_pNumberButton6 = new CommandButton("6      ", XRES(160), YRES(90), XRES(BUTTON_SIZE), YRES(BUTTON_SIZE));
    m_pNumberButton6->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton6->setParent(m_pPanel);
    m_pNumberButton6->addActionSignal(new CMenuHandler_KeypadDigit(this, '6'));

    m_pNumberButton7 = new CommandButton("7      ", XRES(20), YRES(160), XRES(BUTTON_SIZE), YRES(BUTTON_SIZE));
    m_pNumberButton7->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton7->setParent(m_pPanel);
    m_pNumberButton7->addActionSignal(new CMenuHandler_KeypadDigit(this, '7'));

    m_pNumberButton8 = new CommandButton("8      ", XRES(90), YRES(160), XRES(BUTTON_SIZE), YRES(BUTTON_SIZE));
    m_pNumberButton8->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton8->setParent(m_pPanel);
    m_pNumberButton8->addActionSignal(new CMenuHandler_KeypadDigit(this, '8'));

    m_pNumberButton9 = new CommandButton("9      ", XRES(160), YRES(160), XRES(BUTTON_SIZE), YRES(BUTTON_SIZE));
    m_pNumberButton9->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton9->setParent(m_pPanel);
    m_pNumberButton9->addActionSignal(new CMenuHandler_KeypadDigit(this, '9'));
}

void CKeypadMenu::SetPasscode(const char* target, const char* pass)
{
    strncpy(m_passTarget, target, 63);
    m_passTarget[63] = '\0';

    strncpy(m_passPass, pass, 63);
    m_passPass[63] = '\0';

    ResetCode();
}

void CKeypadMenu::ResetCode()
{
    m_enteredCode[0] = '\0';
    m_iCodeLength = 0;

    if (m_pNumberButton1) m_pNumberButton1->setArmed(false);
    if (m_pNumberButton2) m_pNumberButton2->setArmed(false);
    if (m_pNumberButton3) m_pNumberButton3->setArmed(false);
    if (m_pNumberButton4) m_pNumberButton4->setArmed(false);
    if (m_pNumberButton5) m_pNumberButton5->setArmed(false);
    if (m_pNumberButton6) m_pNumberButton6->setArmed(false);
    if (m_pNumberButton7) m_pNumberButton7->setArmed(false);
    if (m_pNumberButton8) m_pNumberButton8->setArmed(false);
    if (m_pNumberButton9) m_pNumberButton9->setArmed(false);
    if (m_pCancelButton) m_pCancelButton->setArmed(false);
}

void CKeypadMenu::AddDigit(char digit)
{
    int passLen = strlen(m_passPass);
    if (m_iCodeLength >= passLen)
        return;

    m_enteredCode[m_iCodeLength] = digit;
    m_iCodeLength++;
    m_enteredCode[m_iCodeLength] = '\0';

    if (m_iCodeLength >= passLen)
    {
        Submit();
    }
}

void CKeypadMenu::Submit()
{
    char szCmd[256];
    sprintf(szCmd, "keypad_submit %s %s\n", m_passTarget, m_enteredCode);
    gEngfuncs.pfnClientCmd(szCmd);

    ResetCode();
    gViewPort->HideVGUIMenu();
}

/*
CKeypadMenu::CKeypadMenu(int iTrans, int iRemoveMe, int x, int y, int wide, int tall) : CMenuPanel(iTrans, iRemoveMe, x, y, wide, tall)
{

    CSchemeManager* pSchemes = gViewPort->GetSchemeManager();
    SchemeHandle_t hTitleScheme = pSchemes->getSchemeHandle("Title Font");

    int r, g, b, a;

    m_pPanel = new CTransparentPanel(200, XRES(200), YRES(75), XRES(240), YRES(330));
    m_pPanel->setParent(this);
    m_pPanel->setBorder(new LineBorder(Color(255 * 0.7, 170 * 0.7, 0, 0)));

    m_pCancelButton = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("Reset     "),
        XRES(10), YRES(280), XRES(220), YRES(40));
    m_pCancelButton->setContentAlignment(vgui::Label::a_center);
    m_pCancelButton->setParent(m_pPanel);
    m_pCancelButton->addActionSignal(new CMenuHandler_TextWindow(HIDE_TEXTWINDOW));


    m_pNumberButton1 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("1     "),
        XRES(10), YRES(10), XRES(53), YRES(53));
    m_pNumberButton1->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton1->setParent(m_pPanel);

    m_pNumberButton2 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("2     "),
        XRES(93), YRES(10), XRES(53), YRES(53));
    m_pNumberButton2->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton2->setParent(m_pPanel);

    m_pNumberButton3 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("3     "),
        XRES(176), YRES(10), XRES(53), YRES(53));
    m_pNumberButton3->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton3->setParent(m_pPanel);

    //--

    m_pNumberButton4 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("4     "),
        XRES(10), YRES(93), XRES(53), YRES(53));
    m_pNumberButton4->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton4->setParent(m_pPanel);

    m_pNumberButton5 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("5     "),
        XRES(93), YRES(93), XRES(53), YRES(53));
    m_pNumberButton5->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton5->setParent(m_pPanel);

    m_pNumberButton6 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("6     "),
        XRES(176), YRES(93), XRES(53), YRES(53));
    m_pNumberButton6->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton6->setParent(m_pPanel);

    //--

    m_pNumberButton7 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("7     "),
        XRES(10), YRES(176), XRES(53), YRES(53));
    m_pNumberButton7->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton7->setParent(m_pPanel);

    m_pNumberButton8 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("8     "),
        XRES(93), YRES(176), XRES(53), YRES(53));
    m_pNumberButton8->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton8->setParent(m_pPanel);

    m_pNumberButton9 = new CommandButton(gHUD.m_TextMessage.BufferedLocaliseTextString("9     "),
        XRES(176), YRES(176), XRES(53), YRES(53));
    m_pNumberButton9->setContentAlignment(vgui::Label::a_center);
    m_pNumberButton9->setParent(m_pPanel);

    m_pNumberButton9->addActionSignal(new CMenuHandler_KeypadSubmit(this));

}
*/