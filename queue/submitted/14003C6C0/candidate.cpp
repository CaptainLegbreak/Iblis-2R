// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_000000014072B9D0();   // 0x000000014072B9D0
extern InitNode g_0000000141E29520;   // 0x0000000141E29520
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014003C6C0
void sub_000000014003C6C0()
{
    g_0000000141E29520.pfnInit = sub_000000014072B9D0;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141E29520;
}
