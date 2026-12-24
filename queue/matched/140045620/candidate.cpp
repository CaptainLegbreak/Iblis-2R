// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_0000000140A34D40();   // 0x0000000140A34D40
extern InitNode g_0000000141D64388;   // 0x0000000141D64388
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140045620
void sub_0000000140045620()
{
    g_0000000141D64388.pfnInit = sub_0000000140A34D40;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141D64388;
}
