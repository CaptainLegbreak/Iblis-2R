// Ported from D2R 93847 0x00000001413AE800 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// 0x0000000140C2AE00  tree node copy
// D2R-only: copy constructor of a 32-byte tree node (a byte, an int, and a blz-style vector of child nodes). The
// vector copy allocates exactly the source's count (align 16) from the engine allocator at 0x1412063C0 (vtable +8
// allocates), keeps the count as its capacity, and copy-constructs each child (the recursive call). The copy loop
// keeps one induction variable (dest = src + (data - first)): written as a byte offset from the first source element.

typedef unsigned long long size_t;
#define __PLACEMENT_NEW_INLINE
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, size_t nSize, size_t nAlign);   // +0x08
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

template <typename T>
struct D2NodeVectorStrc
{
    T* pData;                                        // +0x00
    unsigned long long nSize;                        // +0x08
    unsigned long long nCapacity;                    // +0x10

    D2NodeVectorStrc(const D2NodeVectorStrc& tOther) : pData(nullptr), nSize(0), nCapacity(0)
    {
        const T* pBegin = tOther.pData;
        const T* pEnd = tOther.pData + tOther.nSize;
        const unsigned long long nCount = pEnd - pBegin;
        DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
        auto pfnAlloc = pAllocator->pVTable->pfAlloc;
        T* const pFirstDest = static_cast<T*>(pfnAlloc(pAllocator, nCount * sizeof(T), 16));
        pData = pFirstDest;
        nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
        const T* const pFirst = pBegin;
        for (; pBegin != pEnd; ++pBegin)
        {
            // non-original form: the destination written as a byte offset from the first source element
            new (reinterpret_cast<T*>(reinterpret_cast<char*>(pFirstDest) + (reinterpret_cast<const char*>(pBegin) - reinterpret_cast<const char*>(pFirst)))) T(*pBegin);
        }
        nSize = nCount;
    }
};

struct D2TreeNodeStrc
{
    unsigned char nType;                             // +0x00
    int nValue;                                      // +0x04
    D2NodeVectorStrc<D2TreeNodeStrc> tChildren;      // +0x08

    D2TreeNodeStrc(const D2TreeNodeStrc& tOther);
};

// 0x0000000140C2AE00
D2TreeNodeStrc::D2TreeNodeStrc(const D2TreeNodeStrc& tOther) : nType(tOther.nType), nValue(tOther.nValue), tChildren(tOther.tChildren)
{
}
