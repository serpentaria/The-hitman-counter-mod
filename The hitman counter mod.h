#pragma once

#include <Windows.h>

#include "IPluginInterface.h"

class HitmanCounter : public IPluginInterface {
public:
    void Init() override;
    void OnDrawUI(bool hasFocus) override;

private:
    DECLARE_PLUGIN_DETOUR(HitmanCounter, void, ZGameStatsManager_SendAISignals, ZGameStatsManager* manager);
    DECLARE_PLUGIN_DETOUR(HitmanCounter, void, OnClearScene, ZEntitySceneContext* context, bool);

    void LoadSettings();
    void SaveSettings() const;
    void DrawSettingsWindow();

    SRWLOCK m_StateLock = {};
    unsigned int m_LivingNpcCount = 0;
    int m_ToggleVirtualKey = VK_F4;
    int m_Anchor = 1;
    int m_TextColor = 0;
    float m_BackgroundOpacity = 0.96f;
    float m_FontScale = 1.0f;
    bool m_Compromised = false;
    bool m_Visible = false;
    bool m_SettingsVisible = false;
    bool m_ToggleKeyWasDown = false;
    bool m_SettingsKeyWasDown = false;
    bool m_SnapWindowToAnchor = false;
};

DECLARE_ZHM_PLUGIN(HitmanCounter)