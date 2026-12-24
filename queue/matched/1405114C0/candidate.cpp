// iblis: std:c++17
// Adds a zero byte to the pool's list (std::vector with the engine allocator, reallocation inlined), hands the entity
// to 0x1404CAC50 and returns the new slot.
#include <cstring>
typedef unsigned long long U64;
struct Registry_14066C7B0 { virtual void Slot0(); virtual void* Allocate(U64 nSize, U64 nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* p); };
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Slots_1405114C0
{
    unsigned char* pFirst;    // 0x00
    unsigned char* pLast;     // 0x08
    unsigned char* pEnd;      // 0x10

    __forceinline void EmplaceBack()
    {
        unsigned char* pWhere = pLast;
        if (pWhere != pEnd)
        {
            unsigned char* const& pWhere_2 = pWhere;
*pWhere_2 = 0;
            ++pLast;
            return;
        }
        unsigned char*& rFirst = pFirst;
        unsigned char*& rLast = pLast;
        unsigned char*& rEnd = pEnd;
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
        unsigned char* const pNew = (unsigned char*)pfnAllocate(pAllocator, nNewCapacity * sizeof(unsigned char), 1);
        unsigned char* const pConstructed = pNew + nWhereOff;
        *pConstructed = 0;
        if (pWhere == rLast)
        {
            memcpy(pNew, rFirst, (char*)rLast - (char*)rFirst);
        }
        else
        {
            memcpy(pNew, rFirst, (char*)pWhere - (char*)rFirst);
            memcpy(pConstructed + 1, pWhere, (char*)rLast - (char*)pWhere);
        }
        unsigned char* pOld = rFirst;
        if (pOld)
            sub_000000014066C7B0()->Free(pOld);
        rFirst = pNew;
        rLast = pNew + nNewSize;
        rEnd = pNew + nNewCapacity;
    }
};

struct Table_1405114C0
{
    char pad000[0x38];
    Slots_1405114C0 tSlots;                 // 0x38
};
struct Notifier_1404E61C0;
void sub_00000001404CAC50(Notifier_1404E61C0* pNotifier, int nValue);   // 0x00000001404CAC50

// 0x00000001405114C0
unsigned char* sub_00000001405114C0(Table_1405114C0* pPool, unsigned int nEntity)
{
    pPool->tSlots.EmplaceBack();
    sub_00000001404CAC50(reinterpret_cast<Notifier_1404E61C0*>(pPool), (int)nEntity);
    return pPool->tSlots.pLast - 1;
}
