struct IBuffer_140FF47B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Begin(float fValue);       // 0x20
    virtual void Slot5();
    virtual void End();                     // 0x30
};

struct Source_140FF47B0
{
    char unk0x00[0x28];
    void* pData;                            // 0x28
    int nCount;                             // 0x30
};

struct Swapper_140FF47B0
{
    char unk0x00[0x18];
    Source_140FF47B0* pSource;              // 0x18
    void* pTarget;                          // 0x20
    IBuffer_140FF47B0* pFront;              // 0x28
    IBuffer_140FF47B0* pBack;               // 0x30
};

// When there is data and both buffers and a target exist: swaps the front and back buffers, ends the old front, and begins the new back with the value.
// 0x0000000140FF47B0
void sub_0000000140FF47B0(Swapper_140FF47B0* pThis, float fValue)
{
    if (pThis->pSource->pData && pThis->pSource->nCount && pThis->pFront && pThis->pBack && pThis->pTarget)
    {
        IBuffer_140FF47B0* pOld = pThis->pFront;
        pThis->pFront = pThis->pBack;
        pThis->pBack = pOld;
        pOld->End();
        pThis->pBack->Begin(fValue);
    }
}
