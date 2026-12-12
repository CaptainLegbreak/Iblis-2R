// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_0000000140D74790();   // 0x0000000140D74790
extern InitNode g_0000000141EB09E0;   // 0x0000000141EB09E0
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x00000001400565D0
void sub_00000001400565D0()
{
    g_0000000141EB09E0.pfnInit = sub_0000000140D74790;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EB09E0;
}
