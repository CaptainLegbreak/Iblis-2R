// iblis: std:c++17
// std::vector<float>::emplace_back(const T&) with the engine allocator, reallocation inlined; returns the new
// element. The element has a user-written copy, so the moves are element loops, not memcpy.
#include <new>
#include <xmmintrin.h>
typedef unsigned long long U64;
struct IAllocator_14053D7B0 { virtual void Slot0(); virtual void* Allocate(U64 nSize, U64 nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* p); };
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Value_14059CE40
{
    float n;
    Value_14059CE40(const Value_14059CE40& tOther) { _mm_store_ss(&n, _mm_load_ss(&tOther.n)); }
};

inline Value_14059CE40* UninitializedMove_14059CE40(Value_14059CE40* pFirst, Value_14059CE40* pLast, Value_14059CE40* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Value_14059CE40(*pFirst);
    return pDest;
}

struct Vector_14059CE40
{
    Value_14059CE40* pFirst;    // 0x00
    Value_14059CE40* pLast;     // 0x08
    Value_14059CE40* pEnd;      // 0x10

    Value_14059CE40& sub_000000014059CE40(const Value_14059CE40& tValue);
};

// 0x000000014059CE40
Value_14059CE40& Vector_14059CE40::sub_000000014059CE40(const Value_14059CE40& tValue)
{
    Value_14059CE40* pWhere = pLast;
    if (pWhere != pEnd)
    {
        new (pWhere) Value_14059CE40(tValue);
        return *pLast++;
    }
    Value_14059CE40*& rFirst = pFirst;
    Value_14059CE40*& rLast = pLast;
    Value_14059CE40*& rEnd = pEnd;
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
    Value_14059CE40* const pNew = (Value_14059CE40*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Value_14059CE40), 4);
    Value_14059CE40* const pConstructed = pNew + nWhereOff;
    new (pConstructed) Value_14059CE40(tValue);
    if (pWhere == rLast)
    {
        UninitializedMove_14059CE40(rFirst, rLast, pNew);
    }
    else
    {
        UninitializedMove_14059CE40(rFirst, pWhere, pNew);
        UninitializedMove_14059CE40(pWhere, rLast, pConstructed + 1);
    }
    Value_14059CE40* pOld = rFirst;
    if (pOld)
        sub_00000001406DC3E0()->Free(pOld);
    rFirst = pNew;
    rLast = pNew + nNewSize;
    rEnd = pNew + nNewCapacity;
    return *pConstructed;
}
