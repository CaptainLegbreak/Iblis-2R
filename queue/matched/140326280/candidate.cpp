#include <new>

struct IAllocator_415AEB00;
typedef void* (*AllocFn_140326280)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct IAllocatorVtbl_140326280 { void* pSlot0; AllocFn_140326280 pfnAlloc; };
struct IAllocator_415AEB00
{
    IAllocatorVtbl_140326280* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" int __iso_volatile_load32(const volatile int* pAddress);

struct RefCount_140326280
{
    void* pVtbl;                            // 0x00
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool IncrefNz()
    {
        long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(&nUses));
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

// A counted reference; a copy is taken only while the object is still alive.
struct Handle_140326280
{
    void* pObject;                          // 0x00
    RefCount_140326280* pRefCount;          // 0x08

    Handle_140326280(const Handle_140326280& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
};

struct Range_140326280
{
    const Handle_140326280* pData;        // 0x00
    unsigned long long nCount;          // 0x08

    const Handle_140326280* begin() const { return pData; }
    const Handle_140326280* end() const { return pData + nCount; }
};

inline Handle_140326280* CopyRange_140326280(const Handle_140326280* pBegin, const Handle_140326280* pEnd, Handle_140326280* pOut)
{
    for (; pBegin != pEnd; ++pOut, ++pBegin)
    {
        new (pOut) Handle_140326280(*pBegin);
    }
    return pOut;
}

struct Array_140326280
{
    Handle_140326280* pData;              // 0x00
    unsigned long long nCount;          // 0x08
    unsigned long long nCapacity;       // 0x10 (high bit: storage not owned)

    Array_140326280(const Range_140326280& tRange);
};

// Copies a range into newly allocated storage.
// 0x0000000140326280
Array_140326280::Array_140326280(const Range_140326280& tRange) : pData(nullptr), nCount(0), nCapacity(0)
{
    const Handle_140326280* pBegin = tRange.begin();
    const Handle_140326280* pEnd = tRange.end();
    unsigned long long n = pEnd - pBegin;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    AllocFn_140326280 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    pData = static_cast<Handle_140326280*>(pfnAlloc(pAllocator, n * sizeof(Handle_140326280), 0x10));
    nCapacity = n & 0x7fffffffffffffff;
    CopyRange_140326280(pBegin, pEnd, pData);
    nCount = n;
}
