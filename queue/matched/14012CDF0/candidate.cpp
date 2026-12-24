extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern char g_0000000141DCF2EF;   // 0x0000000141DCF2EF
extern int g_0000000141DD2398;   // 0x0000000141DD2398
extern int g_0000000141E9ACD0;   // 0x0000000141E9ACD0
// iblis: differs this function reads the dword just past the static slot table, not a slot
struct UI { char pad[0xd9]; bool bActive; };
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
// The slot table constructor; the build calls it with no arguments, since the table is at a fixed address.
void sub_0000000140135760();   // 0x0000000140135760
struct Slot_14012CDF0 { ~Slot_14012CDF0(); unsigned char pad[0x1c8]; };   // 0x0000000140135B60
struct Tail_14012CDF0 { ~Tail_14012CDF0(); unsigned char pad[8]; };   // 0x0000000140077120
struct Static_14012CDF0
{
    Static_14012CDF0() { sub_0000000140135760(); }
    Slot_14012CDF0 aSlots[8];
    int nCount;
    int aPad[3];
    Tail_14012CDF0 tTail;
};
// 0x000000014012CDF0
void sub_000000014012CDF0()
{
    if (g_0000000141DCF25F)
    {
        static Static_14012CDF0 s_tInit;
        if (g_0000000141E9ACD0 || !g_0000000141E076A8 || !g_0000000141E076A8->bActive)
            return;
    }
    g_0000000141DCF2EF = 0;
    g_0000000141DD2398 = g_0000000141DD2398 == 0;
}
