// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_000000014124F880();   // 0x000000014124F880
extern InitNode g_0000000141EBCCA8;   // 0x0000000141EBCCA8
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140059180
void sub_0000000140059180()
{
    g_0000000141EBCCA8.pfnInit = sub_000000014124F880;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBCCA8;
}
