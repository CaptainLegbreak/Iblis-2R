// iblis: std:c++17
// std::vector<2-byte value>::emplace_back(const T&) with the engine allocator (alignment 1), reallocation inlined; returns the new
// element. The element has a user-written copy, so the moves are element loops, not memcpy.
#include <new>
typedef unsigned long long U64;
struct Registry_14066C7B0 { virtual void Slot0(); virtual void* Allocate(U64 nSize, U64 nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* p); };
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Value_14052E100
{
    unsigned short n;
    Value_14052E100(const Value_14052E100& tOther) : n(tOther.n) {}
};

inline Value_14052E100* UninitializedMove_14052E100(Value_14052E100* pFirst, Value_14052E100* pLast, Value_14052E100* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Value_14052E100(*pFirst);
    return pDest;
}

struct Vector_14052E100
{
    Value_14052E100* pFirst;    // 0x00
    Value_14052E100* pLast;     // 0x08
    Value_14052E100* pEnd;      // 0x10

    Value_14052E100& sub_000000014052E100(const Value_14052E100& tValue);
};

// 0x000000014052E100
Value_14052E100& Vector_14052E100::sub_000000014052E100(const Value_14052E100& tValue)
{
    Value_14052E100* pWhere = pLast;
    if (pWhere != pEnd)
    {
        new (pWhere) Value_14052E100(tValue);
        return *pLast++;
    }
    Value_14052E100*& rFirst = pFirst;
    Value_14052E100*& rLast = pLast;
    Value_14052E100*& rEnd = pEnd;
    const U64 nWhereOff = pWhere - rFirst;
    const U64 nOldSize = rLast - rFirst;
    const U64 nMax = 0xFFFFFFFF;
    if (nOldSize == nMax)
        sub_0000000140177220();
    const U64 nNewSize = nOldSize + 1;
    const U64 nOldCapacity = rEnd - rFirst;
    U64 nNewCapacity = nMax;
    if (nOldCapacity <= nMax - nOldCapacity / 2)
    {
        nNewCapacity = nOldCapacity + nOldCapacity / 2;
        if (nNewCapacity < nNewSize)
            nNewCapacity = nNewSize;
    }
    Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
    auto pfnAllocate = (*(void* (***)(Registry_14066C7B0*, U64, U64))pAllocator)[1];
    Value_14052E100* const pNew = (Value_14052E100*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Value_14052E100), 1);
    Value_14052E100* const pConstructed = pNew + nWhereOff;
    new (pConstructed) Value_14052E100(tValue);
    if (pWhere == rLast)
    {
        UninitializedMove_14052E100(rFirst, rLast, pNew);
    }
    else
    {
        UninitializedMove_14052E100(rFirst, pWhere, pNew);
        UninitializedMove_14052E100(pWhere, rLast, pConstructed + 1);
    }
    Value_14052E100* pOld = rFirst;
    if (pOld)
        sub_000000014066C7B0()->Free(pOld);
    rFirst = pNew;
    rLast = pNew + nNewSize;
    rEnd = pNew + nNewCapacity;
    return *pConstructed;
}
