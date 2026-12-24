// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_0000000140A1B980();   // 0x0000000140A1B980
extern InitNode g_0000000141D64378;   // 0x0000000141D64378
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x00000001400455D0
void sub_00000001400455D0()
{
    g_0000000141D64378.pfnInit = sub_0000000140A1B980;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141D64378;
}
