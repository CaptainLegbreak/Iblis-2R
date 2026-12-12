// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_0000000141245310();   // 0x0000000141245310
extern InitNode g_0000000141EBCBE8;   // 0x0000000141EBCBE8
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140059020
void sub_0000000140059020()
{
    g_0000000141EBCBE8.pfnInit = sub_0000000141245310;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBCBE8;
}
