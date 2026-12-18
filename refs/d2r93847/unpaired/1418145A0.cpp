// 1 unless the +0x70 handler exists and its slot 6 (called with the two arguments and 1) returns 0. Written from
// the disassembly.

struct sub_00000001418145A0_Handler;

struct sub_00000001418145A0_HandlerVTable
{
    void* aUnknown[6];
    int (*pfHandle)(sub_00000001418145A0_Handler* pThis, void* pFirst, void* pSecond, int nFlag);   // +0x30
};

struct sub_00000001418145A0_Handler
{
    const sub_00000001418145A0_HandlerVTable* pVTable;
};

struct sub_00000001418145A0_Self
{
    char _unk0x00[0x70];
    sub_00000001418145A0_Handler* pHandler;          // +0x70
};

// 0x00000001418145A0
int sub_00000001418145A0(sub_00000001418145A0_Self* pSelf, void* pFirst, void* pSecond)
{
    if (pSelf->pHandler && !pSelf->pHandler->pVTable->pfHandle(pSelf->pHandler, pFirst, pSecond, 1))
    {
        return 0;
    }

    return 1;
}
