// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_0000000141481F80();   // 0x0000000141481F80
extern InitNode g_0000000141DCE800;   // 0x0000000141DCE800
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005C230
void sub_000000014005C230()
{
    g_0000000141DCE800.pfnInit = sub_0000000141481F80;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCE800;
}
