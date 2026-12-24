// 0x0000000140AB6630  move-assigns a 16-byte-element array: with the same allocator it frees its storage and takes the source's, otherwise it resizes and copies the elements

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct IAllocator_140AB6630
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Element_140AB6630
{
    unsigned long long a[2];
};

struct Array_140AB6310
{
    void* p0;                // 0x00
    void* p8;                // 0x08
    void* p10;               // 0x10
};

struct Array_140AB6630
{
    IAllocator_140AB6630* pAllocator;       // 0x00
    Element_140AB6630* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};

void sub_0000000140AB6310(Array_140AB6310* pArray, unsigned int nMinCapacity);   // 0x0000000140AB6310

// 0x0000000140AB6630
Array_140AB6310* sub_0000000140AB6630(Array_140AB6310* pItems, Array_140AB6310* pFrom)
{
    Array_140AB6630* pThis = reinterpret_cast<Array_140AB6630*>(pItems);
    Array_140AB6630* pOther = reinterpret_cast<Array_140AB6630*>(pFrom);
    if (pThis->pAllocator == pOther->pAllocator)
    {
        pThis->pAllocator->Free(pThis->pData);
        pThis->pData = pOther->pData;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->pData = nullptr;
        pOther->nSize = 0;
        pOther->nCapacity = 0;
    }
    else
    {
        sub_0000000140AB6310(pItems, pOther->nSize);
        Element_140AB6630* pData = pThis->pData;
        unsigned long long nSize = pOther->nSize;
        if (nSize)
            memcpy(pData, pOther->pData, nSize * sizeof(Element_140AB6630));
        pThis->pData = pData;
        pThis->nSize = pOther->nSize;
    }
    return pItems;
}
