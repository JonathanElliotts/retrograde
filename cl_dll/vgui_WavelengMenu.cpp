// WavelengMenu.cpp
#include "hud.h"
#include "cl_util.h"
#include "vgui_TeamFortressViewport.h"
#include "math.h"

CWavelengMenu::CWavelengMenu(int iTrans, int iRemoveMe, int x, int y, int wide, int tall)
    : CMenuPanel(iTrans, iRemoveMe, x, y, wide, tall)
{
    m_fTime = 0.0f;

    // Set default target ranges
    m_fTargetAmplitudeMin = 0.40f;
    m_fTargetAmplitudeMax = 0.60f;
    m_fTargetFrequencyMin = 0.45f;
    m_fTargetFrequencyMax = 0.55f;

    // Background panel for wave
    m_pWavePanel = new CTransparentPanel(200, XRES(10), YRES(10), XRES(600), YRES(150));
    m_pWavePanel->setParent(this);
    m_pWavePanel->setBorder(new LineBorder(Color(100, 100, 100, 255)));

    // Title
    m_pTitleLabel = new Label("WAVELENGTH MONITOR", XRES(10), YRES(5), XRES(200), YRES(20));
    m_pTitleLabel->setParent(m_pWavePanel);
    m_pTitleLabel->setFgColor(255, 255, 255, 0);
    m_pTitleLabel->setPaintBackgroundEnabled(false);

    // Status indicator
    m_pStatusLabel = new Label("OUT OF RANGE", XRES(400), YRES(5), XRES(180), YRES(20));
    m_pStatusLabel->setParent(m_pWavePanel);
    m_pStatusLabel->setFgColor(255, 0, 0, 0);
    m_pStatusLabel->setPaintBackgroundEnabled(false);

    // Upper amplitude boundary line - using dash characters
    m_pUpperBoundLine = new Label("", XRES(270), 0, XRES(100), YRES(1));
    m_pUpperBoundLine->setParent(m_pWavePanel);
    m_pUpperBoundLine->setBgColor(255, 165, 0, 0);  // Orange
    m_pUpperBoundLine->setPaintBackgroundEnabled(true);

    // Lower amplitude boundary line - using dash characters
    m_pLowerBoundLine = new Label("", XRES(270), 0, XRES(100), YRES(1));
    m_pLowerBoundLine->setParent(m_pWavePanel);
    m_pLowerBoundLine->setBgColor(255, 165, 0, 0);  // Orange
    m_pLowerBoundLine->setPaintBackgroundEnabled(true);

    // Create wave points
    for (int i = 0; i < 100; i++)
    {
        m_pWavePoints[i] = new Label(" ", 0, 0, XRES(4), YRES(4));
        m_pWavePoints[i]->setParent(m_pWavePanel);
        m_pWavePoints[i]->setBgColor(0, 255, 0, 0);
        m_pWavePoints[i]->setPaintBackgroundEnabled(true);
    }

    // Amplitude control
    m_pAmplitudeLabel = new Label("Amplitude:", XRES(10), YRES(170), XRES(80), YRES(20));
    m_pAmplitudeLabel->setParent(this);
    m_pAmplitudeLabel->setFgColor(255, 255, 255, 0);
    m_pAmplitudeLabel->setPaintBackgroundEnabled(false);

    m_pAmplitudeSlider = new Slider2(XRES(100), YRES(170), XRES(200), YRES(20), false);
    m_pAmplitudeSlider->setParent(this);
    m_pAmplitudeSlider->setRange(10, 100);
    m_pAmplitudeSlider->setRangeWindow(20);
    m_pAmplitudeSlider->setRangeWindowEnabled(true);
    m_pAmplitudeSlider->setValue(50);

    m_pAmplitudeValueLabel = new Label("0.50", XRES(310), YRES(170), XRES(40), YRES(20));
    m_pAmplitudeValueLabel->setParent(this);
    m_pAmplitudeValueLabel->setFgColor(255, 255, 255, 0);
    m_pAmplitudeValueLabel->setPaintBackgroundEnabled(false);

    // Frequency control
    m_pFrequencyLabel = new Label("Frequency:", XRES(10), YRES(200), XRES(80), YRES(20));
    m_pFrequencyLabel->setParent(this);
    m_pFrequencyLabel->setFgColor(255, 255, 255, 0);
    m_pFrequencyLabel->setPaintBackgroundEnabled(false);

    m_pFrequencySlider = new Slider2(XRES(100), YRES(200), XRES(200), YRES(20), false);
    m_pFrequencySlider->setParent(this);
    m_pFrequencySlider->setRange(10, 100);
    m_pFrequencySlider->setRangeWindow(20);
    m_pFrequencySlider->setRangeWindowEnabled(true);
    m_pFrequencySlider->setValue(50);

    m_pFrequencyValueLabel = new Label("0.50", XRES(310), YRES(200), XRES(40), YRES(20));
    m_pFrequencyValueLabel->setParent(this);
    m_pFrequencyValueLabel->setFgColor(255, 255, 255, 0);
    m_pFrequencyValueLabel->setPaintBackgroundEnabled(false);

    // Close button
    m_pCancelButton = new CommandButton("Close", XRES(10), YRES(230), XRES(75), YRES(20));
    m_pCancelButton->setParent(this);
    m_pCancelButton->addActionSignal(new CMenuHandler_TextWindow(HIDE_TEXTWINDOW));
}

