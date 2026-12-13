// Destroys an optional global object: if its engaged flag is set, call the first virtual (destructor, no delete), then clear the flag.
struct Unk1415B6460 { void (**pVtbl)(Unk1415B6460*, unsigned int); };
extern Unk1415B6460 g_0000000141F9BFF0;   // 0x0000000141F9BFF0
extern bool g_0000000141F9C000;   // 0x0000000141F9C000

// 0x00000001415B6460
void sub_00000001415B6460()
{
    if (g_0000000141F9C000)
        g_0000000141F9BFF0.pVtbl[0](&g_0000000141F9BFF0, 0);
    g_0000000141F9C000 = false;
}
