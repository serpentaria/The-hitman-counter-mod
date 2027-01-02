#include "The hitman counter mod.h"

#include <Glacier/ZAIGameState.h>
#include <Glacier/ZActor.h>
#include <Globals.h>
#include <imgui.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <string>

namespace {
constexpr std::array<int, 11> kToggleKeys = {
    VK_F1, VK_F2, VK_F3, VK_F4, VK_F6, VK_F7, VK_F8, VK_F9, VK_F10, VK_F11, VK_F12
};
constexpr const char* kToggleKeyNames = "F1\0F2\0F3\0F4\0F6\0F7\0F8\0F9\0F10\0F11\0F12\0";
constexpr const char* kAnchorNames = "Top left\0Top right\0Bottom left\0Bottom right\0";
constexpr const char* kColorNames = "White\0Green\0Cyan\0";

std::wstring GetSettingsPath() {
    static int moduleAddressAnchor = 0;
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&moduleAddressAnchor),
            &module)) {
        OutputDebugStringW(L"HitmanCounter: unable to locate the plugin module for settings.\n");
        return {};
    }

    std::array<wchar_t, 32768> modulePath = {};
    const DWORD pathLength = GetModuleFileNameW(module, modulePath.data(), static_cast<DWORD>(modulePath.size()));
    if (pathLength == 0 || pathLength >= modulePath.size()) {
        OutputDebugStringW(L"HitmanCounter: unable to read the plugin path for settings.\n");
        return {};
    }

    return std::filesystem::path(modulePath.data()).replace_filename(L"HitmanCounter.ini").wstring();
}

float ReadFloatSetting(const std::wstring& path, const wchar_t* name, float fallback, float minimum, float maximum) {
    std::array<wchar_t, 64> value = {};
    const std::wstring defaultValue = std::to_wstring(fallback);
    GetPrivateProfileStringW(L"Overlay", name, defaultValue.c_str(), value.data(), static_cast<DWORD>(value.size()), path.c_str());

    wchar_t* end = nullptr;
    const float parsedValue = std::wcstof(value.data(), &end);
    if (end == value.data() || !std::isfinite(parsedValue)) {
        return fallback;
    }

    return std::clamp(parsedValue, minimum, maximum);
}

int GetToggleKeyIndex(int virtualKey) {
    const auto key = std::find(kToggleKeys.begin(), kToggleKeys.end(), virtualKey);
    return key == kToggleKeys.end() ? 3 : static_cast<int>(std::distance(kToggleKeys.begin(), key));
}
}

void HitmanCounter::Init() {
    InitializeSRWLock(&m_StateLock);
    LoadSettings();
    Hooks::ZGameStatsManager_SendAISignals01->AddDetour(this, &HitmanCounter::ZGameStatsManager_SendAISignals);
    Hooks::ZGameStatsManager_SendAISignals02->AddDetour(this, &HitmanCounter::ZGameStatsManager_SendAISignals);
    Hooks::ZEntitySceneContext_ClearScene->AddDetour(this, &HitmanCounter::OnClearScene);
}

void HitmanCounter::OnDrawUI(bool) {
    const bool toggleKeyDown = (GetAsyncKeyState(m_ToggleVirtualKey) & 0x8000) != 0;
    if (toggleKeyDown && !m_ToggleKeyWasDown) {
        m_Visible = !m_Visible;
    }
    m_ToggleKeyWasDown = toggleKeyDown;

    const bool settingsKeyDown = (GetAsyncKeyState(VK_F5) & 0x8000) != 0;
    if (settingsKeyDown && !m_SettingsKeyWasDown) {
        m_SettingsVisible = !m_SettingsVisible;
    }
    m_SettingsKeyWasDown = settingsKeyDown;
    DrawSettingsWindow();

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
    constexpr float windowPadding = 12.0f;
    const ImVec2 anchorPivot(
        (m_Anchor % 2) == 0 ? 0.0f : 1.0f,
        m_Anchor < 2 ? 0.0f : 1.0f
    );
    const ImVec2 anchorPosition(
        anchorPivot.x == 0.0f ? viewport->WorkPos.x + windowPadding : viewport->WorkPos.x + viewport->WorkSize.x - windowPadding,
        anchorPivot.y == 0.0f ? viewport->WorkPos.y + windowPadding : viewport->WorkPos.y + viewport->WorkSize.y - windowPadding
    );
    if (m_SnapWindowToAnchor) {
        ImGui::SetNextWindowPos(anchorPosition, ImGuiCond_Always, anchorPivot);
        m_SnapWindowToAnchor = false;
    }
    else {
        ImGui::SetNextWindowPos(anchorPosition, ImGuiCond_FirstUseEver, anchorPivot);
    }
    ImGui::SetNextWindowBgAlpha(m_BackgroundOpacity);

    constexpr ImGuiWindowFlags windowFlags =
        ImGuiWindowFlags_NoFocusOnAppearing |
        ImGuiWindowFlags_NoNav |
        ImGuiWindowFlags_AlwaysAutoResize;

    if (ImGui::Begin("Hitman Counter", nullptr, windowFlags)) {
        ImGui::SetWindowFontScale(m_FontScale);
        constexpr std::array<ImVec4, 3> textColors = {
            ImVec4(1.0f, 1.0f, 1.0f, 1.0f),
            ImVec4(0.35f, 1.0f, 0.45f, 1.0f),
            ImVec4(0.35f, 0.85f, 1.0f, 1.0f)
        };
        ImGui::TextColored(textColors[m_TextColor], "Живые NPC: %u", livingNpcCount);
        if (compromised) {
            ImGui::Spacing();
            ImGui::TextColored(ImVec4(1.0f, 0.18f, 0.12f, 1.0f), "YOU HAVE BEEN COMPROMISED");
        }
        ImGui::SetWindowFontScale(1.0f);
    }
    ImGui::End();
}

