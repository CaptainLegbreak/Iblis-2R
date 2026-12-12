// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_000000014126A2D0();   // 0x000000014126A2D0
extern InitNode g_0000000141EBCDD0;   // 0x0000000141EBCDD0
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x00000001400594C0
void sub_00000001400594C0()
{
    g_0000000141EBCDD0.pfnInit = sub_000000014126A2D0;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBCDD0;
}
