// 0x0000000140B305F0  move-assigns a 16-byte-element array: with the same allocator it frees its storage and takes the source's, otherwise it resizes and copies the elements

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct IAllocator_140B305F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Element_140B305F0
{
    unsigned long long a[2];
};

struct Container_140B30360
{
    void* p0;                // 0x00
    void* p8;                // 0x08
    void* p10;               // 0x10
};

struct Array_140B305F0
{
    IAllocator_140B305F0* pAllocator;       // 0x00
    Element_140B305F0* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};

void sub_0000000140B302D0(Container_140B30360* pItems, unsigned long long nCount);   // 0x0000000140B302D0

// 0x0000000140B305F0
Container_140B30360* sub_0000000140B305F0(Container_140B30360* pItems, Container_140B30360* pFrom)
{
    Array_140B305F0* pThis = reinterpret_cast<Array_140B305F0*>(pItems);
    Array_140B305F0* pOther = reinterpret_cast<Array_140B305F0*>(pFrom);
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
        sub_0000000140B302D0(pItems, pOther->nSize);
        Element_140B305F0* pData = pThis->pData;
        unsigned long long nSize = pOther->nSize;
        if (nSize)
            memcpy(pData, pOther->pData, nSize * sizeof(Element_140B305F0));
        pThis->pData = pData;
        pThis->nSize = pOther->nSize;
    }
    return pItems;
}
