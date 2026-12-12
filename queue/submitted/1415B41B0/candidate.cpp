// Destroys an optional global object: if its engaged flag is set, call the first virtual (destructor, no delete), then clear the flag.
struct Unk1415B41B0 { void (**pVtbl)(Unk1415B41B0*, unsigned int); };
extern Unk1415B41B0 g_0000000141F95BF0;   // 0x0000000141F95BF0
extern bool g_0000000141F96108;   // 0x0000000141F96108

// 0x00000001415B41B0
void sub_00000001415B41B0()
{
    if (g_0000000141F96108)
        g_0000000141F95BF0.pVtbl[0](&g_0000000141F95BF0, 0);
    g_0000000141F96108 = false;
}
