extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern char g_0000000141EBE5C7;   // 0x0000000141EBE5C7
extern int g_0000000141EC1670;   // 0x0000000141EC1670
extern int g_0000000141F8A0E0;   // 0x0000000141F8A0E0
// iblis: differs this function reads the dword just past the static slot table, not a slot
struct UI { char pad[0xd9]; bool bActive; };
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
// The slot table constructor; the build calls it with no arguments, since the table is at a fixed address.
void sub_00000001401619A0();   // 0x00000001401619A0
struct Slot_140157DD0 { ~Slot_140157DD0(); unsigned char pad[0x1c8]; };   // 0x0000000140161DA0
struct Tail_140157DD0 { ~Tail_140157DD0(); unsigned char pad[8]; };   // 0x0000000140085E30
struct Static_140157DD0
{
    Static_140157DD0() { sub_00000001401619A0(); }
    Slot_140157DD0 aSlots[8];
    int nCount;
    int aPad[3];
    Tail_140157DD0 tTail;
};
// 0x0000000140157DD0
void sub_0000000140157DD0()
{
    if (g_0000000141EBE4B7)
    {
        static Static_140157DD0 s_tInit;
        if (g_0000000141F8A0E0 || !g_0000000141EF6910 || !g_0000000141EF6910->bActive)
            return;
    }
    g_0000000141EBE5C7 = 0;
    g_0000000141EC1670 = g_0000000141EC1670 == 0;
}
