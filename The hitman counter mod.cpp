#include "The hitman counter mod.h"

#include <Glacier/ZAIGameState.h>
#include <Glacier/ZActor.h>
#include <Globals.h>
#include <imgui.h>

void HitmanCounter::Init() {
    InitializeSRWLock(&m_StateLock);
    Hooks::ZGameStatsManager_SendAISignals01->AddDetour(this, &HitmanCounter::ZGameStatsManager_SendAISignals);
    Hooks::ZGameStatsManager_SendAISignals02->AddDetour(this, &HitmanCounter::ZGameStatsManager_SendAISignals);
    Hooks::ZEntitySceneContext_ClearScene->AddDetour(this, &HitmanCounter::OnClearScene);
}

void HitmanCounter::OnDrawUI(bool) {
    const bool f4Down = (GetAsyncKeyState(VK_F4) & 0x8000) != 0;
    if (f4Down && !m_F4WasDown) {
        m_Visible = !m_Visible;
    }
    m_F4WasDown = f4Down;

    if (!m_Visible) {
        return;
    }

    unsigned int livingNpcCount = 0;
    bool compromised = false;
    AcquireSRWLockShared(&m_StateLock);
    livingNpcCount = m_LivingNpcCount;
    compromised = m_Compromised;
    ReleaseSRWLockShared(&m_StateLock);

    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(
        ImVec2(viewport->WorkPos.x + viewport->WorkSize.x - 12.0f, viewport->WorkPos.y + 12.0f),
        ImGuiCond_Always,
        ImVec2(1.0f, 0.0f)
    );
    ImGui::SetNextWindowBgAlpha(0.96f);

    constexpr ImGuiWindowFlags windowFlags =
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoFocusOnAppearing |
        ImGuiWindowFlags_NoNav |
        ImGuiWindowFlags_AlwaysAutoResize;

    if (ImGui::Begin("Hitman Counter", nullptr, windowFlags)) {
        ImGui::Text("Живые NPC: %u", livingNpcCount);
        if (compromised) {
            ImGui::Spacing();
            ImGui::TextColored(ImVec4(1.0f, 0.18f, 0.12f, 1.0f), "YOU HAVE BEEN COMPROMISED");
        }
    }
    ImGui::End();
}

DEFINE_PLUGIN_DETOUR(
    HitmanCounter,
    void,
    ZGameStatsManager_SendAISignals,
    ZGameStatsManager* manager
) {
    if (manager) {
        AcquireSRWLockExclusive(&m_StateLock);

        const auto& state = manager->m_gameState;
        if (state.m_bHitmanTrespassingSpotted || state.m_bDisguiseBroken || state.m_bFriskFailed) {
            m_Compromised = true;
        }

        unsigned int livingNpcCount = 0;
        if (Globals::ActorManager) {
            for (const auto& actorReference : Globals::ActorManager->m_aliveActors) {
                auto* actor = actorReference.m_pInterfaceRef;
                if (actor && actor->IsAlive()) {
                    ++livingNpcCount;
                }
            }
        }
        m_LivingNpcCount = livingNpcCount;

        ReleaseSRWLockExclusive(&m_StateLock);
    }

    return HookResult<void>(HookAction::Continue());
}

DEFINE_PLUGIN_DETOUR(HitmanCounter, void, OnClearScene, ZEntitySceneContext*, bool) {
    AcquireSRWLockExclusive(&m_StateLock);
    m_LivingNpcCount = 0;
    m_Compromised = false;
    ReleaseSRWLockExclusive(&m_StateLock);

    return HookResult<void>(HookAction::Continue());
}

DEFINE_ZHM_PLUGIN(HitmanCounter);