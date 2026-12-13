struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14024D6D0
{
    unsigned char aBytes[0x34];
};

struct Vector_14024D6D0
{
    Element_14024D6D0* pData;                       // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
};

// Copies the vector's elements to pDest, then frees its heap storage (when it has any) and clears the data pointer.
// 0x000000014024D6D0
void sub_000000014024D6D0(Vector_14024D6D0* pThis, Element_14024D6D0* pDest)
{
    Element_14024D6D0* pEnd = pThis->pData + pThis->nSize;
    for (Element_14024D6D0* p = pThis->pData; p != pEnd; ++p, ++pDest)
        *pDest = *p;
    if (!pThis->bInline)
    {
        Element_14024D6D0* pMemory = pThis->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pThis->pData = 0;
    }
}
