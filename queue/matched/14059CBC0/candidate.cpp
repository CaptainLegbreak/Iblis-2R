// iblis: std:c++17
// std::vector<4-byte value>::emplace_back(const T&) with the engine allocator, reallocation inlined; returns the new
// element. The element has a user-written copy, so the moves are element loops, not memcpy.
#include <new>
typedef unsigned long long U64;
struct IAllocator_14053D7B0 { virtual void Slot0(); virtual void* Allocate(U64 nSize, U64 nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* p); };
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Value_14059CBC0
{
    int n;
    Value_14059CBC0(const Value_14059CBC0& tOther) : n(tOther.n) {}
};

inline Value_14059CBC0* UninitializedMove_14059CBC0(Value_14059CBC0* pFirst, Value_14059CBC0* pLast, Value_14059CBC0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Value_14059CBC0(*pFirst);
    return pDest;
}

struct Vector_14059CBC0
{
    Value_14059CBC0* pFirst;    // 0x00
    Value_14059CBC0* pLast;     // 0x08
    Value_14059CBC0* pEnd;      // 0x10

    Value_14059CBC0& sub_000000014059CBC0(const Value_14059CBC0& tValue);
};

// 0x000000014059CBC0
Value_14059CBC0& Vector_14059CBC0::sub_000000014059CBC0(const Value_14059CBC0& tValue)
{
    Value_14059CBC0* pWhere = pLast;
    if (pWhere != pEnd)
    {
        new (pWhere) Value_14059CBC0(tValue);
        return *pLast++;
    }
    Value_14059CBC0*& rFirst = pFirst;
    Value_14059CBC0*& rLast = pLast;
    Value_14059CBC0*& rEnd = pEnd;
    const U64 nWhereOff = pWhere - rFirst;
    const U64 nOldSize = rLast - rFirst;
    const U64 nMax = 0xFFFFFFFF;
    if (nOldSize == nMax)
        sub_00000001401B4B70();
    const U64 nNewSize = nOldSize + 1;
    const U64 nOldCapacity = rEnd - rFirst;
    U64 nNewCapacity = nMax;
    if (nOldCapacity <= nMax - nOldCapacity / 2)
    {
        nNewCapacity = nOldCapacity + nOldCapacity / 2;
        if (nNewCapacity < nNewSize)
            nNewCapacity = nNewSize;
    }
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    auto pfnAllocate = (*(void* (***)(IAllocator_14053D7B0*, U64, U64))pAllocator)[1];
    Value_14059CBC0* const pNew = (Value_14059CBC0*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Value_14059CBC0), 4);
    Value_14059CBC0* const pConstructed = pNew + nWhereOff;
    new (pConstructed) Value_14059CBC0(tValue);
    if (pWhere == rLast)
    {
        UninitializedMove_14059CBC0(rFirst, rLast, pNew);
    }
    else
    {
        UninitializedMove_14059CBC0(rFirst, pWhere, pNew);
        UninitializedMove_14059CBC0(pWhere, rLast, pConstructed + 1);
    }
    Value_14059CBC0* pOld = rFirst;
    if (pOld)
        sub_00000001406DC3E0()->Free(pOld);
    rFirst = pNew;
    rLast = pNew + nNewSize;
    rEnd = pNew + nNewCapacity;
    return *pConstructed;
}
