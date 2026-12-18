// Dear ImGui (MIT): ImGui::IsMouseDragging(button, lock_threshold), with IsMouseDragPastThreshold inlined.

struct ImGuiContext
{
    char _unk0x000[0x38];
    float IOMouseDragThreshold;                      // +0x038 (IO.MouseDragThreshold)
    char _unk0x03C[0x138 - 0x3C];
    bool IOMouseDown[5];                             // +0x138 (IO.MouseDown)
    char _unk0x13D[0x494 - 0x13D];
    float IOMouseDragMaxDistanceSqr[5];              // +0x494 (IO.MouseDragMaxDistanceSqr)
};

extern ImGuiContext* GImGui_00000001434F0E50;   // 0x00000001434F0E50

// 0x0000000140CEC9E0
bool sub_0000000140CEC9E0(int button, float lock_threshold)
{
    ImGuiContext& g = *GImGui_00000001434F0E50;
    if (!g.IOMouseDown[button])
        return false;
    if (lock_threshold < 0.0f)
        lock_threshold = g.IOMouseDragThreshold;
    return g.IOMouseDragMaxDistanceSqr[button] >= lock_threshold * lock_threshold;
}
