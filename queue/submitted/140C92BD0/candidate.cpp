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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Message_140C92BD0
{
    unsigned long long an00[0xA8 / 8];      // 0x00

    Message_140C92BD0();   // 0x0000000140D75F50
};

struct Object_0000000140C95090
{
    Message_140C92BD0 tMessage;                     // 0x00
    int nStatus = 0;                        // 0xA8

    Object_0000000140C95090() = default;
    Object_0000000140C95090(const Object_0000000140C95090& tOther);   // 0x0000000140C959D0
    Object_0000000140C95090& operator=(const Object_0000000140C95090& tOther);
};
void sub_0000000140C95090(Object_0000000140C95090* pFirst, Object_0000000140C95090* pLast);   // 0x0000000140C95090

inline void Destroy(Object_0000000140C95090* pFirst, Object_0000000140C95090* pLast) { sub_0000000140C95090(pFirst, pLast); }

struct Vector_140C92BD0
{
    Object_0000000140C95090* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Object_0000000140C95090* Begin() { return pData; }
    Object_0000000140C95090* End() { return pData + nSize; }
    // Moves [pLast, End()) down to pFirst.
    __forceinline void Erase(Object_0000000140C95090* pFirst, Object_0000000140C95090* pLast)
    {
        if (pFirst != pLast)
        {
            Object_0000000140C95090* pNewEnd = pFirst;
            for (; pLast != End(); ++pLast, ++pNewEnd)
                *pNewEnd = *pLast;
            Destroy(pNewEnd, End());
            nSize = pNewEnd - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: drops the elements past the new size, or grows (by half again at least).
// 0x0000000140C92BD0
void Vector_140C92BD0::Resize(unsigned long long nNewSize)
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
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Object_0000000140C95090* pNew = (Object_0000000140C95090*)pfnAllocate(pAllocator, nGrown * sizeof(Object_0000000140C95090), 16);
        Object_0000000140C95090* pDest = pNew;
        for (Object_0000000140C95090 *p = pData, *pEnd = pData + nSize; p != pEnd; ++pDest, ++p)
            new (pDest) Object_0000000140C95090(*p);
        Destroy(pData, pData + nSize);
        if (!bNotOwned)
        {
            Object_0000000140C95090* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Object_0000000140C95090 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Object_0000000140C95090();
    nSize = nNewSize;
}
