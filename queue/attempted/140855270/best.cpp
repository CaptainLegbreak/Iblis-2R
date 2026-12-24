struct IAllocator_140855270
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Element_140855270
{
    char aData[0x98];
};

void sub_000000014085AB20(const Element_140855270* pFirst, const Element_140855270* pLast, Element_140855270* pDest);   // 0x000000014085AB20

struct Array_140855270
{
    Element_140855270* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10, top bit: the storage is not owned

    Array_140855270(const Array_140855270& tOther);
    void InitRange(const Element_140855270* pFirst, const Element_140855270* pLast);
};

inline void Array_140855270::InitRange(const Element_140855270* pFirst, const Element_140855270* pLast)
{
    Array_140855270* pThis = this;
    long long nCount = pLast - pFirst;
    if (nCount * sizeof(Element_140855270))
    {
        Element_140855270* pNew = static_cast<Element_140855270*>(reinterpret_cast<IAllocator_140855270*>(&g_0000000141C1DCD0)->Alloc(nCount * sizeof(Element_140855270), 8));
        pThis->pData = pNew;
        pThis->nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
        sub_000000014085AB20(pFirst, pLast, pNew);
    }
    pThis->nSize = nCount;
}

// Copy constructor for an array of 0x98-byte elements: allocates exactly the source's count and copy-constructs them.
// 0x0000000140855270
Array_140855270::Array_140855270(const Array_140855270& tOther) : pData(nullptr), nSize(0), nCapacity(0)
{
    InitRange(tOther.pData, tOther.pData + tOther.nSize);
}
