#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "target_showvgui.h"

//----------------------------------------------
// Entity to show VGUI
//----------------------------------------------

LINK_ENTITY_TO_CLASS(target_showvgui, CTargetShowVGUI);

void CTargetShowVGUI::KeyValue(KeyValueData* pkvd) {

	if (FStrEq(pkvd->szKeyName, "screen_id"))
	{
		m_screentoshow = atoi(pkvd->szValue);
		pkvd->fHandled = true;
	}
	else
		CPointEntity::KeyValue(pkvd);
}

extern int gmsgVGUIMenu;

void CTargetShowVGUI::Use(CBaseEntity* pActivator, CBaseEntity* pOther, USE_TYPE useType, float value)
{
	ALERT(at_console, "Showing Screen: %d\n", m_screentoshow);

	if (!pActivator || !pActivator->IsPlayer())
		return;

	MESSAGE_BEGIN(MSG_ONE, gmsgVGUIMenu, NULL, pActivator->pev);
		WRITE_BYTE(m_screentoshow);
	MESSAGE_END();

}

//----------------------------------------------
// Entity to show VGUI Keypad
//----------------------------------------------

LINK_ENTITY_TO_CLASS(target_showvguikeypad, CTargetShowVGUIKeypad);

void CTargetShowVGUIKeypad::KeyValue(KeyValueData* pkvd) {

	if (FStrEq(pkvd->szKeyName, "screen_id"))
	{
		m_screentoshow = atoi(pkvd->szValue);
		pkvd->fHandled = true;
	}
	else if (FStrEq(pkvd->szKeyName, "failtarget"))
	{
		m_szFailTarget = ALLOC_STRING(pkvd->szValue);
		pkvd->fHandled = true;
	}
	else if (FStrEq(pkvd->szKeyName, "passcode"))
	{
		m_passcode = ALLOC_STRING(pkvd->szValue);
		pkvd->fHandled = true;
	}
	else
		CPointEntity::KeyValue(pkvd);
}

extern int gmsgVGUIKeypad;

void CTargetShowVGUIKeypad::Use(CBaseEntity* pActivator, CBaseEntity* pOther, USE_TYPE useType, float value)
{
	ALERT(at_console, "Showing Keypad: %d, for entity %s, with password %s\n", m_screentoshow, STRING(pev->targetname), STRING(m_passcode));

	if (!pActivator || !pActivator->IsPlayer())
		return;
	
	MESSAGE_BEGIN(MSG_ONE, gmsgVGUIKeypad, NULL, pActivator->pev);
		WRITE_BYTE(m_screentoshow);
		WRITE_STRING(STRING(pev->targetname));
		WRITE_STRING(STRING(m_passcode));
	MESSAGE_END();
}

void CTargetShowVGUIKeypad::CheckCode(const char* szCode, CBasePlayer* pPlayer)
{
	if (FStrEq(szCode, STRING(m_passcode)))
	{
		ALERT(at_console, "Correct code!\n");
		SUB_UseTargets((CBaseEntity*)pPlayer, USE_TOGGLE, 0);
	}
	else
	{
		ALERT(at_console, "Wrong code: %s vs %s\n", szCode, STRING(m_passcode));
		FireTargets(STRING(m_szFailTarget), (CBaseEntity*)pPlayer, this, USE_TOGGLE, 0);
	}
}

//----------------------------------------------
// Entity to show VGUI Text
//----------------------------------------------

LINK_ENTITY_TO_CLASS(target_showvgui_text, CTargetShowVGUIText);

void CTargetShowVGUIText::KeyValue(KeyValueData* pkvd) {

	if (FStrEq(pkvd->szKeyName, "message_id"))
	{
		m_messageId = ALLOC_STRING(pkvd->szValue);
		pkvd->fHandled = true;
	}
	else
		CPointEntity::KeyValue(pkvd);
}

extern int gmsgVGUIText;

void CTargetShowVGUIText::Use(CBaseEntity* pActivator, CBaseEntity* pOther, USE_TYPE useType, float value)
{
	if (!pActivator || !pActivator->IsPlayer())
		return;

	if (FStringNull(m_messageId) || !STRING(m_messageId)[0])
	{
		ALERT(at_console, "target_showvgui_text \"%s\": message_id is not set\n", STRING(pev->targetname));
		return;
	}

	MESSAGE_BEGIN(MSG_ONE, gmsgVGUIText, NULL, pActivator->pev);
		WRITE_STRING(STRING(m_messageId));
	MESSAGE_END();
}


