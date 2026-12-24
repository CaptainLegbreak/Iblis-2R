// Destroys an optional global object: if its engaged flag is set, call the first virtual (destructor, no delete), then clear the flag.
struct Unk141527CE0 { void (**pVtbl)(Unk141527CE0*, unsigned int); };
extern Unk141527CE0 g_0000000141EACBE0;   // 0x0000000141EACBE0
extern bool g_0000000141EACBF0;   // 0x0000000141EACBF0

// 0x0000000141527CE0
void sub_0000000141527CE0()
{
    if (g_0000000141EACBF0)
        g_0000000141EACBE0.pVtbl[0](&g_0000000141EACBE0, 0);
    g_0000000141EACBF0 = false;
}
