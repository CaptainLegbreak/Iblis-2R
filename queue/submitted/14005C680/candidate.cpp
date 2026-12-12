// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_000000014152C090();   // 0x000000014152C090
extern InitNode g_0000000141EBE578;   // 0x0000000141EBE578
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005C680
void sub_000000014005C680()
{
    g_0000000141EBE578.pfnInit = sub_000000014152C090;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBE578;
}
