// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_000000014141C670();   // 0x000000014141C670
extern InitNode g_0000000141EBD7E0;   // 0x0000000141EBD7E0
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005B190
void sub_000000014005B190()
{
    g_0000000141EBD7E0.pfnInit = sub_000000014141C670;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBD7E0;
}
