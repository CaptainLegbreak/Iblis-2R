#include <string.h>
struct String_140AB6270
{
    unsigned long long nTag;
    char aData[24];
    String_140AB6270(String_140AB6270&&);   // 0x0000000140AB6270
};

struct Adapter_140AB83B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p);
};
struct Array_140AB8220;
struct Element_140AB8220
{
    int a00[0x0B];
};
void sub_0000000140AB8220(Array_140AB8220* pArray, unsigned int nMinCapacity);   // 0x0000000140AB8220

struct ElementArray_140AB83B0
{
    Adapter_140AB83B0* pOwner;      // 0x00
    Element_140AB8220* pData;             // 0x08
    unsigned int nCount;            // 0x10
    unsigned int nCapacity;         // 0x14

    ElementArray_140AB83B0(ElementArray_140AB83B0&& rOther)
    {
        pOwner = rOther.pOwner;
        pData = nullptr;
        nCount = 0;
        nCapacity = 0;
        sub_0000000140AB8220(reinterpret_cast<Array_140AB8220*>(this), 0);
        if (pOwner == rOther.pOwner)
        {
            pOwner->Free(pData);
            pData = rOther.pData;
            nCount = rOther.nCount;
            nCapacity = rOther.nCapacity;
            rOther.pData = nullptr;
            rOther.nCount = 0;
            rOther.nCapacity = 0;
        }
        else
        {
            sub_0000000140AB8220(reinterpret_cast<Array_140AB8220*>(this), rOther.nCount);
            Element_140AB8220* p = pData;
            unsigned long long n = rOther.nCount;
            if (n)
                memcpy(p, rOther.pData, n * sizeof(Element_140AB8220));
            pData = p;
            nCount = rOther.nCount;
        }
    }
};

struct Range_140AB83B0
{
    int a[5];
};

struct Entry_140AB83B0
{
    String_140AB6270 tName;                 // 0x00
    Range_140AB83B0 t20;                    // 0x20
    Range_140AB83B0 t34;                    // 0x34
    String_140AB6270 tPath;                 // 0x48
    ElementArray_140AB83B0 tParts;          // 0x68

    Entry_140AB83B0(Entry_140AB83B0&& rOther);
};

// Move constructor.
// 0x0000000140AB83B0
Entry_140AB83B0::Entry_140AB83B0(Entry_140AB83B0&& rOther)
    : tName(static_cast<String_140AB6270&&>(rOther.tName)),
      t20(rOther.t20),
      t34(rOther.t34),
      tPath(static_cast<String_140AB6270&&>(rOther.tPath)),
      tParts(static_cast<ElementArray_140AB83B0&&>(rOther.tParts))
{
}
