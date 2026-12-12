struct Unk14064AE10Inner
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual int Slot6();
};

struct Unk14064AE10
{
    Unk14064AE10Inner* pInner;              // 0x00
};

// 0x000000014064AE10
bool sub_000000014064AE10(Unk14064AE10* pThis, int* pValue)
{
    *pValue = pThis->pInner->Slot6();
    return true;
}
