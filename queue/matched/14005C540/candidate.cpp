// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_0000000141523D40();   // 0x0000000141523D40
extern InitNode g_0000000141EBE538;   // 0x0000000141EBE538
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005C540
void sub_000000014005C540()
{
    g_0000000141EBE538.pfnInit = sub_0000000141523D40;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBE538;
}
