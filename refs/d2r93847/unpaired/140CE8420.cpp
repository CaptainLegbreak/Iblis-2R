// Dear ImGui (GImGui 0x1434F0E50): closes what is open (0x140CE7F00 unless flag bit 0 at +0x1FA0 is set; 0x140CE71B0
// when the id at +0x1FC4 is -1) and clears the byte at +0x1F9D.

struct ImGuiContext
{
    char _unk0x0000[0x1F9D];
    bool b1F9D;                                      // +0x1F9D
    char _unk0x1F9E[0x2];
    unsigned char nFlags1FA0;                        // +0x1FA0
    char _unk0x1FA1[0x23];
    int n1FC4;                                       // +0x1FC4
};

extern ImGuiContext* GImGui_00000001434F0E50;   // 0x00000001434F0E50
void sub_0000000140CE7F00();   // 0x0000000140CE7F00
void sub_0000000140CE71B0();   // 0x0000000140CE71B0

// 0x0000000140CE8420
void sub_0000000140CE8420()
{
    ImGuiContext& g = *GImGui_00000001434F0E50;
    if (!(g.nFlags1FA0 & 1))
    {
        sub_0000000140CE7F00();
    }
    if (g.n1FC4 == -1)
    {
        sub_0000000140CE71B0();
    }
    g.b1F9D = false;
}
