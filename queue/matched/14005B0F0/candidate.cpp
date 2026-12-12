// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_000000014141A870();   // 0x000000014141A870
extern InitNode g_0000000141EBD7B8;   // 0x0000000141EBD7B8
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005B0F0
void sub_000000014005B0F0()
{
    g_0000000141EBD7B8.pfnInit = sub_000000014141A870;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBD7B8;
}
