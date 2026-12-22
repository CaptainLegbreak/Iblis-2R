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

struct String_140C6DB20;
String_140C6DB20* sub_000000014005CDA0(String_140C6DB20* pTo, const char* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs the same object seen through this vector element

struct String_140C6DB20
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x10];                     // 0x18

    String_140C6DB20(String_140C6DB20&& tOther);   // 0x000000014005D060
    __forceinline String_140C6DB20(const String_140C6DB20& tOther) { sub_000000014005CDA0(this, tOther.pData, tOther.nSize); }
};

struct Item_140C6DB20
{
    unsigned long long an00[0x28 / 8];      // 0x00
};
struct Array_140C6DB20
{
    Item_140C6DB20* pData;                          // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_140C6DB20(Array_140C6DB20&& tOther) : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) { Move(&tOther); }
    Array_140C6DB20(const Array_140C6DB20& tOther) : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) { Assign(tOther.pData, tOther.pData + tOther.nSize); }
    void Move(Array_140C6DB20* pOther);   // 0x0000000140088280
    void Assign(const Item_140C6DB20* pFirst, const Item_140C6DB20* pLast);   // 0x00000001406818C0
};

struct Element_140C6DCE0
{
    String_140C6DB20 t00;                           // 0x00
    String_140C6DB20 t28;                           // 0x28
    Array_140C6DB20 t50;                            // 0x50
    bool b68;                               // 0x68

    Element_140C6DCE0(Element_140C6DCE0&& o) : t00(static_cast<String_140C6DB20&&>(o.t00)), t28(static_cast<String_140C6DB20&&>(o.t28)), t50(static_cast<Array_140C6DB20&&>(o.t50)), b68(o.b68) {}
    Element_140C6DCE0(const Element_140C6DCE0& o) : t00(o.t00), t28(o.t28), t50(o.t50), b68(o.b68) {}
};
void sub_0000000140C6DCE0(Element_140C6DCE0* pFirst, Element_140C6DCE0* pLast);   // 0x0000000140C6DCE0

struct Vector_140C6DB20
{
    Element_140C6DCE0* pData;                         // 0x00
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
            Element_140C6DCE0* pNew = (Element_140C6DCE0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Element_140C6DCE0), 0x10);
            Element_140C6DCE0* pOut = pNew;
            Element_140C6DCE0* pEnd = pData + nSize;
            for (Element_140C6DCE0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Element_140C6DCE0(static_cast<Element_140C6DCE0&&>(*p));
            sub_0000000140C6DCE0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Element_140C6DCE0& EmplaceBack(const Element_140C6DCE0& tValue);
};

// Appends an element and returns it.
// 0x0000000140C6DB20
Element_140C6DCE0& Vector_140C6DB20::EmplaceBack(const Element_140C6DCE0& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Element_140C6DCE0* pTo = pData + nSize;
    new (pTo) Element_140C6DCE0(tValue);
    ++nSize;
    return *pTo;
}
