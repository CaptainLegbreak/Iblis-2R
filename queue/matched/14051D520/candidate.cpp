// iblis: std:c++17
// Adds an empty slot to the pool's slot list (std::vector of pointers with the engine allocator, reallocation
// inlined), hands the entity to 0x1404CAC50 and returns the new slot.
#include <cstring>
typedef unsigned long long U64;
struct Registry_14066C7B0 { virtual void Slot0(); virtual void* Allocate(U64 nSize, U64 nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* p); };
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Slots_14051D520
{
    void** pFirst;    // 0x00
    void** pLast;     // 0x08
    void** pEnd;      // 0x10

    __forceinline void EmplaceBack()
    {
        void** pWhere = pLast;
        if (pWhere != pEnd)
        {
            *pWhere = nullptr;
            ++pLast;
            return;
        }
        void**& rFirst = pFirst;
        void**& rLast = pLast;
        void**& rEnd = pEnd;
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
        void** const pNew = (void**)pfnAllocate(pAllocator, nNewCapacity * sizeof(void*), 8);
        pNew[nWhereOff] = nullptr;
        if (pWhere == rLast)
        {
            memcpy(pNew, rFirst, (char*)rLast - (char*)rFirst);
        }
        else
        {
            memcpy(pNew, rFirst, (char*)pWhere - (char*)rFirst);
            memcpy(pNew + nWhereOff + 1, pWhere, (char*)rLast - (char*)pWhere);
        }
        void** pOld = rFirst;
        if (pOld)
            sub_000000014066C7B0()->Free(pOld);
        rFirst = pNew;
        rLast = pNew + nNewSize;
        rEnd = pNew + nNewCapacity;
    }
};

struct Table_1408943E0
{
    char pad000[0x38];
    Slots_14051D520 tSlots;                 // 0x38
};
struct Notifier_1404E61C0;
void sub_00000001404CAC50(Notifier_1404E61C0* pNotifier, int nValue);   // 0x00000001404CAC50

// 0x000000014051D520
void** sub_000000014051D520(Table_1408943E0* pPool, unsigned int nEntity)
// iblis: differs the new slot is returned here; the callers seen so far ignore it
{
    pPool->tSlots.EmplaceBack();
    sub_00000001404CAC50(reinterpret_cast<Notifier_1404E61C0*>(pPool), (int)nEntity);
    return pPool->tSlots.pLast - 1;
}
