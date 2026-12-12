extern void* const g_0000000141717B20[];   // 0x0000000141717B20
extern void* const g_000000014173B148[];   // 0x000000014173B148

void sub_00000001405BEB00(void* pDest, const void* pSource);   // 0x00000001405BEB00

struct sub_00000001405F7D80_Object
{
    void* const* pVTable;   // +0x00
    char tMember[0x08];     // +0x08
};

// 0x00000001405F7D80
sub_00000001405F7D80_Object* sub_00000001405F7D80(const sub_00000001405F7D80_Object* pSource, sub_00000001405F7D80_Object* pResult)
{
    pResult->pVTable = g_0000000141717B20;
    sub_00000001405BEB00(pResult->tMember, pSource->tMember);
    pResult->pVTable = g_000000014173B148;
    return pResult;
}
