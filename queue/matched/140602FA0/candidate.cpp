// Grows the array's storage to at least nNeeded elements of 0xC0 bytes (by half again, at least to nNeeded): moves
// the elements over, destroys the old ones and frees the old block unless it isn't owned.
#include <new>

// non-original: the verified move constructor 0x1405B7340 is kept in this unit (internal linkage, noinline) so the
// compiler knows which registers it leaves alone, as LTCG did.
namespace {
struct OwnedPtr_1405B7340
{
    void* p;

    OwnedPtr_1405B7340(OwnedPtr_1405B7340&& tOther) : p(tOther.p)
    {
        tOther.p = nullptr;
    }
};

struct Pair_1405B7340
{
    float x;
    float y;
};

struct Part_1405B7340
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    int n08;                            // 0x08
    int n0C;                            // 0x0C
    Pair_1405B7340 t10;                 // 0x10
    int n18;                            // 0x18
    int n1C;                            // 0x1C
    int n20;                            // 0x20
    int n24;                            // 0x24
    int n28;                            // 0x28
    int n2C;                            // 0x2C
    int n30;                            // 0x30
    int n34;                            // 0x34
    int n38;                            // 0x38
    void* p40;                          // 0x40
    OwnedPtr_1405B7340 tOwned;          // 0x48
};

struct Block_1405B7340
{
    float a[4];
};

struct Object_1405B7340
{
    int n00;                            // 0x00
    Part_1405B7340 tFirst;              // 0x08
    Part_1405B7340 tSecond;             // 0x58
    Block_1405B7340 tBlock;             // 0xA8
    int nB8;                            // 0xB8
    int nBC;                            // 0xBC

    __declspec(noinline) Object_1405B7340(Object_1405B7340&& tOther);
};

// 0x00000001405B7340
__declspec(noinline) Object_1405B7340::Object_1405B7340(Object_1405B7340&& tOther) = default;

}

struct IAllocator_415AEB00;
struct AllocatorVtbl_140602FA0
{
    void* pSlot0;
    void* (*pAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pSlot2;
    void* pSlot3;
    void (*pFree)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_140602FA0* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140597540;
void sub_0000000140597540(Element_140597540* pFirst, Element_140597540* pLast);   // 0x0000000140597540

struct Array_140602FA0
{
    Object_1405B7340* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nNeeded);
};

// 0x0000000140602FA0
void Array_140602FA0::Reserve(unsigned long long nNeeded)
{
    if (nNeeded > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nNeeded)
            nNew = nNeeded;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        auto pfnAllocate = pAllocator->pVtbl->pAllocate;
        Object_1405B7340* pNew = static_cast<Object_1405B7340*>(pfnAllocate(pAllocator, nNew * sizeof(Object_1405B7340), 16));
        Object_1405B7340* pTo = pNew;
        for (Object_1405B7340 *pFrom = pData, *pEnd = pFrom + nSize; pFrom != pEnd; ++pTo, ++pFrom)
            new (pTo) Object_1405B7340(static_cast<Object_1405B7340&&>(*pFrom));
        sub_0000000140597540(reinterpret_cast<Element_140597540*>(pData), reinterpret_cast<Element_140597540*>(pData + nSize));
        if (!bNotOwned)
        {
            Object_1405B7340* pOld = pData;
            IAllocator_415AEB00* pFreer = sub_0000000140BB4BD0();
            pFreer->pVtbl->pFree(pFreer, pOld);
        }
        bNotOwned = 0;
        pData = pNew;
    }
}
