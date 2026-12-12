extern const char g_0000000141717548[];   // 0x0000000141717548
extern const char g_000000014178C878[];   // 0x000000014178C878
struct sub_0000000140C10B30_Copy { const void* pVTable; int nValue; };

// 0x0000000140C10B30
sub_0000000140C10B30_Copy* sub_0000000140C10B30(char* pThis, sub_0000000140C10B30_Copy* pOut)
{
    pOut->pVTable = g_0000000141717548;
    pOut->nValue = *(int*)(pThis + 8);
    pOut->pVTable = g_000000014178C878;
    return pOut;
}
