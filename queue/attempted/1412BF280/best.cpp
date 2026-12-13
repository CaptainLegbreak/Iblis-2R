void sub_00000001412BF1F0(void* pFirst, void* pSecond);   // 0x00000001412BF1F0
void sub_00000001412BF350();   // 0x00000001412BF350
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A6A0B0(void* pContext, void* pFirst, void* pSecond);   // 0x0000000140A6A0B0

extern void* g_0000000141E10560;   // 0x0000000141E10560
extern void* g_0000000141F67EC8;   // 0x0000000141F67EC8

// Makes sure the shared instance exists, then registers it with the current context.
// 0x00000001412BF280
void sub_00000001412BF280(void* pFirst, void* pSecond)
{
    sub_00000001412BF1F0(pFirst, pSecond);
    void* pInstance = g_0000000141E10560;
    if (pInstance == nullptr)
    {
        sub_00000001412BF350();
        pInstance = g_0000000141E10560;
    }
    void* pGlobal = g_0000000141F67EC8;
    void* pContext = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pContext, pGlobal, pInstance);
}
