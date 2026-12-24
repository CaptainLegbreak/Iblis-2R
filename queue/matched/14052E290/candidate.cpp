// iblis: std:c++17
// std::vector<4-byte value>::emplace_back(const T&) with the engine allocator, reallocation inlined; returns the new
// element. The element has a user-written copy, so the moves are element loops, not memcpy.
#include <new>
typedef unsigned long long U64;
struct Registry_14066C7B0 { virtual void Slot0(); virtual void* Allocate(U64 nSize, U64 nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* p); };
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Value_14052E290
{
    int n;
    Value_14052E290(const Value_14052E290& tOther) : n(tOther.n) {}
};

inline Value_14052E290* UninitializedMove_14052E290(Value_14052E290* pFirst, Value_14052E290* pLast, Value_14052E290* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Value_14052E290(*pFirst);
    return pDest;
}

struct Vector_14052E290
{
    Value_14052E290* pFirst;    // 0x00
    Value_14052E290* pLast;     // 0x08
    Value_14052E290* pEnd;      // 0x10

    Value_14052E290& sub_000000014052E290(const Value_14052E290& tValue);
};

// 0x000000014052E290
Value_14052E290& Vector_14052E290::sub_000000014052E290(const Value_14052E290& tValue)
{
    Value_14052E290* pWhere = pLast;
    if (pWhere != pEnd)
    {
        new (pWhere) Value_14052E290(tValue);
        return *pLast++;
    }
    Value_14052E290*& rFirst = pFirst;
    Value_14052E290*& rLast = pLast;
    Value_14052E290*& rEnd = pEnd;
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
    Value_14052E290* const pNew = (Value_14052E290*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Value_14052E290), 4);
    Value_14052E290* const pConstructed = pNew + nWhereOff;
    new (pConstructed) Value_14052E290(tValue);
    if (pWhere == rLast)
    {
        UninitializedMove_14052E290(rFirst, rLast, pNew);
    }
    else
    {
        UninitializedMove_14052E290(rFirst, pWhere, pNew);
        UninitializedMove_14052E290(pWhere, rLast, pConstructed + 1);
    }
    Value_14052E290* pOld = rFirst;
    if (pOld)
        sub_000000014066C7B0()->Free(pOld);
    rFirst = pNew;
    rLast = pNew + nNewSize;
    rEnd = pNew + nNewCapacity;
    return *pConstructed;
}
