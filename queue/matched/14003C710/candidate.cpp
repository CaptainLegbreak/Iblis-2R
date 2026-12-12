// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_000000014072CFD0();   // 0x000000014072CFD0
extern InitNode g_0000000141E29530;   // 0x0000000141E29530
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014003C710
void sub_000000014003C710()
{
    g_0000000141E29530.pfnInit = sub_000000014072CFD0;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141E29530;
}
