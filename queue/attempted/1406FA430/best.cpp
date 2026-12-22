// iblis: std:c++17
// EnTT storage: adds a pointer for the entity, tells the construction listeners and returns the slot.
#include <cstring>
typedef unsigned long long U64;
struct IAllocator_14053D7B0 { virtual void Slot0(); virtual void* Allocate(U64 nSize, U64 nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* p); };
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout
struct Vector_1406F6320;
struct Element_1406F6320;
void sub_00000001406F6320(Vector_1406F6320* pThis, Element_1406F6320* pBuffer, U64 nSize, U64 nCapacity);   // 0x00000001406F6320

struct Slots_1406FA430
{
    void** pFirst;    // 0x00
    void** pLast;     // 0x08
    void** pEnd;      // 0x10

    __forceinline void EmplaceBack(void*& tValue)
    {
        void** pWhere = pLast;
        if (pWhere != pEnd)
        {
            *pWhere = tValue;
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
        void** const pConstructed = pNew + nWhereOff;
        *pConstructed = tValue;
        if (pWhere == rLast)
        {
            memcpy(pNew, rFirst, (char*)rLast - (char*)rFirst);
        }
        else
        {
            memcpy(pNew, rFirst, (char*)pWhere - (char*)rFirst);
            memcpy(pConstructed + 1, pWhere, (char*)rLast - (char*)pWhere);
        }
        sub_00000001406F6320((Vector_1406F6320*)this, (Element_1406F6320*)pNew, nNewSize, nNewCapacity);
    }
};

struct Registry_1406FA430;
struct Delegate_1406FA430
{
    void (*pfn)(void* pInstance, Registry_1406FA430* pRegistry, unsigned int nEntity);
    void* pInstance;
};
struct Pool_1406FA430
{
    void* pVtbl;                      // 0x00
    unsigned int** pPages;            // 0x08
    char pad010[0x28];
    Slots_1406FA430 tSlots;                 // 0x38
    Delegate_1406FA430* pCallsFirst;        // 0x50
    Delegate_1406FA430* pCallsLast;         // 0x58
};
struct Notifier_140554A70;
void sub_00000001405394F0(Notifier_140554A70* pNotifier, int nValue);   // 0x00000001405394F0

// 0x00000001406FA430
void** sub_00000001406FA430(Pool_1406FA430* pPool, Registry_1406FA430* pRegistry, unsigned int nEntity, void*&& tValue)
{
    pPool->tSlots.EmplaceBack(tValue);
    sub_00000001405394F0(reinterpret_cast<Notifier_140554A70*>(pPool), (int)nEntity);
    for (Delegate_1406FA430* p = pPool->pCallsFirst, *pEndCalls = pPool->pCallsLast; p != pEndCalls; ++p)
        p->pfn(p->pInstance, pRegistry, nEntity);
    return pPool->tSlots.pFirst + pPool->pPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
}
