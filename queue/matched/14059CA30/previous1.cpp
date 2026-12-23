// iblis: std:c++17
// std::vector<2-byte value>::emplace_back(const T&) with the engine allocator (alignment 1), reallocation inlined; returns the new
// element. The element has a user-written copy, so the moves are element loops, not memcpy.
#include <new>
typedef unsigned long long U64;
struct IAllocator_14053D7B0 { virtual void Slot0(); virtual void* Allocate(U64 nSize, U64 nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* p); };
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Value_14059CA30
{
    unsigned short n;
    Value_14059CA30(const Value_14059CA30& tOther) : n(tOther.n) {}
};

inline Value_14059CA30* UninitializedMove_14059CA30(Value_14059CA30* pFirst, Value_14059CA30* pLast, Value_14059CA30* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Value_14059CA30(*pFirst);
    return pDest;
}

struct Vector_14059CA30
{
    Value_14059CA30* pFirst;    // 0x00
    Value_14059CA30* pLast;     // 0x08
    Value_14059CA30* pEnd;      // 0x10

    Value_14059CA30& sub_000000014059CA30(const Value_14059CA30& tValue);
};

// 0x000000014059CA30
Value_14059CA30& Vector_14059CA30::sub_000000014059CA30(const Value_14059CA30& tValue)
{
    Value_14059CA30* pWhere = pLast;
    if (pWhere != pEnd)
    {
        new (pWhere) Value_14059CA30(tValue);
        return *pLast++;
    }
    Value_14059CA30*& rFirst = pFirst;
    Value_14059CA30*& rLast = pLast;
    Value_14059CA30*& rEnd = pEnd;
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
    Value_14059CA30* const pNew = (Value_14059CA30*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Value_14059CA30), 1);
    Value_14059CA30* const pConstructed = pNew + nWhereOff;
    new (pConstructed) Value_14059CA30(tValue);
    if (pWhere == rLast)
    {
        UninitializedMove_14059CA30(rFirst, rLast, pNew);
    }
    else
    {
        UninitializedMove_14059CA30(rFirst, pWhere, pNew);
        UninitializedMove_14059CA30(pWhere, rLast, pConstructed + 1);
    }
    Value_14059CA30* pOld = rFirst;
    if (pOld)
        sub_00000001406DC3E0()->Free(pOld);
    rFirst = pNew;
    rLast = pNew + nNewSize;
    rEnd = pNew + nNewCapacity;
    return *pConstructed;
}
