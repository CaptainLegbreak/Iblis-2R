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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1404B0140
{
    char ab00[0x70];                        // 0x00
};
void sub_00000001404B03C0(Element_1404B0140* pTo, Element_1404B0140* pFrom);   // 0x00000001404B03C0
void sub_00000001404B0140(Element_1404B0140* pFirst, Element_1404B0140* pLast);   // 0x00000001404B0140

struct Vector_00000001404AF310
{
    Element_1404B0140* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x00000001404AF310
void Vector_00000001404AF310::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Element_1404B0140* pNew = (Element_1404B0140*)pfnAllocate(pAllocator, nNew * sizeof(Element_1404B0140), 16);
        Element_1404B0140* pOut = pNew;
        Element_1404B0140* pEnd = pData + nSize;
        for (Element_1404B0140* p = pData; p != pEnd; ++pOut, ++p)
            sub_00000001404B03C0(pOut, p);
        sub_00000001404B0140(pData, pData + nSize);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
