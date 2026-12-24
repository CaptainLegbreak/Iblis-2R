struct IRefCounted
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

// 0x00000001409EDBC0
void sub_00000001409EDBC0(void* pThis, IRefCounted* pFirst, IRefCounted* pSecond)
{
    if (pFirst)
        pFirst->Release();
    if (pSecond)
        pSecond->Release();
}
