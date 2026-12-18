// 0x0000000140CCC020  ImGui (D2R debug UI)
// Dear ImGui's CollapsingHeader(label, flags) as linked into D2R (the Terror Zones debug panel calls it): marks the
// current window written, returns false while it skips items, else runs TreeNodeBehavior with the
// CollapsingHeader flags (0x1A) on the label's id. ImGui is MIT-licensed.

struct ImGuiWindow
{
    char _unk0x00[0x80];
    bool WriteAccessed;                                // +0x80
    char _unk0x81[0x83 - 0x81];
    bool SkipItems;                                    // +0x83
};

struct ImGuiContext
{
    char _unk0x0000[0x1A80];
    ImGuiWindow* CurrentWindow;                        // +0x1A80
};

extern ImGuiContext* GImGui_00000001434F0E50;   // 0x00000001434F0E50

unsigned int sub_0000000140CE9F00_GetID(ImGuiWindow* pWindow, const char* szLabel, const char* szLabelEnd);   // 0x0000000140CE9F00
bool sub_0000000140CDDBF0_TreeNodeBehavior(unsigned int nId, int nFlags, const char* szLabel, const char* szLabelEnd);   // 0x0000000140CDDBF0

static __forceinline ImGuiWindow* GetCurrentWindow()
{
    ImGuiContext& g = *GImGui_00000001434F0E50;
    g.CurrentWindow->WriteAccessed = true;
    return g.CurrentWindow;
}

// 0x0000000140CCC020
bool sub_0000000140CCC020_CollapsingHeader(const char* szLabel, int nFlags)
{
    ImGuiWindow* pWindow = GetCurrentWindow();
    if (pWindow->SkipItems)
        return false;

    return sub_0000000140CDDBF0_TreeNodeBehavior(sub_0000000140CE9F00_GetID(pWindow, szLabel, nullptr), nFlags | 0x1A, szLabel, nullptr);
}
