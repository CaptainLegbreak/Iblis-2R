// A child that takes the same range (only slot 13 is used here).
struct IRangeChild_140DB15D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual int SetRange(float fMin, float fMax);
};

// The owner: its range and the children it passes the range on to.
struct RangeOwner_140DB15D0
{
    char pad000[0x84];
    float fMin;                             // 0x084
    float fMax;                             // 0x088
    char pad08C[0x5C];
    int nChildren;                          // 0x0E8
    char pad0EC[4];
    IRangeChild_140DB15D0* aChildren[1];    // 0x0F0
};

// Sets the range and passes it on to every child; returns 0x25 when the range is negative or reversed.
// 0x0000000140DB15D0
int sub_0000000140DB15D0(RangeOwner_140DB15D0* pThis, float fMin, float fMax)
{
    if (fMin < 0.0f || fMax < 0.0f || fMin > fMax)
        return 0x25;
    pThis->fMin = fMin;
    pThis->fMax = fMax;
    for (int i = 0; i < pThis->nChildren; i++)
        pThis->aChildren[i]->SetRange(fMin, fMax);
    return 0;
}
