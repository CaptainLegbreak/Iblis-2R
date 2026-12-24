// Grows an array of 104-byte elements (two strings, an int and two qwords), copying the elements to hold at least nRequired (by half again, at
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

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_1400357E0(const String_1400357E0& tOther)
    {
        sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
    }
    ~String_1400357E0()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            ((Allocator_00000001401F0BC0*)sub_0000000140B3AC60())->Free(pOld);
        }
    }
};

struct Element_140BDB3A0
{
    String_1400357E0 tFirst;        // 0x00
    String_1400357E0 tSecond;       // 0x28
    int nValue50;                   // 0x50
    unsigned long long nValue58;    // 0x58
    unsigned long long nValue60;    // 0x60
};

template <typename T> inline void DestroyRange_140BDB3A0(T* pFirst, T* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~T();
}

struct Array_140BDB3A0
{
    Element_140BDB3A0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x0000000140BDB3A0
void sub_0000000140BDB3A0(Array_140BDB3A0* pThis, unsigned long long nRequired)
{
    if (nRequired <= pThis->nCapacity)
        return;
    unsigned long long nCapacity = (pThis->nCapacity >> 1) + pThis->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    AllocatorObject_00000001401F0BC0* pAllocator = (AllocatorObject_00000001401F0BC0*)sub_0000000140B3AC60();
    AllocateFn_00000001401F0BC0 pfnAllocate = pAllocator->pTable->pfnAllocate;
    Element_140BDB3A0* pNew = (Element_140BDB3A0*)pfnAllocate(pAllocator, nCapacity * sizeof(Element_140BDB3A0), 16);
    Element_140BDB3A0* pOut = pNew;
    for (Element_140BDB3A0* pIt = pThis->pData, *pEnd = pThis->pData + pThis->nCount; pIt != pEnd; ++pIt, ++pOut)
        new (pOut) Element_140BDB3A0(*pIt);
    DestroyRange_140BDB3A0(pThis->pData, pThis->pData + pThis->nCount);
    if (!pThis->bNotOwned)
    {
        Element_140BDB3A0* pOld = pThis->pData;
        ((Allocator_00000001401F0BC0*)sub_0000000140B3AC60())->Free(pOld);
    }
    pThis->pData = pNew;
    pThis->bNotOwned = 0;
}
