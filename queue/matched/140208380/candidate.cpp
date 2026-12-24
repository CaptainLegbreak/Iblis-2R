struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140208380
{
    unsigned char aBytes[0x34];
};

struct Vector_140208380
{
    Element_140208380* pData;                       // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
};

// Copies the vector's elements to pDest, then frees its heap storage (when it has any) and clears the data pointer.
// 0x0000000140208380
void sub_0000000140208380(Vector_140208380* pThis, Element_140208380* pDest)
{
    Element_140208380* pEnd = pThis->pData + pThis->nSize;
    for (Element_140208380* p = pThis->pData; p != pEnd; ++p, ++pDest)
        *pDest = *p;
    if (!pThis->bInline)
    {
        Element_140208380* pMemory = pThis->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pThis->pData = 0;
    }
}
