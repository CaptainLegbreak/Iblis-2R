// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_00000001413A41A0();   // 0x00000001413A41A0
extern InitNode g_0000000141DCE628;   // 0x0000000141DCE628
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005B750
void sub_000000014005B750()
{
    g_0000000141DCE628.pfnInit = sub_00000001413A41A0;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCE628;
}
