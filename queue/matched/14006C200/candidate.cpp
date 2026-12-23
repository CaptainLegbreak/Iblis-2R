extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const char g_00000001417179B8[];   // 0x00000001417179B8
struct sub_000000014006C200_Copy { const void* pVTable; unsigned char nValue; };

// 0x000000014006C200
sub_000000014006C200_Copy* sub_000000014006C200(char* pThis, sub_000000014006C200_Copy* pOut)
{
    pOut->pVTable = (const char*)g_0000000141717B20;
    pOut->nValue = *(unsigned char*)(pThis + 8);
    pOut->pVTable = g_00000001417179B8;
    return pOut;
}
