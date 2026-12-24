// Destroys an optional global object: if its engaged flag is set, call the first virtual (destructor, no delete), then clear the flag.
struct Unk14152B270 { void (**pVtbl)(Unk14152B270*, unsigned int); };
extern Unk14152B270 g_0000000141F784F8;   // 0x0000000141F784F8
extern bool g_0000000141F78508;   // 0x0000000141F78508

// 0x000000014152B270
void sub_000000014152B270()
{
    if (g_0000000141F78508)
        g_0000000141F784F8.pVtbl[0](&g_0000000141F784F8, 0);
    g_0000000141F78508 = false;
}
