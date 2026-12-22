#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14051E470
{
    char ab00[0x70];                        // 0x00
};
void sub_000000014051E6F0(Element_14051E470* pTo, Element_14051E470* pFrom);   // 0x000000014051E6F0
void sub_000000014051E470(Element_14051E470* pFirst, Element_14051E470* pLast);   // 0x000000014051E470

struct Vector_000000014051D640
{
    Element_14051E470* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x000000014051D640
void Vector_000000014051D640::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Element_14051E470* pNew = (Element_14051E470*)pfnAllocate(pAllocator, nNew * sizeof(Element_14051E470), 16);
        Element_14051E470* pOut = pNew;
        Element_14051E470* pEnd = pData + nSize;
        for (Element_14051E470* p = pData; p != pEnd; ++pOut, ++p)
            sub_000000014051E6F0(pOut, p);
        sub_000000014051E470(pData, pData + nSize);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
