typedef unsigned int ImGuiID;

struct ImGuiContext
{
    char _unk0x00[0x1AC8];
    ImGuiID ActiveId;                                // +0x1AC8
    ImGuiID ActiveIdIsAlive;                         // +0x1ACC
    char _unk0x1AD0[0x38];
    ImGuiID ActiveIdPreviousFrame;                   // +0x1B08
    bool ActiveIdPreviousFrameIsAlive;               // +0x1B0C
};

extern ImGuiContext* GImGui_00000001434F0E50;   // 0x00000001434F0E50

// ImGui::KeepAliveID (Dear ImGui, MIT).
// 0x0000000140CED2E0
void sub_0000000140CED2E0(ImGuiID id)
{
    ImGuiContext& g = *GImGui_00000001434F0E50;
    if (g.ActiveId == id)
        g.ActiveIdIsAlive = id;
    if (g.ActiveIdPreviousFrame == id)
        g.ActiveIdPreviousFrameIsAlive = true;
}
