struct IIndexed_140CD11D0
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
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void GetCount(int* pCount);
    bool IsValidIndex(long long nIndex);
};

// 0x0000000140CD11D0
bool IIndexed_140CD11D0::IsValidIndex(long long nIndex)
{
    int nCount;
    GetCount(&nCount);
    // The index arrives 64-bit (mov rbx,rdx) but only its low int is tested.
    int n = (int)nIndex;
    return n >= 0 && n < nCount;
}
