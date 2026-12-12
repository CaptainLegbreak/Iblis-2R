// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_0000000140743B00();   // 0x0000000140743B00
extern InitNode g_0000000141E29608;   // 0x0000000141E29608
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014003CB20
void sub_000000014003CB20()
{
    g_0000000141E29608.pfnInit = sub_0000000140743B00;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141E29608;
}
