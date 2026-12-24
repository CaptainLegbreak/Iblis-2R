// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_000000014123F8B0();   // 0x000000014123F8B0
extern InitNode g_0000000141DCE178;   // 0x0000000141DCE178
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005A3B0
void sub_000000014005A3B0()
{
    g_0000000141DCE178.pfnInit = sub_000000014123F8B0;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCE178;
}
