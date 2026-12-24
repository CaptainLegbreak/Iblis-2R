struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140533E80
{
    char aData[0x138];
};

struct Array_140534E70
{
    Element_140533E80* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
    char pad18[0x288 - 0x18];
    bool bFlag;                             // 0x288
};

void sub_00000001405487D0(Element_140533E80* pBegin, Element_140533E80* pEnd);   // 0x00000001405487D0
void sub_0000000140534E70(Array_140534E70* pThis, Array_140534E70* pOther);   // 0x0000000140534E70

// Copy assignment: releases the current elements and storage, copies the other's, then the flag.
// 0x0000000140533E80
Array_140534E70* sub_0000000140533E80(Array_140534E70* pThis, const Array_140534E70* pOther)
{
    if (pThis != pOther)
    {
        sub_00000001405487D0(pThis->pData, pThis->pData + pThis->nCount);
        if (pThis->nHandle >= 0)
        {
            void* pMemory = pThis->pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pThis->pData = 0;
        }
        sub_0000000140534E70(pThis, (Array_140534E70*)pOther);
    }
    pThis->bFlag = pOther->bFlag;
    return pThis;
}
