#include "VGUI_Font.h"
#include "VGUI_ScrollPanel.h"
#include "VGUI_TextImage.h"

#include "hud.h"
#include "cl_util.h"

#include "vgui_int.h"
#include "vgui_TeamFortressViewport.h"

#define SHOWTEXT_TITLE_X			XRES(16)
#define SHOWTEXT_TITLE_Y			YRES(16)

#define SHOWTEXT_WINDOW_X			XRES(112)
#define SHOWTEXT_WINDOW_Y			YRES(80)
#define SHOWTEXT_WINDOW_SIZE_X		XRES(424)
#define SHOWTEXT_WINDOW_SIZE_Y		YRES(312)

// Units the player must actually displace before the panel auto-closes;
// just enough to absorb negligible prediction jitter while standing still.
#define SHOWTEXT_CLOSE_MOVE_THRESHOLD 4.0f

// Seconds after opening before movement is allowed to close the panel, so
// residual momentum from before the panel opened doesn't close it instantly.
#define SHOWTEXT_CLOSE_MOVE_GRACE_PERIOD 0.5f

//-----------------------------------------------------------------------------
// Purpose: Displays a fullscreen scrollable text panel with an optional title,
// used by target_showvgui_text. Closes itself automatically if the player
// moves, since it doesn't otherwise block player movement.
//-----------------------------------------------------------------------------
class CShowTextWindowPanel : public CMenuPanel
{
public:
	CShowTextWindowPanel( const char *szText, const char *szTitle, int x, int y, int wide, int tall );

	void Open() override;
	void paintBackground() override;

private:
	CTransparentPanel *m_pBackgroundPanel;
	Vector m_vecOpenOrigin;
};

//-----------------------------------------------------------------------------
// Purpose: Creates a new CShowTextWindowPanel
// Output : CMenuPanel - interface to the panel
//-----------------------------------------------------------------------------
CMenuPanel *CShowTextWindowPanel_Create( const char *szText, const char *szTitle, int x, int y, int wide, int tall )
{
	return new CShowTextWindowPanel( szText, szTitle, x, y, wide, tall );
}

