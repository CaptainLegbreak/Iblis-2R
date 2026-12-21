#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

// A 0x28-byte element copied by 0x14006B8F0.
struct Element_140064AB0
{
    unsigned long long a[5];

    Element_140064AB0(const Element_140064AB0& other)
    {
        sub_000000014006B8F0(a, other.a);
    }
};

template <class T>
inline T* CopyRange_140064AB0(const T* pFirst, const T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) T(*pFirst);
    return pDest;
}

// A vector whose storage is not its own while bit 63 of the capacity is set.
struct Vector_140064AB0
{
    Element_140064AB0* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    // Copies [pFirst, pLast) into new storage of exactly that size.
    __forceinline void Assign(const Element_140064AB0* pFirst, const Element_140064AB0* pLast)
    {
        unsigned long long nCount = pLast - pFirst;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        pData = (Element_140064AB0*)pfnAllocate(pAllocator, nCount * sizeof(Element_140064AB0), 16);
        nCapacity = nCount;
        bNotOwned = 0;
        CopyRange_140064AB0(pFirst, pLast, pData);
        nSize = nCount;
    }

    void Take(Vector_140064AB0& other)
    {
        if (!other.bNotOwned)
        {
            pData = other.pData;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            bNotOwned = 0;
    
            other.nCapacity = 0;
            other.pData = nullptr;
            other.nSize = 0;
        }
        else
            Assign(other.pData, other.pData + other.nSize);
    }
    static __forceinline void TakeS(Vector_140064AB0* pThis, Vector_140064AB0& other)
    {
        pThis->Take(other);
    }
    Vector_140064AB0() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    Vector_140064AB0(Vector_140064AB0&& other);
};

// Move constructor: takes over owned storage, or copies the elements into new storage when the other vector does
// not own its storage.
// 0x0000000140064AB0
Vector_140064AB0::Vector_140064AB0(Vector_140064AB0&& other)
    : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
{
    if (!other.bNotOwned)
    {
        pData = other.pData;
        nSize = other.nSize;
        nCapacity = other.nCapacity;
        bNotOwned = 0;

        other.nCapacity = 0;
        other.pData = nullptr;
        other.nSize = 0;
    }
    else
        Assign(other.pData, other.pData + other.nSize);
}
