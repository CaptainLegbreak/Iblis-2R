struct sub_0000000140A03160_Slot
{
    char _00[0x30];
};
struct sub_0000000140A03160_Owner
{
    void* pContext;
    int nBusy;
    char _0C[0x0C];
    sub_0000000140A03160_Slot slots[2];
};

int sub_0000000140A02D40(sub_0000000140A03160_Slot* pSlot, int nValue, void* pContext);   // 0x0000000140A02D40

// 0x0000000140A03160
int sub_0000000140A03160(sub_0000000140A03160_Owner* pOwner, int nValue)
{
    int nResult = pOwner->nBusy;
    if (nResult == 0)
    {
        void* pContext = pOwner->pContext;
        sub_0000000140A03160_Slot* pSlot = pOwner->slots;
        nResult = sub_0000000140A02D40(pSlot, nValue, pContext);
        if (!nResult)
            nResult = sub_0000000140A02D40(pSlot + 1, nValue, pContext);
    }
    return nResult;
}
