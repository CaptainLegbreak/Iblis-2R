// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_0000000140A956B0();   // 0x0000000140A956B0
extern InitNode g_0000000141E53720;   // 0x0000000141E53720
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140045680
void sub_0000000140045680()
{
    g_0000000141E53720.pfnInit = sub_0000000140A956B0;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141E53720;
}
