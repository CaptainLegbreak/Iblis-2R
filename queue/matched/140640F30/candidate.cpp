// An int that may be unset; copying it copies the value only when it is set.
struct OptionalInt_140640F30
{
    int nValue;                             // 0x00
    bool bHas;                              // 0x04
    OptionalInt_140640F30(const OptionalInt_140640F30& tOther) : bHas(tOther.bHas)
    {
        if (bHas)
            nValue = tOther.nValue;
    }
};

struct Widget_140640F30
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
    OptionalInt_140640F30 tSelected;           // 0x118

    float sub_00000001406424C0();                                   // 0x00000001406424C0
    void sub_0000000140640950(float fScroll);                       // 0x0000000140640950
    void sub_00000001406420D0(int nIndex, bool bNotify, int nMode); // 0x00000001406420D0
    void sub_0000000140640F30();
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_140640F30(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Rebuilds every item, puts the scroll position back and re-selects the item that was selected, if it still exists.
// 0x0000000140640F30
void Widget_140640F30::sub_0000000140640F30()
{
    DroppedBuffer_140640F30(3);
    int nCount = GetItemCount();
    OptionalInt_140640F30 tSelected = this->tSelected;
    float fScroll = sub_00000001406424C0();
    BeginRefresh();
    for (int i = 0; i < nCount; ++i)
        RefreshItem(i);
    sub_0000000140640950(fScroll);
    if (tSelected.bHas && tSelected.nValue >= 0 && tSelected.nValue < nCount)
        sub_00000001406420D0(tSelected.nValue, true, 2);
}
