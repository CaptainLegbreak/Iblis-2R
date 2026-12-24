// Destroys an optional global object: if its engaged flag is set, call the first virtual (destructor, no delete), then clear the flag.
struct Unk141525A30 { void (**pVtbl)(Unk141525A30*, unsigned int); };
extern Unk141525A30 g_0000000141EA67E0;   // 0x0000000141EA67E0
extern bool g_0000000141EA6CF8;   // 0x0000000141EA6CF8

// 0x0000000141525A30
void sub_0000000141525A30()
{
    if (g_0000000141EA6CF8)
        g_0000000141EA67E0.pVtbl[0](&g_0000000141EA67E0, 0);
    g_0000000141EA6CF8 = false;
}
