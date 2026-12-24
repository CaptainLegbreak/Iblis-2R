struct Unk1413C37C0Inner
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* pArg1, void* pArg2, void* pArg3);
};

struct Unk1413C37C0
{
    char unk0x00[0x08];
    Unk1413C37C0Inner* pInner;              // 0x08
};

// 0x00000001413C37C0
void* sub_00000001413C37C0(Unk1413C37C0* pThis, void* pKey, void* pResult)
{
    pThis->pInner->Slot5(pKey, pKey, pResult);
    return pResult;
}
