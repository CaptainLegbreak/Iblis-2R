// Grows an array of 104-byte elements (two strings, an int and two qwords), copying the elements to hold at least nRequired (by half again, at
// least to nRequired): moves the elements into the new block, destroys the old ones, frees the old block when the
// array owned it and marks the new block owned.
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

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890(const String_140035890& tOther)
    {
        sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
    }
    ~String_140035890()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            ((Allocator_0000000140235910*)sub_0000000140BB4BD0())->Free(pOld);
        }
    }
};

struct Element_140C567A0
{
    String_140035890 tFirst;        // 0x00
    String_140035890 tSecond;       // 0x28
    int nValue50;                   // 0x50
    unsigned long long nValue58;    // 0x58
    unsigned long long nValue60;    // 0x60
};

template <typename T> inline void DestroyRange_140C567A0(T* pFirst, T* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~T();
}

struct Array_140C567A0
{
    Element_140C567A0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x0000000140C567A0
void sub_0000000140C567A0(Array_140C567A0* pThis, unsigned long long nRequired)
{
    if (nRequired <= pThis->nCapacity)
        return;
    unsigned long long nCapacity = (pThis->nCapacity >> 1) + pThis->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    AllocatorObject_0000000140235910* pAllocator = (AllocatorObject_0000000140235910*)sub_0000000140BB4BD0();
    AllocateFn_0000000140235910 pfnAllocate = pAllocator->pTable->pfnAllocate;
    Element_140C567A0* pNew = (Element_140C567A0*)pfnAllocate(pAllocator, nCapacity * sizeof(Element_140C567A0), 16);
    Element_140C567A0* pOut = pNew;
    for (Element_140C567A0* pIt = pThis->pData, *pEnd = pThis->pData + pThis->nCount; pIt != pEnd; ++pIt, ++pOut)
        new (pOut) Element_140C567A0(*pIt);
    DestroyRange_140C567A0(pThis->pData, pThis->pData + pThis->nCount);
    if (!pThis->bNotOwned)
    {
        Element_140C567A0* pOld = pThis->pData;
        ((Allocator_0000000140235910*)sub_0000000140BB4BD0())->Free(pOld);
    }
    pThis->pData = pNew;
    pThis->bNotOwned = 0;
}
