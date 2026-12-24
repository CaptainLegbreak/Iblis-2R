extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const char g_0000000141717AE8[];   // 0x0000000141717AE8
struct sub_000000014006C360_Copy { const void* pVTable; unsigned char nValue; };

// 0x000000014006C360
sub_000000014006C360_Copy* sub_000000014006C360(char* pThis, sub_000000014006C360_Copy* pOut)
{
    pOut->pVTable = (const char*)g_0000000141717B20;
    pOut->nValue = *(unsigned char*)(pThis + 8);
    pOut->pVTable = g_0000000141717AE8;
    return pOut;
}
