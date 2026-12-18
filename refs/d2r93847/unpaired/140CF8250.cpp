// D2R-only: Dear ImGui's ImGui::SetHoveredID (imgui.cpp, MIT).

typedef unsigned int ImGuiID;

struct ImGuiContext
{
    char _unk0x0000[0x1AB4];
    ImGuiID HoveredId;                               // +0x1AB4
    bool HoveredIdAllowOverlap;                      // +0x1AB8
    ImGuiID HoveredIdPreviousFrame;                  // +0x1ABC
    float HoveredIdTimer;                            // +0x1AC0
    float HoveredIdNotActiveTimer;                   // +0x1AC4
};

extern ImGuiContext* GImGui_00000001434F0E50;   // 0x00000001434F0E50

// 0x0000000140CF8250
void sub_0000000140CF8250(ImGuiID id)
{
    ImGuiContext& g = *GImGui_00000001434F0E50;
    g.HoveredId = id;
    g.HoveredIdAllowOverlap = false;
    if (id != 0 && g.HoveredIdPreviousFrame != id)
        g.HoveredIdTimer = g.HoveredIdNotActiveTimer = 0.0f;
}
