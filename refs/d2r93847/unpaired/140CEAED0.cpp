struct ImDrawList;

struct ImGuiWindow
{
    char _unk0x00[0x80];
    bool WriteAccessed;                              // +0x80
    char _unk0x81[0x22F];
    ImDrawList* DrawList;                            // +0x2B0
};

struct ImGuiContext
{
    char _unk0x00[0x1A80];
    ImGuiWindow* CurrentWindow;                      // +0x1A80
};

extern ImGuiContext* GImGui_00000001434F0E50;   // 0x00000001434F0E50

// ImGui::GetWindowDrawList (Dear ImGui, MIT): GetCurrentWindow() marks the window written.
// 0x0000000140CEAED0
ImDrawList* sub_0000000140CEAED0()
{
    ImGuiContext& g = *GImGui_00000001434F0E50;
    g.CurrentWindow->WriteAccessed = true;
    return g.CurrentWindow->DrawList;
}
