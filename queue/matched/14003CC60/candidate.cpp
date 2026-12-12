// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_0000000140749F00();   // 0x0000000140749F00
extern InitNode g_0000000141E29650;   // 0x0000000141E29650
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014003CC60
void sub_000000014003CC60()
{
    g_0000000141E29650.pfnInit = sub_0000000140749F00;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141E29650;
}
