#include <new>

struct IAllocator_415AEB00;
typedef void* (*AllocFn_1402DCD90)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct IAllocatorVtbl_1402DCD90 { void* pSlot0; AllocFn_1402DCD90 pfnAlloc; };
struct IAllocator_415AEB00
{
    IAllocatorVtbl_1402DCD90* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" int __iso_volatile_load32(const volatile int* pAddress);

struct RefCount_1402DCD90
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
struct Handle_1402DCD90
{
    void* pObject;                          // 0x00
    RefCount_1402DCD90* pRefCount;          // 0x08

    Handle_1402DCD90(const Handle_1402DCD90& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
};

struct Range_1402DCD90
{
    const Handle_1402DCD90* pData;        // 0x00
    unsigned long long nCount;          // 0x08

    const Handle_1402DCD90* begin() const { return pData; }
    const Handle_1402DCD90* end() const { return pData + nCount; }
};

inline Handle_1402DCD90* CopyRange_1402DCD90(const Handle_1402DCD90* pBegin, const Handle_1402DCD90* pEnd, Handle_1402DCD90* pOut)
{
    for (; pBegin != pEnd; ++pOut, ++pBegin)
    {
        new (pOut) Handle_1402DCD90(*pBegin);
    }
    return pOut;
}

struct Array_1402DCD90
{
    Handle_1402DCD90* pData;              // 0x00
    unsigned long long nCount;          // 0x08
    unsigned long long nCapacity;       // 0x10 (high bit: storage not owned)

    Array_1402DCD90(const Range_1402DCD90& tRange);
};

// Copies a range into newly allocated storage.
// 0x00000001402DCD90
Array_1402DCD90::Array_1402DCD90(const Range_1402DCD90& tRange) : pData(nullptr), nCount(0), nCapacity(0)
{
    const Handle_1402DCD90* pBegin = tRange.begin();
    const Handle_1402DCD90* pEnd = tRange.end();
    unsigned long long n = pEnd - pBegin;
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    AllocFn_1402DCD90 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    pData = static_cast<Handle_1402DCD90*>(pfnAlloc(pAllocator, n * sizeof(Handle_1402DCD90), 0x10));
    nCapacity = n & 0x7fffffffffffffff;
    CopyRange_1402DCD90(pBegin, pEnd, pData);
    nCount = n;
}
