// iblis: std:c++17
// Adds an empty slot to the pool's slot list (std::vector of pointers with the engine allocator, reallocation
// inlined), hands the entity to 0x1405394F0 and returns the new slot.
#include <cstring>
typedef unsigned long long U64;
struct IAllocator_14053D7B0 { virtual void Slot0(); virtual void* Allocate(U64 nSize, U64 nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* p); };
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Slots_14053E110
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
        void** const pNew = (void**)pfnAllocate(pAllocator, nNewCapacity * sizeof(void*), 4);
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
            sub_00000001406DC3E0()->Free(pOld);
        rFirst = pNew;
        rLast = pNew + nNewSize;
        rEnd = pNew + nNewCapacity;
    }
};

struct Table_1409059F0
{
    char pad000[0x38];
    Slots_14053E110 tSlots;                 // 0x38
};
struct Notifier_140554A70;
void sub_00000001405394F0(Notifier_140554A70* pNotifier, int nValue);   // 0x00000001405394F0

// 0x000000014053E110
void** sub_000000014053E110(Table_1409059F0* pPool, unsigned int nEntity)
// iblis: differs the new slot is returned here; the callers seen so far ignore it
{
    pPool->tSlots.EmplaceBack();
    sub_00000001405394F0(reinterpret_cast<Notifier_140554A70*>(pPool), (int)nEntity);
    return pPool->tSlots.pLast - 1;
}
