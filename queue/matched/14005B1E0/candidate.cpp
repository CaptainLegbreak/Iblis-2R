// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_000000014141E560();   // 0x000000014141E560
extern InitNode g_0000000141EBD7F0;   // 0x0000000141EBD7F0
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005B1E0
void sub_000000014005B1E0()
{
    g_0000000141EBD7F0.pfnInit = sub_000000014141E560;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBD7F0;
}
