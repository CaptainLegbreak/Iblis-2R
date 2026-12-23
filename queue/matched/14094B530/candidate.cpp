extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern char g_000000014175CDB0[];   // 0x000000014175CDB0
struct sub_000000014094B530_Copy { const void* pVTable; unsigned char nValue; };

// 0x000000014094B530
sub_000000014094B530_Copy* sub_000000014094B530(char* pThis, sub_000000014094B530_Copy* pOut)
{
    pOut->pVTable = (const char*)g_0000000141717B20;
    pOut->nValue = *(unsigned char*)(pThis + 8);
    pOut->pVTable = g_000000014175CDB0;
    return pOut;
}
