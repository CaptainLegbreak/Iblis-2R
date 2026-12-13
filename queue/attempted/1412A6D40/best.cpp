void sub_00000001412A6CB0(void* pFirst, void* pSecond);   // 0x00000001412A6CB0
void sub_00000001412A6DD0();   // 0x00000001412A6DD0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A6A0B0(void* pContext, void* pFirst, void* pSecond);   // 0x0000000140A6A0B0

extern void* g_0000000141E10498;   // 0x0000000141E10498
extern void* g_0000000141F67D00;   // 0x0000000141F67D00

// Makes sure the shared instance exists, then registers it with the current context.
// 0x00000001412A6D40
void sub_00000001412A6D40(void* pFirst, void* pSecond)
{
    sub_00000001412A6CB0(pFirst, pSecond);
    void* pInstance = g_0000000141E10498;
    if (pInstance == nullptr)
    {
        sub_00000001412A6DD0();
        pInstance = g_0000000141E10498;
    }
    void* pGlobal = g_0000000141F67D00;
    void* pContext = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pContext, pGlobal, pInstance);
}
