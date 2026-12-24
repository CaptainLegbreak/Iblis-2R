// Copy-assigns the buffer holder: frees its own heap buffer (when it owns one), copies the other's contents, then the trailing field.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Array_140510AA0
{
    void* pData;                                // 0x00
    char aUnk08[0x08];
    long long nCapacity;                        // 0x10
    char aUnk18[0x68 - 0x18];
    int nValue;                                 // 0x68
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_0000000140510AA0(Array_140510AA0* pThis, Array_140510AA0* pOther);   // 0x0000000140510AA0

// 0x000000014050E9E0
Array_140510AA0* sub_000000014050E9E0(Array_140510AA0* pThis, const Array_140510AA0* pOther)
{
    if (pThis != pOther)
    {
        if (pThis->nCapacity >= 0)
        {
            void* pData = pThis->pData;
            sub_0000000140B3AC60()->Free(pData);
            pThis->pData = nullptr;
        }
        sub_0000000140510AA0(pThis, (Array_140510AA0*)pOther);
    }
    pThis->nValue = pOther->nValue;
    return pThis;
}
