// dlls/target_showvgui.h
#ifndef TARGET_SHOWVGUI_H
#define TARGET_SHOWVGUI_H

#include "extdll.h"
#include "util.h"
#include "cbase.h"

//----------------------------------------------
// Entity to show VGUI
//----------------------------------------------
class CTargetShowVGUI : public CPointEntity
{
public:
    int m_screentoshow;

    void Use(CBaseEntity* pActivator, CBaseEntity* pOther, USE_TYPE useType, float value) override;
    void KeyValue(KeyValueData* pkvd);
};

//----------------------------------------------
// Entity to show VGUI Keypad
//----------------------------------------------
class CTargetShowVGUIKeypad : public CPointEntity
{
public:
    int m_screentoshow;
    string_t m_passcode;
    string_t m_szFailTarget;
    
    void Use(CBaseEntity* pActivator, CBaseEntity* pOther, USE_TYPE useType, float value) override;
    void KeyValue(KeyValueData* pkvd);
    void CheckCode(const char* szCode, CBasePlayer* pPlayer);
};

//----------------------------------------------
// Entity to show a VGUI fullscreen text panel, looked up by string ID
// from the client's per-map "<mapname>_text.json"
//----------------------------------------------
class CTargetShowVGUIText : public CPointEntity
{
public:
    string_t m_messageId;

    void Use(CBaseEntity* pActivator, CBaseEntity* pOther, USE_TYPE useType, float value) override;
    void KeyValue(KeyValueData* pkvd);
};

#endif