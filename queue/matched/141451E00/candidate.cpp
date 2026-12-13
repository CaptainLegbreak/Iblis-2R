struct Unk141451E00Inner
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* pArg1, void* pArg2, void* pArg3);
};

struct Unk141451E00
{
    char unk0x00[0x08];
    Unk141451E00Inner* pInner;              // 0x08
};

// 0x0000000141451E00
void* sub_0000000141451E00(Unk141451E00* pThis, void* pKey, void* pResult)
{
    pThis->pInner->Slot5(pKey, pKey, pResult);
    return pResult;
}
