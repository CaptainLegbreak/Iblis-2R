// iblis: std:c++17
#include <atomic>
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

// A growable array with room for 32 elements inside it.
struct Inline_1408FD0D0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: the storage is not owned
    unsigned long long aLocal[32];          // 0x18

    Inline_1408FD0D0()
    {
        nSize = 0;
        pData = aLocal;
        nCapacity = 32 | 0x8000000000000000ull;
    }
    Inline_1408FD0D0(const Inline_1408FD0D0& tOther) : Inline_1408FD0D0() { Assign(&tOther); }
    void Assign(const Inline_1408FD0D0* pOther);   // 0x00000001401EBDB0
};

struct Element_1408FD400
{
    unsigned long long n00;                 // 0x00
    Inline_1408FD0D0 t08;                           // 0x08
};
void sub_00000001408FD400(Element_1408FD400* pFirst, Element_1408FD400* pLast);   // 0x00000001408FD400

struct Vector_1408FD0D0
{
    Element_1408FD400* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Element_1408FD400* pNew = (Element_1408FD400*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Element_1408FD400), 0x10);
            Element_1408FD400* pOut = pNew;
            Element_1408FD400* pEnd = pData + nSize;
            for (Element_1408FD400* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Element_1408FD400(static_cast<Element_1408FD400&&>(*p));
            sub_00000001408FD400(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Element_1408FD400& EmplaceBack();
};

// Appends an empty element and returns it.
// 0x00000001408FD0D0
Element_1408FD400& Vector_1408FD0D0::EmplaceBack()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Element_1408FD400* pTo = pData + nSize;
    new (pTo) Element_1408FD400();
    ++nSize;
    return *pTo;
}
