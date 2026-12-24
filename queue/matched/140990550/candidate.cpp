struct sub_0000000140990550_Slot
{
    char _00[0x30];
};
struct sub_0000000140990550_Owner
{
    void* pContext;
    int nBusy;
    char _0C[0x0C];
    sub_0000000140990550_Slot slots[2];
};

int sub_0000000140990130(sub_0000000140990550_Slot* pSlot, int nValue, void* pContext);   // 0x0000000140990130

// 0x0000000140990550
int sub_0000000140990550(sub_0000000140990550_Owner* pOwner, int nValue)
{
    int nResult = pOwner->nBusy;
    if (nResult == 0)
    {
        void* pContext = pOwner->pContext;
        sub_0000000140990550_Slot* pSlot = pOwner->slots;
        nResult = sub_0000000140990130(pSlot, nValue, pContext);
        if (!nResult)
            nResult = sub_0000000140990130(pSlot + 1, nValue, pContext);
    }
    return nResult;
}
