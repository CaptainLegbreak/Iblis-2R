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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorVtbl_140534DE0
{
    void* pSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);
};

#pragma pack(push, 4)
struct Element_140534DE0
{
    unsigned long long n00;                 // 0x00
    int n08;                                // 0x08

    Element_140534DE0() {}
    Element_140534DE0(const Element_140534DE0& t) : n00(t.n00), n08(t.n08) {}
    Element_140534DE0& operator=(const Element_140534DE0& t) { n00 = t.n00; n08 = t.n08; return *this; }
};
#pragma pack(pop)

template<class T> struct AtS { T* b; __forceinline T& operator[](unsigned long long i) const { return b[i]; } };
template<class T, class I> __forceinline T* At(T* p, I i) { AtS<T> s; s.b = p; AtS<T>& r = s; r.b += i; return r.b; }
inline Element_140534DE0* CopyRange(const Element_140534DE0* pFirst, const Element_140534DE0* pLast, Element_140534DE0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}

// The top bit of the capacity word marks storage the array does not own.
struct Array_140534DE0
{
    Element_140534DE0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    Array_140534DE0& operator=(const Array_140534DE0& tOther);
};

// 0x0000000140534DE0
Array_140534DE0& Array_140534DE0::operator=(const Array_140534DE0& tOther)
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
        Element_140534DE0* const pMid = CopyRange(tOther.pData, At(tOther.pData, nSize), pData);
        CopyRange(tOther.pData + nSize, tOther.pData + tOther.nSize, pMid);
        nSize = tOther.nSize;
    }
    else
    {
    if (nCapacity >= 0)
    {
        void* const pOld = pData;
        sub_0000000140BB4BD0()->Free(pOld);
        pData = nullptr;
    }
    const unsigned long long nCount = tOther.nSize;
    IAllocator_415AEB00* const pAllocator = sub_0000000140BB4BD0();
    auto pfnAllocate = (*(AllocatorVtbl_140534DE0**)pAllocator)->pfnAllocate;
    Element_140534DE0* const pNew = (Element_140534DE0*)pfnAllocate(pAllocator, nCount * sizeof(Element_140534DE0), 0x10);
    CopyRange(tOther.pData, tOther.pData + tOther.nSize, pNew);
    nSize = tOther.nSize;
    nCapacity = tOther.nSize & 0x7FFFFFFFFFFFFFFFll;
    pData = pNew;
    }
    }
    return *this;
}
