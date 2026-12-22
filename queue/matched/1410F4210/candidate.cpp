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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
struct Element_1410F41A0;
void sub_00000001410EEA20(Element_1410F41A0* pElement);   // 0x00000001410EEA20

struct Handler_1410F4210
{
    virtual void Destroy(int nFlags);
};

// A function object: bit 0 of the tag set means a pointer to the heap (1 alone is empty), clear means stored in place.
struct Element_1410F41A0
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08

    __forceinline Handler_1410F4210* Get()
    {
        return (*(const unsigned char*)&nTag & 1) ? (Handler_1410F4210*)(nTag & ~1ULL) : (Handler_1410F4210*)this;
    }
    __forceinline void Clear()
    {
        if (Handler_1410F4210* p = Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    __forceinline Element_1410F41A0(Element_1410F41A0&& tOther) : nTag(1)
    {
        sub_000000014008F8C0(&nTag, &tOther.nTag);
        tOther.Clear();
    }
    __forceinline ~Element_1410F41A0() { sub_00000001410EEA20(this); }
};

struct Vector_1410F4210
{
    Element_1410F41A0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Element_1410F41A0& operator[](unsigned long long n) { return pData[n]; }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Element_1410F41A0* pNew = (Element_1410F41A0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Element_1410F41A0), 0x10);
            Element_1410F41A0* pOut = pNew;
            Element_1410F41A0* pEnd = pData + nSize;
            for (Element_1410F41A0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Element_1410F41A0(static_cast<Element_1410F41A0&&>(*p));
            pEnd = pData + nSize;
            for (Element_1410F41A0* p = pData; p != pEnd; ++p)
                p->~Element_1410F41A0();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(Element_1410F41A0&& tValue);
};

// Appends a function object, which may be one of the vector's own; it is moved from.
// 0x00000001410F4210
void Vector_1410F4210::PushBack(Element_1410F41A0&& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Element_1410F41A0* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Element_1410F41A0(static_cast<Element_1410F41A0&&>(pData[nIndex]));
    else
        new (pTo) Element_1410F41A0(static_cast<Element_1410F41A0&&>(tValue));
    ++nSize;
}
