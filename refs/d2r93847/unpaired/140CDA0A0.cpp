// D2R-only: Dear ImGui's ImGui::Separator() (older flag values: Horizontal = 1, Vertical = 2, SpanAllColumns = 4).

struct ImGuiWindow
{
    char _unk0x00[0x83];
    bool SkipItems;                                  // +0x83
    char _unk0x84[0x124];
    int DCLayoutType;                                // +0x1A8
};

struct ImGuiContext
{
    char _unk0x00[0x1A80];
    ImGuiWindow* CurrentWindow;                      // +0x1A80
};

extern ImGuiContext* GImGui_00000001434F0E50;   // 0x00000001434F0E50

void sub_0000000140CDA0D0(int nFlags);   // 0x0000000140CDA0D0

// 0x0000000140CDA0A0
void sub_0000000140CDA0A0()
{
    ImGuiWindow* pWindow = GImGui_00000001434F0E50->CurrentWindow;
    if (!pWindow->SkipItems)
    {
        // ImGuiLayoutType_Horizontal (0) draws a vertical separator.
        sub_0000000140CDA0D0(pWindow->DCLayoutType ? 5 : 6);
    }
}
