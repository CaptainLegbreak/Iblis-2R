// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_00000001413C5290();   // 0x00000001413C5290
extern InitNode g_0000000141EBD6A8;   // 0x0000000141EBD6A8
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005ABF0
void sub_000000014005ABF0()
{
    g_0000000141EBD6A8.pfnInit = sub_00000001413C5290;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBD6A8;
}
