struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1405A27B0
{
    char aData[0x138];
};

struct Array_1405A37A0
{
    Element_1405A27B0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
    char pad18[0x288 - 0x18];
    bool bFlag;                             // 0x288
};

void sub_00000001405B72A0(Element_1405A27B0* pBegin, Element_1405A27B0* pEnd);   // 0x00000001405B72A0
void sub_00000001405A37A0(Array_1405A37A0* pThis, Array_1405A37A0* pOther);   // 0x00000001405A37A0

// Copy assignment: releases the current elements and storage, copies the other's, then the flag.
// 0x00000001405A27B0
Array_1405A37A0* sub_00000001405A27B0(Array_1405A37A0* pThis, const Array_1405A37A0* pOther)
{
    if (pThis != pOther)
    {
        sub_00000001405B72A0(pThis->pData, pThis->pData + pThis->nCount);
        if (pThis->nHandle >= 0)
        {
            void* pMemory = pThis->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pThis->pData = 0;
        }
        sub_00000001405A37A0(pThis, (Array_1405A37A0*)pOther);
    }
    pThis->bFlag = pOther->bFlag;
    return pThis;
}
