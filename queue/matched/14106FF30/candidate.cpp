// iblis: std:c++17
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

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
struct Element_14106FEC0;
void sub_000000014106A740(Element_14106FEC0* pElement);   // 0x000000014106A740

struct Handler_14106FF30
{
    virtual void Destroy(int nFlags);
};

// A function object: bit 0 of the tag set means a pointer to the heap (1 alone is empty), clear means stored in place.
struct Element_14106FEC0
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08

    __forceinline Handler_14106FF30* Get()
    {
        return (*(const unsigned char*)&nTag & 1) ? (Handler_14106FF30*)(nTag & ~1ULL) : (Handler_14106FF30*)this;
    }
    __forceinline void Clear()
    {
        if (Handler_14106FF30* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    __forceinline Element_14106FEC0(Element_14106FEC0&& tOther) : nTag(1)
    {
        sub_000000014007FF80(&nTag, &tOther.nTag);
        tOther.Clear();
    }
    __forceinline ~Element_14106FEC0() { sub_000000014106A740(this); }
};

struct Vector_14106FF30
{
    Element_14106FEC0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Element_14106FEC0& operator[](unsigned long long n) { return pData[n]; }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Element_14106FEC0* pNew = (Element_14106FEC0*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Element_14106FEC0), 0x10);
            Element_14106FEC0* pOut = pNew;
            Element_14106FEC0* pEnd = pData + nSize;
            for (Element_14106FEC0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Element_14106FEC0(static_cast<Element_14106FEC0&&>(*p));
            pEnd = pData + nSize;
            for (Element_14106FEC0* p = pData; p != pEnd; ++p)
                p->~Element_14106FEC0();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(Element_14106FEC0&& tValue);
};

// Appends a function object, which may be one of the vector's own; it is moved from.
// 0x000000014106FF30
void Vector_14106FF30::PushBack(Element_14106FEC0&& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Element_14106FEC0* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Element_14106FEC0(static_cast<Element_14106FEC0&&>(pData[nIndex]));
    else
        new (pTo) Element_14106FEC0(static_cast<Element_14106FEC0&&>(tValue));
    ++nSize;
}
