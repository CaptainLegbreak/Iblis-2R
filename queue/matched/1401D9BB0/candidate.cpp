struct Obj {
    char pad[0x459];
    bool b459;
    char pad2[0x580 - 0x45A];
    void* p580;
    void* p588;
    char pad3[0x18];
    char sub5a8[8];
};
struct DualPanel : Obj {
    char gap[72];
    void* secondSource;
    void* secondEntry;
    char space[32];
    char secondBuffer[8];
};
void sub_00000001405F42B0(void* pBuffer, void* pSource, void* pExtra); // 0x00000001405F42B0

// 0x00000001401D9BB0
void sub_00000001401D9BB0(DualPanel* panel)
{
    if (panel->secondEntry)
        sub_00000001405F42B0(panel->secondBuffer, panel->secondSource, nullptr);
    panel->b459 = false;
    if (panel->p588)
        sub_00000001405F42B0(panel->sub5a8, panel->p580, nullptr);
}
