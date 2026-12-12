// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_0000000141250850();   // 0x0000000141250850
extern InitNode g_0000000141EBCCB8;   // 0x0000000141EBCCB8
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x00000001400591D0
void sub_00000001400591D0()
{
    g_0000000141EBCCB8.pfnInit = sub_0000000141250850;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBCCB8;
}
