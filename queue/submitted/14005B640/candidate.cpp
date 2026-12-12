// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_0000000141430050();   // 0x0000000141430050
extern InitNode g_0000000141EBD8E0;   // 0x0000000141EBD8E0
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005B640
void sub_000000014005B640()
{
    g_0000000141EBD8E0.pfnInit = sub_0000000141430050;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBD8E0;
}
