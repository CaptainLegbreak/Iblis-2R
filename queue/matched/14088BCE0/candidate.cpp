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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A growable array with room for 32 elements inside it.
struct Inline_14088BCE0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: the storage is not owned
    unsigned long long aLocal[32];          // 0x18

    Inline_14088BCE0()
    {
        nSize = 0;
        pData = aLocal;
        nCapacity = 32 | 0x8000000000000000ull;
    }
    Inline_14088BCE0(const Inline_14088BCE0& tOther) : Inline_14088BCE0() { Assign(&tOther); }
    void Assign(const Inline_14088BCE0* pOther);   // 0x00000001401A97E0
};

struct Element_14088C010
{
    unsigned long long n00;                 // 0x00
    Inline_14088BCE0 t08;                           // 0x08
};
void sub_000000014088C010(Element_14088C010* pFirst, Element_14088C010* pLast);   // 0x000000014088C010

struct Vector_14088BCE0
{
    Element_14088C010* pData;                         // 0x00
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
            Element_14088C010* pNew = (Element_14088C010*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Element_14088C010), 0x10);
            Element_14088C010* pOut = pNew;
            Element_14088C010* pEnd = pData + nSize;
            for (Element_14088C010* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Element_14088C010(static_cast<Element_14088C010&&>(*p));
            sub_000000014088C010(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Element_14088C010& EmplaceBack();
};

// Appends an empty element and returns it.
// 0x000000014088BCE0
Element_14088C010& Vector_14088BCE0::EmplaceBack()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Element_14088C010* pTo = pData + nSize;
    new (pTo) Element_14088C010();
    ++nSize;
    return *pTo;
}
