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

struct alignas(16) Entry_140959A50
{
    float fX;                               // 0x00
    float fY;                               // 0x04
    float fZ;                               // 0x08
    float f0C;                              // 0x0C
    float f10;                              // 0x10
    float f14;                              // 0x14
    float f18;                              // 0x18
    float f1C;                              // 0x1C

    Entry_140959A50() : fX(0.0f), fY(0.0f), fZ(0.0f), f0C(1.0f), f10(0.0f), f14(0.0f), f18(0.0f), f1C(0.0f) {}
};

struct Vector_140959A50
{
    Entry_140959A50* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Entry_140959A50* Begin() { return pData; }
    Entry_140959A50* End() { return pData + nSize; }
    // Moves [pLast, End()) down to pFirst.
    __forceinline void Erase(Entry_140959A50* pFirst, Entry_140959A50* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nMoved = End() - pLast;
            memmove(pFirst, pLast, nMoved * sizeof(Entry_140959A50));
            Entry_140959A50* pNewEnd = pFirst + nMoved;
            nSize = pNewEnd - pData;
        }
    }
    __forceinline void ResizeTo(unsigned long long nNewSize)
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
            Entry_140959A50* pNew = (Entry_140959A50*)pfnAllocate(pAllocator, nGrown * sizeof(Entry_140959A50), 16);
            Entry_140959A50* pDest = pNew;
            for (Entry_140959A50 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
                new (pDest) Entry_140959A50(*p);
            if (!bNotOwned)
            {
                Entry_140959A50* pOld = pData;
                sub_0000000140B3AC60()->Free(pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
        for (Entry_140959A50 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
            new (p) Entry_140959A50();
        nSize = nNewSize;
    }
    void Resize();
};

// Resizes the vector to 158 elements: drops those past the new size, or grows (by half again at least).
// 0x0000000140959A50
void Vector_140959A50::Resize()
{
    ResizeTo(158);
}
