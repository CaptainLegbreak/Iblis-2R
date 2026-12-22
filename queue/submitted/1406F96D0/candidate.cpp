// iblis: std:c++17
// std::vector<int>::push_back with the engine allocator, reallocation inlined.
#include <cstring>
typedef unsigned long long U64;
struct IAllocator_14053D7B0 { virtual void Slot0(); virtual void* Allocate(U64 nSize, U64 nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* p); };
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Vector_1406F96D0
{
    int* pFirst;    // 0x00
    int* pLast;     // 0x08
    int* pEnd;      // 0x10

    void sub_00000001406F96D0(const int& nValue);
};

// 0x00000001406F96D0
void Vector_1406F96D0::sub_00000001406F96D0(const int& nValue)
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
        sub_00000001406DC3E0()->Free(pOld);
    rFirst = pNew;
    rLast = pNew + nNewSize;
    rEnd = pNew + nNewCapacity;
}
