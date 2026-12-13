typedef void (*GuardCheck_00000001415DD258)(void*);
extern GuardCheck_00000001415DD258 g_00000001415DD258;   // 0x00000001415DD258

typedef int (*Entry_1415390A0)(int nValue, void* pFirst, void* pSecond);
extern Entry_1415390A0 g_0000000141D3AA78;   // 0x0000000141D3AA78

// 0x00000001415390A0
int sub_00000001415390A0(int nValue, void* pFirst, void* pSecond)
{
    Entry_1415390A0 pEntry = g_0000000141D3AA78;
    if (!pEntry)
    {
        return 0xBAD00007;
    }
    g_00000001415DD258((void*)pEntry);
    return pEntry(nValue, pFirst, pSecond);
}
