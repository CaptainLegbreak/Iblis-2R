// Dear ImGui's GetIO(): the IO block of the current context (GImGui + 0x08).

struct ImGuiIO
{
    char _unk0x00[0x08];
};

struct ImGuiContext
{
    char _unk0x00[0x08];
    ImGuiIO IO;                                      // +0x08
};

extern ImGuiContext* GImGui_00000001434F0E50;   // 0x00000001434F0E50

// 0x0000000140CEA250
ImGuiIO* sub_0000000140CEA250()
{
    return &GImGui_00000001434F0E50->IO;
}