//-----------------------------------------------------------------------------
// Purpose: Constructs the text panel
//-----------------------------------------------------------------------------
CShowTextWindowPanel::CShowTextWindowPanel( const char *szText, const char *szTitle, int x, int y, int wide, int tall ) : CMenuPanel( 100, false, x, y, wide, tall )
{
	// Get the scheme used for the Titles
	CSchemeManager *pSchemes = gViewPort->GetSchemeManager();

	// schemes
	SchemeHandle_t hTitleScheme = pSchemes->getSchemeHandle( "Title Font" );
	SchemeHandle_t hBodyTextScheme = pSchemes->getSchemeHandle( "Briefing Text" );

	// color schemes
	int r, g, b, a;

	// Create the window
	m_pBackgroundPanel = new CTransparentPanel( 255, SHOWTEXT_WINDOW_X, SHOWTEXT_WINDOW_Y, SHOWTEXT_WINDOW_SIZE_X, SHOWTEXT_WINDOW_SIZE_Y );
	m_pBackgroundPanel->setParent( this );
	m_pBackgroundPanel->setBorder( new LineBorder( Color( 255 * 0.7, 170 * 0.7, 0, 0 ) ) );
	m_pBackgroundPanel->setVisible( true );

	int iXSize, iYSize, iXPos, iYPos;
	m_pBackgroundPanel->getPos( iXPos, iYPos );
	m_pBackgroundPanel->getSize( iXSize, iYSize );

	bool bHasTitle = szTitle && szTitle[0];
	int iScrollTop = iYPos + XRES( 16 );

	if( bHasTitle )
	{
		// Create the title
		Label *pLabel = new Label( "", iXPos + SHOWTEXT_TITLE_X, iYPos + SHOWTEXT_TITLE_Y );
		pLabel->setParent( this );
		pLabel->setFont( pSchemes->getFont( hTitleScheme ) );
		pLabel->setFont( Scheme::sf_primary1 );

		pSchemes->getFgColor( hTitleScheme, r, g, b, a );
		pLabel->setFgColor( r, g, b, a );
		pLabel->setFgColor( Scheme::sc_primary1 );
		pSchemes->getBgColor( hTitleScheme, r, g, b, a );
		pLabel->setBgColor( r, g, b, a );
		pLabel->setContentAlignment( vgui::Label::a_west );
		pLabel->setText( "%s", szTitle );

		iScrollTop = iYPos + SHOWTEXT_TITLE_Y * 2 + YRES( 16 );
	}

	// Create the Scroll panel
	ScrollPanel *pScrollPanel = new CTFScrollPanel( iXPos + XRES( 16 ), iScrollTop, iXSize - XRES( 32 ), iYSize - ( iScrollTop - iYPos ) - ( YRES( 16 ) + BUTTON_SIZE_Y ) );
	pScrollPanel->setParent( this );

	// force the scrollbars on so clientClip will take them in account after the validate
	pScrollPanel->setScrollBarAutoVisible( false, false );
	pScrollPanel->setScrollBarVisible( true, true );
	pScrollPanel->validate();

	// Create the text panel
	TextPanel *pText = new TextPanel( "", 0, 0, 64, 64 );
	pText->setParent( pScrollPanel->getClient() );

	// get the font and colors from the scheme
	pText->setFont( pSchemes->getFont( hBodyTextScheme ) );
	pSchemes->getFgColor( hBodyTextScheme, r, g, b, a );
	pText->setFgColor( r, g, b, a );
	pSchemes->getBgColor( hBodyTextScheme, r, g, b, a );
	pText->setBgColor( r, g, b, a );
	pText->setText( szText );

	// Get the total size of the text and resize the text panel
	int iScrollSizeX, iScrollSizeY;

	// First, set the size so that the client's width is correct at least because the
	//  width is critical for getting the "wrapped" size right.
	// You'll see a horizontal scroll bar if there is a single word that won't wrap in the
	//  specified width.
	pText->getTextImage()->setSize( pScrollPanel->getClientClip()->getWide(), pScrollPanel->getClientClip()->getTall() );
	pText->getTextImage()->getTextSizeWrapped( iScrollSizeX, iScrollSizeY );

	// Now resize the textpanel to fit the scrolled size
	pText->setSize( iScrollSizeX, iScrollSizeY );

	// turn the scrollbars back into automode
	pScrollPanel->setScrollBarAutoVisible( true, true );
	pScrollPanel->setScrollBarVisible( false, false );

	pScrollPanel->validate();

	CommandButton *pButton = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "#Menu_OK" ), iXPos + XRES( 16 ), iYPos + iYSize - YRES( 16 ) - BUTTON_SIZE_Y, CMENU_SIZE_X, BUTTON_SIZE_Y );
	pButton->addActionSignal( new CMenuHandler_TextWindow( HIDE_TEXTWINDOW ) );
	pButton->setParent( this );
}

void CShowTextWindowPanel::Open()
{
	CMenuPanel::Open();
	m_vecOpenOrigin = gHUD.m_vecOrigin;
}

void CShowTextWindowPanel::paintBackground()
{
	CMenuPanel::paintBackground();

	if( gHUD.m_flTime - GetOpenTime() < SHOWTEXT_CLOSE_MOVE_GRACE_PERIOD )
	{
		// Still within the grace period - keep tracking the player's
		// current position so any movement during this window doesn't
		// cause an immediate close the instant the grace period ends.
		m_vecOpenOrigin = gHUD.m_vecOrigin;
		return;
	}

	if( ( gHUD.m_vecOrigin - m_vecOpenOrigin ).Length() > SHOWTEXT_CLOSE_MOVE_THRESHOLD )
	{
		gViewPort->HideTopMenu();
	}
}
