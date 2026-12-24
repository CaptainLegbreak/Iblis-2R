// iblis: std:c++17
// std::vector<int>::push_back with the engine allocator, reallocation inlined.
#include <cstring>
typedef unsigned long long U64;
struct Registry_14066C7B0 { virtual void Slot0(); virtual void* Allocate(U64 nSize, U64 nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* p); };
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Vector_140689AA0
{
    int* pFirst;    // 0x00
    int* pLast;     // 0x08
    int* pEnd;      // 0x10

    void sub_0000000140689AA0(const int& nValue);
};

// 0x0000000140689AA0
void Vector_140689AA0::sub_0000000140689AA0(const int& nValue)
{
    int* pWhere = pLast;
    if (pWhere != pEnd)
    {
        *pWhere = nValue;
        ++pLast;
        return;
    }
    int*& rFirst = pFirst;
    int*& rLast = pLast;
    int*& rEnd = pEnd;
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
    int* const pNew = (int*)pfnAllocate(pAllocator, nNewCapacity * sizeof(int), 4);
    pNew[nWhereOff] = nValue;
    if (pWhere == rLast)
    {
        memcpy(pNew, rFirst, (char*)rLast - (char*)rFirst);
    }
    else
    {
        memcpy(pNew, rFirst, (char*)pWhere - (char*)rFirst);
        memcpy(pNew + nWhereOff + 1, pWhere, (char*)rLast - (char*)pWhere);
    }
    int* pOld = rFirst;
    if (pOld)
        sub_000000014066C7B0()->Free(pOld);
    rFirst = pNew;
    rLast = pNew + nNewSize;
    rEnd = pNew + nNewCapacity;
}
