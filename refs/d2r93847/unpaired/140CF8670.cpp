// Dear ImGui's SetNextWindowSize(const ImVec2& size, ImGuiCond cond) (imgui.cpp, MIT), on the D2R build's context
// layout (NextWindowData at +0x1B20).

struct ImVec2
{
    float x;
    float y;
};

struct ImGuiContext
{
    char _unk0x0000[0x1B20];
    int NextWindowDataFlags;                         // +0x1B20
    char _unk0x1B24[0x4];
    int SizeCond;                                    // +0x1B28
    char _unk0x1B2C[0x14];
    ImVec2 SizeVal;                                  // +0x1B40
};

extern ImGuiContext* GImGui_00000001434F0E50;   // 0x00000001434F0E50

// 0x0000000140CF8670
void sub_0000000140CF8670(const ImVec2& size, int cond)
{
    ImGuiContext& g = *GImGui_00000001434F0E50;
    g.NextWindowDataFlags |= 2;
    g.SizeVal = size;
    g.SizeCond = cond ? cond : 1;
}
