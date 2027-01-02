#pragma once

#include <Windows.h>

#include <array>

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
    std::array<bool, 256> m_KeyWasDown = {};
    std::array<bool, 256> m_KeyPressedThisFrame = {};
    unsigned int m_LivingNpcCount = 0;
    int m_ToggleVirtualKey = VK_F4;
    float m_TextColor[3] = { 1.0f, 1.0f, 1.0f };
    float m_BackgroundOpacity = 0.96f;
    float m_FontScale = 1.0f;
    bool m_Compromised = false;
    bool m_Visible = false;
    bool m_SettingsVisible = false;
    bool m_CapturingToggleKey = false;
    bool m_ToggleKeyWasDown = false;
    bool m_SettingsKeyWasDown = false;
};

DECLARE_ZHM_PLUGIN(HitmanCounter)