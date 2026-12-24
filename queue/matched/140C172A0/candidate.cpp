#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Message_140C172A0
{
    unsigned long long an00[0xA8 / 8];      // 0x00

    Message_140C172A0();   // 0x0000000140CF1C80
};

struct Object_0000000140C19760
{
    Message_140C172A0 tMessage;                     // 0x00
    int nStatus = 0;                        // 0xA8

    Object_0000000140C19760() = default;
    Object_0000000140C19760(const Object_0000000140C19760& tOther);   // 0x0000000140C1A0A0
    Object_0000000140C19760& operator=(const Object_0000000140C19760& tOther);
};
void sub_0000000140C19760(Object_0000000140C19760* pFirst, Object_0000000140C19760* pLast);   // 0x0000000140C19760

inline void Destroy(Object_0000000140C19760* pFirst, Object_0000000140C19760* pLast) { sub_0000000140C19760(pFirst, pLast); }

struct Vector_140C172A0
{
    Object_0000000140C19760* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Object_0000000140C19760* Begin() { return pData; }
    Object_0000000140C19760* End() { return pData + nSize; }
    // Moves [pLast, End()) down to pFirst.
    __forceinline void Erase(Object_0000000140C19760* pFirst, Object_0000000140C19760* pLast)
    {
        if (pFirst != pLast)
        {
            Object_0000000140C19760* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = *pLast;
            Destroy(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: drops the elements past the new size, or grows (by half again at least).
// 0x0000000140C172A0
void Vector_140C172A0::Resize(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
    {
        Erase(Begin() + nNewSize, End());
        return;
    }
    if (nNewSize <= nSize)
        return;
    if (nNewSize > nCapacity)
    {
        unsigned long long nGrown = (nCapacity >> 1) + nCapacity;
        if (nGrown < nNewSize)
            nGrown = nNewSize;
        nCapacity = nGrown;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Object_0000000140C19760* pNew = (Object_0000000140C19760*)pfnAllocate(pAllocator, nGrown * sizeof(Object_0000000140C19760), 16);
        Object_0000000140C19760* pDest = pNew;
        for (Object_0000000140C19760 *p = pData, *pEnd = pData + nSize; p != pEnd; ++pDest, ++p)
            new (pDest) Object_0000000140C19760(*p);
        Destroy(pData, pData + nSize);
        if (!bNotOwned)
        {
            Object_0000000140C19760* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Object_0000000140C19760 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Object_0000000140C19760();
    nSize = nNewSize;
}
