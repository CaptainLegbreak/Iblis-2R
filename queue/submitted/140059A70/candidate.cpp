// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_00000001412A44F0();   // 0x00000001412A44F0
extern InitNode g_0000000141EBCFD8;   // 0x0000000141EBCFD8
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140059A70
void sub_0000000140059A70()
{
    g_0000000141EBCFD8.pfnInit = sub_00000001412A44F0;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBCFD8;
}
