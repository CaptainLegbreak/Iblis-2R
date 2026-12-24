// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_000000014149C450();   // 0x000000014149C450
extern InitNode g_0000000141DCF290;   // 0x0000000141DCF290
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005C6A0
void sub_000000014005C6A0()
{
    g_0000000141DCF290.pfnInit = sub_000000014149C450;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCF290;
}
