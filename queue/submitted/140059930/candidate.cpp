// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_0000000141296770();   // 0x0000000141296770
extern InitNode g_0000000141EBCF98;   // 0x0000000141EBCF98
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140059930
void sub_0000000140059930()
{
    g_0000000141EBCF98.pfnInit = sub_0000000141296770;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBCF98;
}
