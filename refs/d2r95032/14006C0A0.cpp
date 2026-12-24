extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const char g_0000000141717B70[];   // 0x0000000141717B70
struct sub_000000014006C0A0_Copy { const void* pVTable; unsigned char nValue; };

// 0x000000014006C0A0
sub_000000014006C0A0_Copy* sub_000000014006C0A0(char* pThis, sub_000000014006C0A0_Copy* pOut)
{
    pOut->pVTable = (const char*)g_0000000141717B20;
    pOut->nValue = *(unsigned char*)(pThis + 8);
    pOut->pVTable = g_0000000141717B70;
    return pOut;
}
