// An int that may be unset; copying it copies the value only when it is set.
struct OptionalInt_1406B06F0
{
    int nValue;                             // 0x00
    bool bHas;                              // 0x04
    OptionalInt_1406B06F0(const OptionalInt_1406B06F0& tOther) : bHas(tOther.bHas)
    {
        if (bHas)
            nValue = tOther.nValue;
    }
};

struct Widget_1406B06F0
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18();
    virtual void RefreshItem(int nIndex);   // slot 19 (+0x98)
    virtual void V20(); virtual void V21();
    virtual void BeginRefresh();            // slot 22 (+0xB0)
    virtual void V23();
    virtual int GetItemCount();             // slot 24 (+0xC0)

    char aUnk08[0x118 - 0x08];
    OptionalInt_1406B06F0 tSelected;           // 0x118

    float sub_00000001406B1C80();                                   // 0x00000001406B1C80
    void sub_00000001406B0110(float fScroll);                       // 0x00000001406B0110
    void sub_00000001406B1890(int nIndex, bool bNotify, int nMode); // 0x00000001406B1890
    void sub_00000001406B06F0();
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_1406B06F0(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Rebuilds every item, puts the scroll position back and re-selects the item that was selected, if it still exists.
// 0x00000001406B06F0
void Widget_1406B06F0::sub_00000001406B06F0()
{
    DroppedBuffer_1406B06F0(3);
    int nCount = GetItemCount();
    OptionalInt_1406B06F0 tSelected = this->tSelected;
    float fScroll = sub_00000001406B1C80();
    BeginRefresh();
    for (int i = 0; i < nCount; ++i)
        RefreshItem(i);
    sub_00000001406B0110(fScroll);
    if (tSelected.bHas && tSelected.nValue >= 0 && tSelected.nValue < nCount)
        sub_00000001406B1890(tSelected.nValue, true, 2);
}
