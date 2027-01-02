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
bool IsMouseVirtualKey(int virtualKey) {
    return virtualKey == VK_LBUTTON || virtualKey == VK_RBUTTON || virtualKey == VK_MBUTTON ||
        virtualKey == VK_XBUTTON1 || virtualKey == VK_XBUTTON2;
}

std::string GetVirtualKeyName(int virtualKey) {
    const UINT scanCode = MapVirtualKeyW(static_cast<UINT>(virtualKey), MAPVK_VK_TO_VSC);
    const LPARAM keyData = static_cast<LPARAM>((scanCode << 16) | (virtualKey == VK_LEFT || virtualKey == VK_UP ||
        virtualKey == VK_RIGHT || virtualKey == VK_DOWN || virtualKey == VK_PRIOR || virtualKey == VK_NEXT ||
        virtualKey == VK_END || virtualKey == VK_HOME || virtualKey == VK_INSERT || virtualKey == VK_DELETE ? 1u << 24 : 0));
    std::array<wchar_t, 64> wideName = {};
    if (GetKeyNameTextW(static_cast<LONG>(keyData), wideName.data(), static_cast<int>(wideName.size())) <= 0) {
        return "Key " + std::to_string(virtualKey);
    }

    std::array<char, 128> name = {};
    const int nameLength = WideCharToMultiByte(CP_UTF8, 0, wideName.data(), -1, name.data(), static_cast<int>(name.size()), nullptr, nullptr);
    return nameLength > 0 ? std::string(name.data()) : "Key " + std::to_string(virtualKey);
}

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
}

void HitmanCounter::Init() {
    InitializeSRWLock(&m_StateLock);
    LoadSettings();
    Hooks::ZGameStatsManager_SendAISignals01->AddDetour(this, &HitmanCounter::ZGameStatsManager_SendAISignals);
    Hooks::ZGameStatsManager_SendAISignals02->AddDetour(this, &HitmanCounter::ZGameStatsManager_SendAISignals);
    Hooks::ZEntitySceneContext_ClearScene->AddDetour(this, &HitmanCounter::OnClearScene);
}

void HitmanCounter::OnDrawUI(bool) {
    for (int virtualKey = 1; virtualKey < static_cast<int>(m_KeyWasDown.size()); ++virtualKey) {
        const bool keyDown = (GetAsyncKeyState(virtualKey) & 0x8000) != 0;
        m_KeyPressedThisFrame[virtualKey] = keyDown && !m_KeyWasDown[virtualKey];
        m_KeyWasDown[virtualKey] = keyDown;
    }

    const bool toggleKeyDown = m_KeyWasDown[m_ToggleVirtualKey];
    if (!m_CapturingToggleKey && toggleKeyDown && !m_ToggleKeyWasDown) {
        m_Visible = !m_Visible;
    }
    m_ToggleKeyWasDown = toggleKeyDown;

    const bool settingsKeyDown = m_KeyWasDown[VK_F5];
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
    const float overlayWidth = std::max(1.0f, std::min(360.0f, viewport->WorkSize.x - windowPadding * 2.0f));
    const float maximumHeight = std::max(1.0f, viewport->WorkSize.y - windowPadding * 2.0f);
    ImGui::SetNextWindowPos(
        ImVec2(viewport->WorkPos.x + viewport->WorkSize.x - windowPadding, viewport->WorkPos.y + windowPadding),
        ImGuiCond_FirstUseEver,
        ImVec2(1.0f, 0.0f)
    );
    ImGui::SetNextWindowSizeConstraints(ImVec2(overlayWidth, 0.0f), ImVec2(overlayWidth, maximumHeight));
    ImGui::SetNextWindowBgAlpha(m_BackgroundOpacity);

    constexpr ImGuiWindowFlags windowFlags =
        ImGuiWindowFlags_NoFocusOnAppearing |
        ImGuiWindowFlags_NoNav |
        ImGuiWindowFlags_AlwaysAutoResize;

    if (ImGui::Begin("Hitman Counter", nullptr, windowFlags)) {
        ImGui::SetWindowFontScale(m_FontScale);
        ImGui::TextColored(ImVec4(m_TextColor[0], m_TextColor[1], m_TextColor[2], 1.0f), "Alive NPCs: %u", livingNpcCount);
        if (compromised) {
            ImGui::Spacing();
            ImGui::PushTextWrapPos(ImGui::GetCursorPos().x + ImGui::GetContentRegionAvail().x);
            ImGui::TextColored(ImVec4(1.0f, 0.18f, 0.12f, 1.0f), "YOU HAVE BEEN COMPROMISED");
            ImGui::PopTextWrapPos();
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
    settingsChanged |= ImGui::SliderFloat("Background opacity", &m_BackgroundOpacity, 0.25f, 1.0f, "%.2f");
    settingsChanged |= ImGui::SliderFloat("Font size", &m_FontScale, 0.75f, 2.0f, "%.2fx");
    settingsChanged |= ImGui::ColorPicker3("Text color", m_TextColor);

    if (m_CapturingToggleKey) {
        ImGui::TextUnformatted("Press any keyboard key...");
        for (int virtualKey = 1; virtualKey < static_cast<int>(m_KeyPressedThisFrame.size()); ++virtualKey) {
            if (m_KeyPressedThisFrame[virtualKey] && !IsMouseVirtualKey(virtualKey)) {
                m_ToggleVirtualKey = virtualKey;
                m_ToggleKeyWasDown = m_KeyWasDown[virtualKey];
                m_CapturingToggleKey = false;
                settingsChanged = true;
                break;
            }
        }
    }
    else {
        const std::string buttonLabel = "Overlay toggle key: " + GetVirtualKeyName(m_ToggleVirtualKey);
        if (ImGui::Button(buttonLabel.c_str())) {
            m_CapturingToggleKey = true;
        }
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
    m_TextColor[0] = ReadFloatSetting(path, L"TextColorR", 1.0f, 0.0f, 1.0f);
    m_TextColor[1] = ReadFloatSetting(path, L"TextColorG", 1.0f, 0.0f, 1.0f);
    m_TextColor[2] = ReadFloatSetting(path, L"TextColorB", 1.0f, 0.0f, 1.0f);
    const int toggleKey = static_cast<int>(GetPrivateProfileIntW(L"Overlay", L"ToggleKey", VK_F4, path.c_str()));
    m_ToggleVirtualKey = toggleKey > 0 && toggleKey < static_cast<int>(m_KeyWasDown.size()) && !IsMouseVirtualKey(toggleKey) ? toggleKey : VK_F4;
}

void HitmanCounter::SaveSettings() const {
    const std::wstring path = GetSettingsPath();
    if (path.empty()) {
        return;
    }

    const auto writeSetting = [&path](const wchar_t* name, const std::wstring& value) {
        return WritePrivateProfileStringW(L"Overlay", name, value.c_str(), path.c_str()) != FALSE;
    };
    bool saved = true;
    saved = writeSetting(L"BackgroundOpacity", std::to_wstring(m_BackgroundOpacity)) && saved;
    saved = writeSetting(L"FontScale", std::to_wstring(m_FontScale)) && saved;
    saved = writeSetting(L"TextColorR", std::to_wstring(m_TextColor[0])) && saved;
    saved = writeSetting(L"TextColorG", std::to_wstring(m_TextColor[1])) && saved;
    saved = writeSetting(L"TextColorB", std::to_wstring(m_TextColor[2])) && saved;
    saved = writeSetting(L"ToggleKey", std::to_wstring(m_ToggleVirtualKey)) && saved;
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