void HitmanCounter::DrawSettingsWindow() {
    if (!m_SettingsVisible) {
        return;
    }

    if (!ImGui::Begin("Hitman Counter Settings", &m_SettingsVisible)) {
        ImGui::End();
        return;
    }

    ImGui::TextUnformatted("Overlay options (F5 toggles this menu)");
    bool settingsChanged = false;
    const bool anchorChanged = ImGui::Combo("Anchor", &m_Anchor, kAnchorNames);
    settingsChanged |= anchorChanged;
    if (anchorChanged) {
        m_SnapWindowToAnchor = true;
    }
    settingsChanged |= ImGui::SliderFloat("Background opacity", &m_BackgroundOpacity, 0.25f, 1.0f, "%.2f");
    settingsChanged |= ImGui::SliderFloat("Font size", &m_FontScale, 0.75f, 2.0f, "%.2fx");
    settingsChanged |= ImGui::Combo("Normal text color", &m_TextColor, kColorNames);

    int toggleKeyIndex = GetToggleKeyIndex(m_ToggleVirtualKey);
    if (ImGui::Combo("Overlay toggle key", &toggleKeyIndex, kToggleKeyNames)) {
        m_ToggleVirtualKey = kToggleKeys[static_cast<size_t>(toggleKeyIndex)];
        settingsChanged = true;
    }

    ImGui::TextUnformatted("Drag the overlay by its title bar to reposition it.");
    if (settingsChanged) {
        SaveSettings();
    }

    ImGui::End();
}

void HitmanCounter::LoadSettings() {
    const std::wstring path = GetSettingsPath();
    if (path.empty()) {
        return;
    }

    m_BackgroundOpacity = ReadFloatSetting(path, L"BackgroundOpacity", 0.96f, 0.25f, 1.0f);
    m_FontScale = ReadFloatSetting(path, L"FontScale", 1.0f, 0.75f, 2.0f);
    m_Anchor = std::clamp(static_cast<int>(GetPrivateProfileIntW(L"Overlay", L"Anchor", 1, path.c_str())), 0, 3);
    m_TextColor = std::clamp(static_cast<int>(GetPrivateProfileIntW(L"Overlay", L"TextColor", 0, path.c_str())), 0, 2);
    const int toggleKey = static_cast<int>(GetPrivateProfileIntW(L"Overlay", L"ToggleKey", VK_F4, path.c_str()));
    m_ToggleVirtualKey = kToggleKeys[static_cast<size_t>(GetToggleKeyIndex(toggleKey))];
}

void HitmanCounter::SaveSettings() const {
    const std::wstring path = GetSettingsPath();
    if (path.empty()) {
        return;
    }

    const auto writeSetting = [&path](const wchar_t* name, const std::wstring& value) {
        return WritePrivateProfileStringW(L"Overlay", name, value.c_str(), path.c_str()) != FALSE;
    };
    const bool saved =
        writeSetting(L"BackgroundOpacity", std::to_wstring(m_BackgroundOpacity)) &
        writeSetting(L"FontScale", std::to_wstring(m_FontScale)) &
        writeSetting(L"Anchor", std::to_wstring(m_Anchor)) &
        writeSetting(L"TextColor", std::to_wstring(m_TextColor)) &
        writeSetting(L"ToggleKey", std::to_wstring(m_ToggleVirtualKey));
    if (!saved) {
        OutputDebugStringW(L"HitmanCounter: failed to save settings to HitmanCounter.ini.\n");
    }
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