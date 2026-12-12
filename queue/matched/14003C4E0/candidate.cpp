// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_0000000140720090();   // 0x0000000140720090
extern InitNode g_0000000141E294B8;   // 0x0000000141E294B8
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014003C4E0
void sub_000000014003C4E0()
{
    g_0000000141E294B8.pfnInit = sub_0000000140720090;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141E294B8;
}
