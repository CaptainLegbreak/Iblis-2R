// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void sub_000000014119BDC0();   // 0x000000014119BDC0
extern InitNode g_0000000141EBC820;   // 0x0000000141EBC820
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140058620
void sub_0000000140058620()
{
    g_0000000141EBC820.pfnInit = sub_000000014119BDC0;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBC820;
}
