// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_00000001412C3F70();   // 0x00000001412C3F70
extern InitNode g_0000000141EBD538;   // 0x0000000141EBD538
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005A460
void sub_000000014005A460()
{
    g_0000000141EBD538.pfnInit = sub_00000001412C3F70;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBD538;
}
