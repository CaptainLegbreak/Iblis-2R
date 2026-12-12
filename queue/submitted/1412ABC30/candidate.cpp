void sub_00000001412ABBA0(void* pFirst, void* pSecond);   // 0x00000001412ABBA0
void sub_00000001412ABCC0();   // 0x00000001412ABCC0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A6A0B0(void* pContext, void* pFirst, void* pSecond);   // 0x0000000140A6A0B0

extern void* g_0000000141E104C0;   // 0x0000000141E104C0
extern void* g_0000000141F67D68;   // 0x0000000141F67D68

// Makes sure the shared instance exists, then registers it with the current context.
// 0x00000001412ABC30
void sub_00000001412ABC30(void* pFirst, void* pSecond)
{
    sub_00000001412ABBA0(pFirst, pSecond);
    void* pInstance = g_0000000141E104C0;
    if (pInstance == nullptr)
    {
        sub_00000001412ABCC0();
        pInstance = g_0000000141E104C0;
    }
    void* pGlobal = g_0000000141F67D68;
    void* pContext = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pContext, pGlobal, pInstance);
}
