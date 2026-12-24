// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_000000014139CB10();   // 0x000000014139CB10
extern InitNode g_0000000141DCE5C0;   // 0x0000000141DCE5C0
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005B570
void sub_000000014005B570()
{
    g_0000000141DCE5C0.pfnInit = sub_000000014139CB10;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCE5C0;
}
