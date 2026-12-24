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

struct Part00_1_141457960
{
    void* p00;   // 0x00
    void* p08;   // 0x08

    __forceinline Part00_1_141457960(Part00_1_141457960&& o) : p00(o.p00), p08(o.p08)
    {
        o.p00 = nullptr;
        o.p08 = nullptr;
    }
};
struct Part10_2_141457960
{
    void* p10;   // 0x00
    void* p18;   // 0x08

    __forceinline Part10_2_141457960(Part10_2_141457960&& o) : p10(o.p10), p18(o.p18)
    {
        o.p18 = nullptr;
    }
};
struct Element_141457D50
{
    Part00_1_141457960 t00;   // 0x00
    Part10_2_141457960 t10;   // 0x10

    __forceinline Element_141457D50(Element_141457D50&& o) : t00(static_cast<Part00_1_141457960&&>(o.t00)), t10(static_cast<Part10_2_141457960&&>(o.t10))
    {
    }
};
void sub_0000000141457D50(Element_141457D50* pFirst, Element_141457D50* pLast);   // 0x0000000141457D50

struct Vector_141457960
{
    Element_141457D50* pData;                         // 0x00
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
            Element_141457D50* pNew = (Element_141457D50*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Element_141457D50), 0x10);
            Element_141457D50* pOut = pNew;
            Element_141457D50* pEnd = pData + nSize;
            for (Element_141457D50* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Element_141457D50(static_cast<Element_141457D50&&>(*p));
            sub_0000000141457D50(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline Element_141457D50& At(unsigned long long n) { return pData[n]; }
    void PushBack(Element_141457D50&& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x0000000141457960
void Vector_141457960::PushBack(Element_141457D50&& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Element_141457D50* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Element_141457D50(static_cast<Element_141457D50&&>(At(nIndex)));
    else
        new (pTo) Element_141457D50(static_cast<Element_141457D50&&>(tValue));
    ++nSize;
}