void CWavelengMenu::SetTargetAmplitude(float min, float max)
{
    m_fTargetAmplitudeMin = min;
    m_fTargetAmplitudeMax = max;
}

void CWavelengMenu::SetTargetFrequency(float min, float max)
{
    m_fTargetFrequencyMin = min;
    m_fTargetFrequencyMax = max;
}

bool CWavelengMenu::IsInTargetRange()
{
    int ampValue = m_pAmplitudeSlider->getValue();
    int freqValue = m_pFrequencySlider->getValue();

    float currentAmp = (float)ampValue / 100.0f;
    float currentFreq = (float)freqValue / 100.0f;

    bool ampInRange = (currentAmp >= m_fTargetAmplitudeMin && currentAmp <= m_fTargetAmplitudeMax);
    bool freqInRange = (currentFreq >= m_fTargetFrequencyMin && currentFreq <= m_fTargetFrequencyMax);

    return ampInRange && freqInRange;
}

void CWavelengMenu::paintBackground()
{
    CMenuPanel::paintBackground();

    m_fTime = gHUD.m_flTime * 2.0f;

    int ampValue = m_pAmplitudeSlider->getValue();
    int freqValue = m_pFrequencySlider->getValue();

    float m_fAmplitude = (float)ampValue / 100.0f;
    float m_fFrequency = (float)freqValue / 100.0f;

    char ampText[32];
    sprintf(ampText, "%.2f", m_fAmplitude);
    m_pAmplitudeValueLabel->setText(ampText);

    char freqText[32];
    sprintf(freqText, "%.2f", m_fFrequency);
    m_pFrequencyValueLabel->setText(freqText);

    int panelWidth = XRES(600);
    int panelHeight = YRES(150);
    int centerY = panelHeight / 2;

    bool inRange = IsInTargetRange();

    // Update status label
    if (inRange)
    {
        m_pStatusLabel->setText("IN RANGE");
        m_pStatusLabel->setFgColor(0, 255, 0, 0);
    }
    else
    {
        m_pStatusLabel->setText("OUT OF RANGE");
        m_pStatusLabel->setFgColor(255, 0, 0, 0);
    }

    // Position amplitude boundary lines
    int upperBoundY = centerY - (int)(m_fTargetAmplitudeMax * (panelHeight / 3));
    int lowerBoundY = centerY + (int)(m_fTargetAmplitudeMax * (panelHeight / 3));

    m_pUpperBoundLine->setPos(XRES(270), upperBoundY);
    m_pLowerBoundLine->setPos(XRES(270), lowerBoundY);

    // Calculate wave
    for (int i = 0; i < 100; i++)
    {
        float x = (float)i / 100.0f;

        float numWaves = 1.0f + (m_fFrequency * 7.0f);
        float angle = x * 3.14159f * numWaves + m_fTime;
        float sinValue = sin(angle);

        int pixelX = (int)(x * panelWidth * 0.9f) + XRES(20);
        int pixelY = centerY + (int)(sinValue * m_fAmplitude * (panelHeight / 3));

        m_pWavePoints[i]->setPos(pixelX, pixelY);

        if (inRange)
        {
            m_pWavePoints[i]->setFgColor(0, 255, 0, 0);
        }
        else
        {
            m_pWavePoints[i]->setFgColor(255, 0, 0, 0);
        }
    }
}

