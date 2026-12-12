// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_0000000141406AB0();   // 0x0000000141406AB0
extern InitNode g_0000000141EBD768;   // 0x0000000141EBD768
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005AF60
void sub_000000014005AF60()
{
    g_0000000141EBD768.pfnInit = sub_0000000141406AB0;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBD768;
}
