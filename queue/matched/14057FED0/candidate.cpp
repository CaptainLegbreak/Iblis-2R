// iblis: std:c++17
// Adds a zero byte to the pool's list (std::vector with the engine allocator, reallocation inlined), hands the entity
// to 0x1405394F0 and returns the new slot.
#include <cstring>
typedef unsigned long long U64;
struct IAllocator_14053D7B0 { virtual void Slot0(); virtual void* Allocate(U64 nSize, U64 nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* p); };
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Slots_14057FED0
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
            sub_00000001406DC3E0()->Free(pOld);
        rFirst = pNew;
        rLast = pNew + nNewSize;
        rEnd = pNew + nNewCapacity;
    }
};

struct Table_14057FED0
{
    char pad000[0x38];
    Slots_14057FED0 tSlots;                 // 0x38
};
struct Notifier_140554A70;
void sub_00000001405394F0(Notifier_140554A70* pNotifier, int nValue);   // 0x00000001405394F0

// 0x000000014057FED0
unsigned char* sub_000000014057FED0(Table_14057FED0* pPool, unsigned int nEntity)
{
    pPool->tSlots.EmplaceBack();
    sub_00000001405394F0(reinterpret_cast<Notifier_140554A70*>(pPool), (int)nEntity);
    return pPool->tSlots.pLast - 1;
}
