// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_00000001411F98D0();   // 0x00000001411F98D0
extern InitNode g_0000000141EBC8C0;   // 0x0000000141EBC8C0
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140058940
void sub_0000000140058940()
{
    g_0000000141EBC8C0.pfnInit = sub_00000001411F98D0;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBC8C0;
}
