// Appends a zeroed 40-byte element (a shared reference, two floats and three ints) to an array and returns it, first
// growing the array by half again (at least by one) when it is full: moves the elements into the new block, destroys
// the old ones, frees the old block when the array owned it and marks the new block owned.
#include <new>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Allocator_0000000140235910
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct AllocatorObject_0000000140235910;
typedef void* (*AllocateFn_0000000140235910)(AllocatorObject_0000000140235910* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorTable_0000000140235910
{
    void* pSlot0;
    AllocateFn_0000000140235910 pfnAllocate;   // 0x08
};
struct AllocatorObject_0000000140235910
{
    AllocatorTable_0000000140235910* pTable;
};

struct RefCount_1401B1C30;
struct SharedPtr_140535F70
{
    void* pObject;                  // 0x00
    RefCount_1401B1C30* pRep;       // 0x08

    SharedPtr_140535F70() : pObject(nullptr), pRep(nullptr) {}
    SharedPtr_140535F70(SharedPtr_140535F70&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
};

struct Vector2_140535F70
{
    float x;
    float y;
};

struct Element_140535F70
{
    SharedPtr_140535F70 tShared;    // 0x00
    Vector2_140535F70 tValue;       // 0x10
    int nValue18;                   // 0x18
    int nValue1C;                   // 0x1C
    int nValue20;                   // 0x20

    Element_140535F70() = default;
    Element_140535F70(Element_140535F70&& tOther)
        : tShared(static_cast<SharedPtr_140535F70&&>(tOther.tShared)), tValue(tOther.tValue), nValue18(tOther.nValue18),
          nValue1C(tOther.nValue1C), nValue20(tOther.nValue20)
    {
    }
};

struct Element_1401B1C30;
void sub_00000001401B1C30(Element_1401B1C30* pFirst, Element_1401B1C30* pLast);   // 0x00000001401B1C30
// iblis: differs the helper destroys each element's shared reference; the element is typed locally here

struct Array_140535F70
{
    Element_140535F70* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

inline void Reserve_140535F70(Array_140535F70* pThis, unsigned long long nRequired)
{
    if (nRequired <= pThis->nCapacity)
        return;
    unsigned long long nCapacity = pThis->nCapacity + (pThis->nCapacity >> 1);
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    AllocatorObject_0000000140235910* pAllocator = (AllocatorObject_0000000140235910*)sub_0000000140BB4BD0();
    AllocateFn_0000000140235910 pfnAllocate = pAllocator->pTable->pfnAllocate;
    Element_140535F70* pNew = (Element_140535F70*)pfnAllocate(pAllocator, nCapacity * sizeof(Element_140535F70), 16);
    Element_140535F70* pOut = pNew;
    for (Element_140535F70* pIt = pThis->pData, *pEnd = pThis->pData + pThis->nCount; pIt != pEnd; ++pIt, ++pOut)
        new (pOut) Element_140535F70(static_cast<Element_140535F70&&>(*pIt));
    sub_00000001401B1C30((Element_1401B1C30*)pThis->pData, (Element_1401B1C30*)(pThis->pData + pThis->nCount));
    if (!pThis->bNotOwned)
    {
        Element_140535F70* pOld = pThis->pData;
        ((Allocator_0000000140235910*)sub_0000000140BB4BD0())->Free(pOld);
    }
    pThis->bNotOwned = 0;
    pThis->pData = pNew;
}

// 0x0000000140535F70
Element_140535F70* sub_0000000140535F70(Array_140535F70* pThis)
{
    if (pThis->nCount == pThis->nCapacity)
        Reserve_140535F70(pThis, pThis->nCapacity + 1);
    Element_140535F70* pElement = new (&pThis->pData[pThis->nCount]) Element_140535F70();
    ++pThis->nCount;
    return pElement;
}
