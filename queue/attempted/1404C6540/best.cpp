// Copy assignment of a growable array of twelve-byte elements.
// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct AllocatorVtbl_1404C6540
{
    void* pSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);
};

#pragma pack(push, 4)
struct Element_1404C6540
{
    unsigned long long n00;                 // 0x00
    int n08;                                // 0x08

    Element_1404C6540() {}
    Element_1404C6540(const Element_1404C6540& t) : n00(t.n00), n08(t.n08) {}
    Element_1404C6540& operator=(const Element_1404C6540& t) { n00 = t.n00; n08 = t.n08; return *this; }
};
#pragma pack(pop)

template<class T> struct AtS { T* b; __forceinline T& operator[](unsigned long long i) const { return b[i]; } };
template<class T, class I> __forceinline T* At(T* p, I i) { AtS<T> s; s.b = p; AtS<T>& r = s; r.b += i; return r.b; }
inline Element_1404C6540* CopyRange(const Element_1404C6540* pFirst, const Element_1404C6540* pLast, Element_1404C6540* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}

// The top bit of the capacity word marks storage the array does not own.
struct Array_1404C6540
{
    Element_1404C6540* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    Array_1404C6540& operator=(const Array_1404C6540& tOther);
};

// 0x00000001404C6540
Array_1404C6540& Array_1404C6540::operator=(const Array_1404C6540& tOther)
{
    if (this != &tOther)
    {
    if (tOther.nSize <= nSize)
    {
        CopyRange(tOther.pData, At(tOther.pData, tOther.nSize), pData);
        nSize = tOther.nSize;
    }
    else if (tOther.nSize <= (nCapacity & 0x7FFFFFFFFFFFFFFFll))
    {
        Element_1404C6540* const pMid = CopyRange(tOther.pData, At(tOther.pData, nSize), pData);
        CopyRange(tOther.pData + nSize, tOther.pData + tOther.nSize, pMid);
        nSize = tOther.nSize;
    }
    else
    {
    if (nCapacity >= 0)
    {
        void* const pOld = pData;
        sub_0000000140B3AC60()->Free(pOld);
        pData = nullptr;
    }
    const unsigned long long nCount = tOther.nSize;
    IAllocator_415AEB00* const pAllocator = sub_0000000140B3AC60();
    auto pfnAllocate = (*(AllocatorVtbl_1404C6540**)pAllocator)->pfnAllocate;
    Element_1404C6540* const pNew = (Element_1404C6540*)pfnAllocate(pAllocator, nCount * sizeof(Element_1404C6540), 0x10);
    CopyRange(tOther.pData, tOther.pData + tOther.nSize, pNew);
    nSize = tOther.nSize;
    nCapacity = tOther.nSize & 0x7FFFFFFFFFFFFFFFll;
    pData = pNew;
    }
    }
    return *this;
}
