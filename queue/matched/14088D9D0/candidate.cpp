// Grows an array of 192-byte elements (two bytes, six ints, five qwords and an inline-buffer string) to hold at least nRequired (by half again, at
// least to nRequired): moves the elements into the new block, destroys the old ones, frees the old block when the
// array owned it and marks the new block owned.
#include <new>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Allocator_00000001401F0BC0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct AllocatorObject_00000001401F0BC0;
typedef void* (*AllocateFn_00000001401F0BC0)(AllocatorObject_00000001401F0BC0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorTable_00000001401F0BC0
{
    void* pSlot0;
    AllocateFn_00000001401F0BC0 pfnAllocate;   // 0x08
};
struct AllocatorObject_00000001401F0BC0
{
    AllocatorTable_00000001401F0BC0* pTable;
};

// A string with a 96-byte buffer inside it (sub_000000014088E300 is its move constructor).
struct String_14088E300
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x60];                 // 0x18
    String_14088E300(String_14088E300&& tOther);   // 0x000000014088E300
};

struct Element_14088D9D0
{
    unsigned char nValue00;             // 0x00
    unsigned char nValue01;             // 0x01
    int nValue04;                       // 0x04
    int nValue08;                       // 0x08
    int nValue0C;                       // 0x0C
    int nValue10;                       // 0x10
    int nValue14;                       // 0x14
    int nValue18;                       // 0x18
    unsigned long long nValue20;        // 0x20
    unsigned long long nValue28;        // 0x28
    unsigned long long nValue30;        // 0x30
    unsigned long long nValue38;        // 0x38
    unsigned long long nValue40;        // 0x40
    String_14088E300 tText;             // 0x48

    Element_14088D9D0(Element_14088D9D0&& tOther)
        : nValue00(tOther.nValue00), nValue01(tOther.nValue01), nValue04(tOther.nValue04), nValue08(tOther.nValue08),
          nValue0C(tOther.nValue0C), nValue10(tOther.nValue10), nValue14(tOther.nValue14), nValue18(tOther.nValue18),
          nValue20(tOther.nValue20), nValue28(tOther.nValue28), nValue30(tOther.nValue30), nValue38(tOther.nValue38),
          nValue40(tOther.nValue40), tText(static_cast<String_14088E300&&>(tOther.tText))
    {
    }
};

struct Element_14088E0C0;
void sub_000000014088E0C0(Element_14088E0C0* pFirst, Element_14088E0C0* pLast);   // 0x000000014088E0C0
// iblis: differs the destroy helper types the element by the buffer it frees; the full element is typed here

struct Array_14088D9D0
{
    Element_14088D9D0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x000000014088D9D0
void sub_000000014088D9D0(Array_14088D9D0* pThis, unsigned long long nRequired)
{
    if (nRequired <= pThis->nCapacity)
        return;
    unsigned long long nCapacity = (pThis->nCapacity >> 1) + pThis->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    AllocatorObject_00000001401F0BC0* pAllocator = (AllocatorObject_00000001401F0BC0*)sub_0000000140B3AC60();
    AllocateFn_00000001401F0BC0 pfnAllocate = pAllocator->pTable->pfnAllocate;
    Element_14088D9D0* pNew = (Element_14088D9D0*)pfnAllocate(pAllocator, nCapacity * sizeof(Element_14088D9D0), 16);
    Element_14088D9D0* pOut = pNew;
    for (Element_14088D9D0* pIt = pThis->pData, *pEnd = pThis->pData + pThis->nCount; pIt != pEnd; ++pIt, ++pOut)
        new (pOut) Element_14088D9D0(static_cast<Element_14088D9D0&&>(*pIt));
    sub_000000014088E0C0((Element_14088E0C0*)pThis->pData, (Element_14088E0C0*)(pThis->pData + pThis->nCount));
    if (!pThis->bNotOwned)
    {
        Element_14088D9D0* pOld = pThis->pData;
        ((Allocator_00000001401F0BC0*)sub_0000000140B3AC60())->Free(pOld);
    }
    pThis->pData = pNew;
    pThis->bNotOwned = 0;
}
