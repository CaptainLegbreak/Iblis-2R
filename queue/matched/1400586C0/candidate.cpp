// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_00000001411B68B0();   // 0x00000001411B68B0
extern InitNode g_0000000141EBC840;   // 0x0000000141EBC840
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x00000001400586C0
void sub_00000001400586C0()
{
    g_0000000141EBC840.pfnInit = sub_00000001411B68B0;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBC840;
}
