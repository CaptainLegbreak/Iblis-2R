// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_000000014142C870();   // 0x000000014142C870
extern InitNode g_0000000141EBD8A8;   // 0x0000000141EBD8A8
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005B550
void sub_000000014005B550()
{
    g_0000000141EBD8A8.pfnInit = sub_000000014142C870;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBD8A8;
}
