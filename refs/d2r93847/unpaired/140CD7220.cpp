// Dear ImGui (MIT): ImGuiWindow::MenuBarRect() (imgui_internal.h 1.8x), with TitleBarHeight(), MenuBarHeight() and
// CalcFontSize() inlined.

struct ImVec2
{
    float x, y;
    constexpr ImVec2() : x(0.0f), y(0.0f) {}
    constexpr ImVec2(float _x, float _y) : x(_x), y(_y) {}
};

struct ImRect
{
    ImVec2 Min;
    ImVec2 Max;

    constexpr ImRect(float x1, float y1, float x2, float y2) : Min(x1, y1), Max(x2, y2) {}
};

struct ImGuiContext
{
    char _unk0x0000[0x15A0];
    ImVec2 StyleFramePadding;                        // +0x15A0 (Style.FramePadding)
    char _unk0x15A8[0x192C - 0x15A8];
    float FontBaseSize;                              // +0x192C
};

extern ImGuiContext* GImGui_00000001434F0E50;   // 0x00000001434F0E50

struct ImGuiWindow
{
    char _unk0x000[0x0C];
    int Flags;                                       // +0x00C
    ImVec2 Pos;                                      // +0x010
    char _unk0x018[0x08];
    ImVec2 SizeFull;                                 // +0x020
    char _unk0x028[0x154 - 0x28];
    ImVec2 DCMenuBarOffset;                          // +0x154 (DC.MenuBarOffset)
    char _unk0x15C[0x2A8 - 0x15C];
    float FontWindowScale;                           // +0x2A8
    char _unk0x2AC[0x398 - 0x2AC];
    ImGuiWindow* ParentWindow;                       // +0x398

    float CalcFontSize() const
    {
        ImGuiContext& g = *GImGui_00000001434F0E50;
        float scale = g.FontBaseSize * FontWindowScale;
        if (ParentWindow)
            scale *= ParentWindow->FontWindowScale;
        return scale;
    }

    float TitleBarHeight() const
    {
        ImGuiContext& g = *GImGui_00000001434F0E50;
        return (Flags & 1) ? 0.0f : CalcFontSize() + g.StyleFramePadding.y * 2.0f;
    }

    float MenuBarHeight() const
    {
        ImGuiContext& g = *GImGui_00000001434F0E50;
        return (Flags & (1 << 10)) ? DCMenuBarOffset.y + CalcFontSize() + g.StyleFramePadding.y * 2.0f : 0.0f;
    }

    ImRect sub_0000000140CD7220() const;
};

// 0x0000000140CD7220
ImRect ImGuiWindow::sub_0000000140CD7220() const
{
    float y1 = Pos.y + TitleBarHeight();
    return ImRect(Pos.x, y1, Pos.x + SizeFull.x, y1 + MenuBarHeight());
}
