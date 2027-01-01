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

    SRWLOCK m_StateLock = {};
    unsigned int m_LivingNpcCount = 0;
    bool m_Compromised = false;
    bool m_Visible = false;
    bool m_F4WasDown = false;
};

DECLARE_ZHM_PLUGIN(HitmanCounter)