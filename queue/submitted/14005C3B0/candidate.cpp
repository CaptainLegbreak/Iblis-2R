// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_000000014151CE00();   // 0x000000014151CE00
extern InitNode g_0000000141EBE4E8;   // 0x0000000141EBE4E8
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005C3B0
void sub_000000014005C3B0()
{
    g_0000000141EBE4E8.pfnInit = sub_000000014151CE00;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBE4E8;
}
