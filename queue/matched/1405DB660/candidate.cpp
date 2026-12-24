struct Unk1405DB660Inner
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual int Slot6();
};

struct Unk1405DB660
{
    Unk1405DB660Inner* pInner;              // 0x00
};

// 0x00000001405DB660
bool sub_00000001405DB660(Unk1405DB660* pThis, int* pValue)
{
    *pValue = pThis->pInner->Slot6();
    return true;
}
