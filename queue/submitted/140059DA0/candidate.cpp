// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_00000001412AFD30();   // 0x00000001412AFD30
extern InitNode g_0000000141EBD158;   // 0x0000000141EBD158
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140059DA0
void sub_0000000140059DA0()
{
    g_0000000141EBD158.pfnInit = sub_00000001412AFD30;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBD158;
}