/* LAST WORKING
// WavelengMenu.cpp
#include "hud.h"
#include "cl_util.h"
#include "vgui_TeamFortressViewport.h"
#include <math.h>
#include <stdio.h>

// WavelengMenu.cpp
CWavelengMenu::CWavelengMenu(int iTrans, int iRemoveMe, int x, int y, int wide, int tall)
    : CMenuPanel(iTrans, iRemoveMe, x, y, wide, tall)
{
    m_fTime = 0.0f;

    // Background panel for wave
    m_pWavePanel = new CTransparentPanel(200, XRES(10), YRES(10), XRES(600), YRES(150));
    m_pWavePanel->setParent(this);
    m_pWavePanel->setBorder(new LineBorder(Color(100, 100, 100, 255)));

    // Title
    m_pTitleLabel = new Label("WAVELENGTH MONITOR", XRES(10), YRES(5), XRES(200), YRES(20));
    m_pTitleLabel->setParent(m_pWavePanel);
    m_pTitleLabel->setFgColor(255, 255, 255, 0);
    m_pTitleLabel->setPaintBackgroundEnabled(false);

    // Create wave points
    for (int i = 0; i < 100; i++)
    {
        m_pWavePoints[i] = new Label(" ", 0, 0, XRES(4), YRES(4));
        m_pWavePoints[i]->setParent(m_pWavePanel);
        m_pWavePoints[i]->setFgColor(0, 255, 0, 0);
        m_pWavePoints[i]->setBgColor(0, 255, 0, 0);
        m_pWavePoints[i]->setPaintBackgroundEnabled(true);
    }

    // Amplitude control
    m_pAmplitudeLabel = new Label("Amplitude:", XRES(10), YRES(170), XRES(80), YRES(20));
    m_pAmplitudeLabel->setParent(this);
    m_pAmplitudeLabel->setFgColor(255, 255, 255, 0);
    m_pAmplitudeLabel->setPaintBackgroundEnabled(false);

    m_pAmplitudeSlider = new Slider2(XRES(100), YRES(170), XRES(200), YRES(20), false);  // Horizontal
    m_pAmplitudeSlider->setParent(this);
    m_pAmplitudeSlider->setRange(10, 100);  // 10-100 = 0.10 to 1.00
    m_pAmplitudeSlider->setRangeWindow(20);  // Size of draggable nob
    m_pAmplitudeSlider->setRangeWindowEnabled(true);
    m_pAmplitudeSlider->setValue(50);  // Start at 0.50

    m_pAmplitudeValueLabel = new Label("0.50", XRES(310), YRES(170), XRES(40), YRES(20));
    m_pAmplitudeValueLabel->setParent(this);
    m_pAmplitudeValueLabel->setFgColor(255, 255, 255, 0);
    m_pAmplitudeValueLabel->setPaintBackgroundEnabled(false);

    // Frequency control
    m_pFrequencyLabel = new Label("Frequency:", XRES(10), YRES(200), XRES(80), YRES(20));
    m_pFrequencyLabel->setParent(this);
    m_pFrequencyLabel->setFgColor(255, 255, 255, 0);
    m_pFrequencyLabel->setPaintBackgroundEnabled(false);

    m_pFrequencySlider = new Slider2(XRES(100), YRES(200), XRES(200), YRES(20), false);  // Horizontal
    m_pFrequencySlider->setParent(this);
    m_pFrequencySlider->setRange(10, 100);  // 10-100 = 0.10 to 1.00
    m_pFrequencySlider->setRangeWindow(20);  // Size of draggable nob
    m_pFrequencySlider->setRangeWindowEnabled(true);
    m_pFrequencySlider->setValue(50);  // Start at 0.50

    m_pFrequencyValueLabel = new Label("0.50", XRES(310), YRES(200), XRES(40), YRES(20));
    m_pFrequencyValueLabel->setParent(this);
    m_pFrequencyValueLabel->setFgColor(255, 255, 255, 0);
    m_pFrequencyValueLabel->setPaintBackgroundEnabled(false);

    // Close button
    m_pCancelButton = new CommandButton("Close", XRES(10), YRES(230), XRES(75), YRES(20));
    m_pCancelButton->setParent(this);
    m_pCancelButton->addActionSignal(new CMenuHandler_TextWindow(HIDE_TEXTWINDOW));
}

void CWavelengMenu::paintBackground()
{
    CMenuPanel::paintBackground();

    m_fTime = gHUD.m_flTime * 2.0f;

    // Read slider values (10-100) and convert to 0.10-1.00
    int ampValue = m_pAmplitudeSlider->getValue();
    int freqValue = m_pFrequencySlider->getValue();

    float m_fAmplitude = (float)ampValue / 100.0f;  // 10-100 becomes 0.10-1.00
    float m_fFrequency = (float)freqValue / 100.0f;  // 10-100 becomes 0.10-1.00

    // Update value labels
    char ampText[32];
    sprintf(ampText, "%.2f", m_fAmplitude);  // Show 2 decimal places
    m_pAmplitudeValueLabel->setText(ampText);

    char freqText[32];
    sprintf(freqText, "%.2f", m_fFrequency);  // Show 2 decimal places
    m_pFrequencyValueLabel->setText(freqText);

    int panelWidth = XRES(600);
    int panelHeight = YRES(150);
    int centerY = panelHeight / 2;

    // Calculate wave
    for (int i = 0; i < 100; i++)
    {
        float x = (float)i / 100.0f;

        float numWaves = 1.0f + (m_fFrequency * 7.0f);
        float angle = x * 3.14159f * numWaves + m_fTime;
        float sinValue = sin(angle);

        int pixelX = (int)(x * panelWidth * 0.9f) + XRES(20);
        int pixelY = centerY + (int)(sinValue * m_fAmplitude * (panelHeight / 3));

        m_pWavePoints[i]->setPos(pixelX, pixelY);
    }
}*/