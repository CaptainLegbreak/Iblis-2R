struct Unk140BBF450Inner
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual long Slot6(void* pArg1, void* pArg2, void** ppOut);
};

struct Unk140BBF450
{
    char unk0x00[0x10];
    Unk140BBF450Inner* pInner;              // 0x10
};

// 0x0000000140BBF450
long sub_0000000140BBF450(Unk140BBF450* pThis, void* pArg1, void* pArg2, void** ppOut)
{
    if (pThis->pInner)
        return pThis->pInner->Slot6(pArg1, pArg2, ppOut);
    *ppOut = nullptr;
    return 0x8007000E;   // E_OUTOFMEMORY
}
