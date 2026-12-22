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

struct Part00_1_1414E5F90
{
    void* p00;   // 0x00
    void* p08;   // 0x08

    __forceinline Part00_1_1414E5F90(Part00_1_1414E5F90&& o) : p00(o.p00), p08(o.p08)
    {
        o.p00 = nullptr;
        o.p08 = nullptr;
    }
};
struct Part10_2_1414E5F90
{
    void* p10;   // 0x00
    void* p18;   // 0x08

    __forceinline Part10_2_1414E5F90(Part10_2_1414E5F90&& o) : p10(o.p10), p18(o.p18)
    {
        o.p18 = nullptr;
    }
};
struct Element_1414E6380
{
    Part00_1_1414E5F90 t00;   // 0x00
    Part10_2_1414E5F90 t10;   // 0x10

    __forceinline Element_1414E6380(Element_1414E6380&& o) : t00(static_cast<Part00_1_1414E5F90&&>(o.t00)), t10(static_cast<Part10_2_1414E5F90&&>(o.t10))
    {
    }
};
void sub_00000001414E6380(Element_1414E6380* pFirst, Element_1414E6380* pLast);   // 0x00000001414E6380

struct Vector_1414E5F90
{
    Element_1414E6380* pData;                         // 0x00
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
            Element_1414E6380* pNew = (Element_1414E6380*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Element_1414E6380), 0x10);
            Element_1414E6380* pOut = pNew;
            Element_1414E6380* pEnd = pData + nSize;
            for (Element_1414E6380* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Element_1414E6380(static_cast<Element_1414E6380&&>(*p));
            sub_00000001414E6380(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline Element_1414E6380& At(unsigned long long n) { return pData[n]; }
    void PushBack(Element_1414E6380&& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001414E5F90
void Vector_1414E5F90::PushBack(Element_1414E6380&& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Element_1414E6380* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Element_1414E6380(static_cast<Element_1414E6380&&>(At(nIndex)));
    else
        new (pTo) Element_1414E6380(static_cast<Element_1414E6380&&>(tValue));
    ++nSize;
}
