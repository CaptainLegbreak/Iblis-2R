struct IAllocator_1408C6770
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Element_1408C6770
{
    char aData[0x98];
};

void sub_00000001408CC020(const Element_1408C6770* pFirst, const Element_1408C6770* pLast, Element_1408C6770* pDest);   // 0x00000001408CC020

struct Array_1408C6770
{
    Element_1408C6770* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10, top bit: the storage is not owned

    Array_1408C6770(const Array_1408C6770& tOther);
    void InitRange(const Element_1408C6770* pFirst, const Element_1408C6770* pLast);
};

inline void Array_1408C6770::InitRange(const Element_1408C6770* pFirst, const Element_1408C6770* pLast)
{
    Array_1408C6770* pThis = this;
    long long nCount = pLast - pFirst;
    if (nCount * sizeof(Element_1408C6770))
    {
        Element_1408C6770* pNew = static_cast<Element_1408C6770*>(reinterpret_cast<IAllocator_1408C6770*>(&g_0000000141D0CEA0)->Alloc(nCount * sizeof(Element_1408C6770), 8));
        pThis->pData = pNew;
        pThis->nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
        sub_00000001408CC020(pFirst, pLast, pNew);
    }
    pThis->nSize = nCount;
}

// Copy constructor for an array of 0x98-byte elements: allocates exactly the source's count and copy-constructs them.
// 0x00000001408C6770
Array_1408C6770::Array_1408C6770(const Array_1408C6770& tOther) : pData(nullptr), nSize(0), nCapacity(0)
{
    InitRange(tOther.pData, tOther.pData + tOther.nSize);
}
