// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_0000000140D73940();   // 0x0000000140D73940
extern InitNode g_0000000141EB09D0;   // 0x0000000141EB09D0
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140056580
void sub_0000000140056580()
{
    g_0000000141EB09D0.pfnInit = sub_0000000140D73940;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EB09D0;
}
