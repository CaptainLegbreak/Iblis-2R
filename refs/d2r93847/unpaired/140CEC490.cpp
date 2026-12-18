// ImGui::IsItemActive (Dear ImGui, MIT): true when the active id is the window's last item.

struct ImGuiWindow
{
    char _unk0x000[0x114];
    unsigned int LastItemId;                           // +0x114 (DC.LastItemId)
};

struct ImGuiContext
{
    char _unk0x0000[0x1A80];
    ImGuiWindow* CurrentWindow;                        // +0x1A80
    char _unk0x1A88[0x40];
    unsigned int ActiveId;                             // +0x1AC8
};

extern ImGuiContext* GImGui_00000001434F0E50;   // 0x00000001434F0E50

// 0x0000000140CEC490
bool sub_0000000140CEC490_IsItemActive()
{
    ImGuiContext& g = *GImGui_00000001434F0E50;
    if (g.ActiveId)
    {
        ImGuiWindow* window = g.CurrentWindow;
        return g.ActiveId == window->LastItemId;
    }

    return false;
}
