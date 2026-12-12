// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_000000014151A3B0();   // 0x000000014151A3B0
extern InitNode g_0000000141EBE4C8;   // 0x0000000141EBE4C8
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005C310
void sub_000000014005C310()
{
    g_0000000141EBE4C8.pfnInit = sub_000000014151A3B0;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBE4C8;
}
