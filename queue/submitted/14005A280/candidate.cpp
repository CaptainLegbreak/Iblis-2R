// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_00000001412BF350();   // 0x00000001412BF350
extern InitNode g_0000000141EBD440;   // 0x0000000141EBD440
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005A280
void sub_000000014005A280()
{
    g_0000000141EBD440.pfnInit = sub_00000001412BF350;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBD440;
}
