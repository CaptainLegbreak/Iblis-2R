// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_0000000141173F50();   // 0x0000000141173F50
extern InitNode g_0000000141EBC7F0;   // 0x0000000141EBC7F0
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140058530
void sub_0000000140058530()
{
    g_0000000141EBC7F0.pfnInit = sub_0000000141173F50;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBC7F0;
}
