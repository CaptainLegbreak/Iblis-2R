// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_0000000141361430();   // 0x0000000141361430
extern InitNode g_0000000141DCE418;   // 0x0000000141DCE418
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005ADA0
void sub_000000014005ADA0()
{
    g_0000000141DCE418.pfnInit = sub_0000000141361430;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCE418;
}
