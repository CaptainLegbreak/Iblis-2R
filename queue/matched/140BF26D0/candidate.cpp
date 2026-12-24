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

struct String_140BF26D0;
String_140BF26D0* sub_000000014005CDB0(String_140BF26D0* pTo, const char* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs the same object seen through this vector element

struct String_140BF26D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x10];                     // 0x18

    String_140BF26D0(String_140BF26D0&& tOther);   // 0x000000014005D040
    __forceinline String_140BF26D0(const String_140BF26D0& tOther) { sub_000000014005CDB0(this, tOther.pData, tOther.nSize); }
};

struct Item_140BF26D0
{
    unsigned long long an00[0x28 / 8];      // 0x00
};
struct Array_140BF26D0
{
    Item_140BF26D0* pData;                          // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_140BF26D0(Array_140BF26D0&& tOther) : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) { Move(&tOther); }
    Array_140BF26D0(const Array_140BF26D0& tOther) : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) { Assign(tOther.pData, tOther.pData + tOther.nSize); }
    void Move(Array_140BF26D0* pOther);   // 0x0000000140079430
    void Assign(const Item_140BF26D0* pFirst, const Item_140BF26D0* pLast);   // 0x0000000140611F10
};

struct Element_140BF2890
{
    String_140BF26D0 t00;                           // 0x00
    String_140BF26D0 t28;                           // 0x28
    Array_140BF26D0 t50;                            // 0x50
    bool b68;                               // 0x68

    Element_140BF2890(Element_140BF2890&& o) : t00(static_cast<String_140BF26D0&&>(o.t00)), t28(static_cast<String_140BF26D0&&>(o.t28)), t50(static_cast<Array_140BF26D0&&>(o.t50)), b68(o.b68) {}
    Element_140BF2890(const Element_140BF2890& o) : t00(o.t00), t28(o.t28), t50(o.t50), b68(o.b68) {}
};
void sub_0000000140BF2890(Element_140BF2890* pFirst, Element_140BF2890* pLast);   // 0x0000000140BF2890

struct Vector_140BF26D0
{
    Element_140BF2890* pData;                         // 0x00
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
            Element_140BF2890* pNew = (Element_140BF2890*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Element_140BF2890), 0x10);
            Element_140BF2890* pOut = pNew;
            Element_140BF2890* pEnd = pData + nSize;
            for (Element_140BF2890* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Element_140BF2890(static_cast<Element_140BF2890&&>(*p));
            sub_0000000140BF2890(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Element_140BF2890& EmplaceBack(const Element_140BF2890& tValue);
};

// Appends an element and returns it.
// 0x0000000140BF26D0
Element_140BF2890& Vector_140BF26D0::EmplaceBack(const Element_140BF2890& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Element_140BF2890* pTo = pData + nSize;
    new (pTo) Element_140BF2890(tValue);
    ++nSize;
    return *pTo;
}
