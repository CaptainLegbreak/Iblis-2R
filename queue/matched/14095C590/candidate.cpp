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

struct Entry_14095C590
{
    float fX;                               // 0x00
    float fY;                               // 0x04
    int n08;                                // 0x08
};

struct Vector_14095C590
{
    Entry_14095C590* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Entry_14095C590* Begin() { return pData; }
    Entry_14095C590* End() { return pData + nSize; }
    // Moves [pLast, End()) down to pFirst.
    __forceinline void Erase(Entry_14095C590* pFirst, Entry_14095C590* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nMoved = End() - pLast;
            memmove(pFirst, pLast, nMoved * sizeof(Entry_14095C590));
            Entry_14095C590* pNewEnd = pFirst + nMoved;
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
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
                (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
            Entry_14095C590* pNew = (Entry_14095C590*)pfnAllocate(pAllocator, nGrown * sizeof(Entry_14095C590), 16);
            Entry_14095C590* pDest = pNew;
            for (Entry_14095C590 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
                new (pDest) Entry_14095C590(*p);
            if (!bNotOwned)
            {
                Entry_14095C590* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
        for (Entry_14095C590 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
            new (p) Entry_14095C590();
        nSize = nNewSize;
    }
    void Resize();
};

// Resizes the vector to 9 elements: drops those past the new size, or grows (by half again at least).
// 0x000000014095C590
void Vector_14095C590::Resize()
{
    ResizeTo(9);
}
