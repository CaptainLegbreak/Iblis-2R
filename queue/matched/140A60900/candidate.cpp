struct IRefCounted
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

// 0x0000000140A60900
void sub_0000000140A60900(void* pThis, IRefCounted* pFirst, IRefCounted* pSecond)
{
    if (pFirst)
        pFirst->Release();
    if (pSecond)
        pSecond->Release();
}
