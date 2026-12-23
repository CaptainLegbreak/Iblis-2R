// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

#include <new>

extern const char g_00000001417364A8[];   // 0x00000001417364A8

struct String_140035890;
struct View_1404D54C0;
struct View_1404DF960;
String_140035890* sub_00000001404D54C0(String_140035890* pString, const View_1404D54C0* pView);   // 0x00000001404D54C0
String_140035890* sub_00000001404DF960(String_140035890* pString, const View_1404DF960* pView);   // 0x00000001404DF960
struct Element_1404D53A0;
Element_1404D53A0* sub_00000001404D53A0(const Element_1404D53A0* pFirst, const Element_1404D53A0* pLast,
                                        Element_1404D53A0* pDest);   // 0x00000001404D53A0
struct D2Object1404CDBA0Strc;
void sub_00000001404CDBA0(D2Object1404CDBA0Strc* pObject);   // 0x00000001404CDBA0

// A string with room for 0x3C characters inside.
struct Name_1404DF480
{
    char aStorage[0x58];
    Name_1404DF480(const Name_1404DF480& tOther)
    {
        sub_00000001404D54C0(reinterpret_cast<String_140035890*>(this), reinterpret_cast<const View_1404D54C0*>(&tOther));
    }
};
// A string with room for 0x7C characters inside.
struct Text_1404DF480
{
    char aStorage[0x98];
    Text_1404DF480(const Text_1404DF480& tOther)
    {
        sub_00000001404DF960(reinterpret_cast<String_140035890*>(this), reinterpret_cast<const View_1404DF960*>(&tOther));
    }
};

struct Element_1404DF480
{
    char aStorage[0x78];
};

// An array with room for 8 elements inside; the capacity's top bit marks the inline storage.
struct Array_1404DF480
{
    Element_1404DF480* pData;                   // 0x00
    long long nCount;                           // 0x08
    unsigned long long nCapacity;               // 0x10
    Element_1404DF480 aInline[8];               // 0x18

    Array_1404DF480(const Array_1404DF480& tOther)
    {
        nCapacity = 0x8000000000000008ull;
        nCount = 0;
        pData = aInline;
        Assign(tOther.pData, tOther.pData + tOther.nCount);
    }
    void Assign(const Element_1404DF480* pFirst, const Element_1404DF480* pLast)
    {
        unsigned long long nNew = pLast - pFirst;
        if (nNew != 0)
        {
            if (nNew > 8)
            {
                Element_1404DF480* const pNew = static_cast<Element_1404DF480*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Element_1404DF480), 8));
                pData = pNew;
                nCapacity = nNew & 0x7FFFFFFFFFFFFFFFull;
            }
            sub_00000001404D53A0(reinterpret_cast<const Element_1404D53A0*>(pFirst), reinterpret_cast<const Element_1404D53A0*>(pLast),
                                 reinterpret_cast<Element_1404D53A0*>(pData));
            nCount = nNew;
        }
    }
};

// The record's own data after the base part.
struct Data_1404DF860
{
    Name_1404DF480 tName;                       // 0x00
    Text_1404DF480 tText;                       // 0x58
    int nF0;                                    // 0xF0
    unsigned long long nF8;                     // 0xF8
    unsigned long long n100;                    // 0x100
    bool b108;                                  // 0x108
    bool b109;                                  // 0x109
    int n10C;                                   // 0x10C
    Array_1404DF480 tItems;                     // 0x110

    Data_1404DF860(const Data_1404DF860& tOther)
        : tName(tOther.tName), tText(tOther.tText), nF0(tOther.nF0), nF8(tOther.nF8), n100(tOther.n100),
          b108(tOther.b108), b109(tOther.b109), n10C(tOther.n10C), tItems(tOther.tItems)
    {
    }
};

struct Record_1404DF860;
struct RecordVtbl_1404DF480
{
    void (*pfnDestroy)(Record_1404DF860* pThis, unsigned int nFlags);
};
struct Base_1404DF860
{
    const RecordVtbl_1404DF480* pVtbl;          // 0x00
    int n08;                                    // 0x08
    unsigned long long n10;                     // 0x10
    unsigned long long n18;                     // 0x18
    unsigned long long n20;                     // 0x20
    int n28;                                    // 0x28

    Base_1404DF860(const Base_1404DF860& tOther)
        : n08(tOther.n08), n10(tOther.n10), n18(tOther.n18), n20(tOther.n20), n28(tOther.n28)
    {
        pVtbl = reinterpret_cast<const RecordVtbl_1404DF480*>(g_00000001417364A8);
    }
};
struct Record_1404DF860 : Base_1404DF860
{
    Data_1404DF860 tData;                       // 0x30

    Record_1404DF860(const Record_1404DF860& tOther) : Base_1404DF860(tOther), tData(tOther.tData) {}
    Record_1404DF860(Record_1404DF860&& tOther);   // 0x00000001404DF860
    ~Record_1404DF860() { sub_00000001404CDBA0(reinterpret_cast<D2Object1404CDBA0Strc*>(&tData)); }
    void Destroy() { pVtbl->pfnDestroy(this, 0); }
};
struct Record_1404DFB40
{
    Record_1404DFB40& operator=(Record_1404DFB40&& tOther);   // 0x00000001404DFB40
};
inline void Move(Record_1404DF860& tTo, Record_1404DF860& tFrom)
{
    reinterpret_cast<Record_1404DFB40&>(tTo) = reinterpret_cast<Record_1404DFB40&&>(tFrom);
}

// A record that may be absent.
inline bool Both(bool a, bool b) { return a && b; }
struct Optional_1404DF480
{
    union
    {
        Record_1404DF860 tValue;                // 0x000
    };
    bool bHas;                                  // 0x518

    explicit Optional_1404DF480(const Record_1404DF860& tFrom) : bHas(true) { new (&tValue) Record_1404DF860(tFrom); }
    ~Optional_1404DF480()
    {
        if (bHas)
            tValue.Destroy();
    }
    void Reset()
    {
        if (bHas)
            tValue.Destroy();
        bHas = false;
    }
    void Emplace(Record_1404DF860& tFrom)
    {
        new (&tValue) Record_1404DF860(static_cast<Record_1404DF860&&>(tFrom));
        bHas = true;
    }
    void Swap(Optional_1404DF480& tOther)
    {
        const bool bMine = bHas;
        if (Both(bMine, tOther.bHas))
        {
            Record_1404DF860 tSaved(static_cast<Record_1404DF860&&>(tValue));
            Move(tValue, tOther.tValue);
            Move(tOther.tValue, tSaved);
        }
        else if (bMine)
        {
            tOther.Emplace(tValue);
            Reset();
        }
        else if (tOther.bHas)
        {
            Emplace(tOther.tValue);
            tOther.Reset();
        }
    }
    Optional_1404DF480& sub_00000001404DF480(const Record_1404DF860& tFrom);
};

// Replaces the value with a copy of the given record: the copy is built aside and swapped in.
// 0x00000001404DF480
Optional_1404DF480& Optional_1404DF480::sub_00000001404DF480(const Record_1404DF860& tFrom)
{
    Optional_1404DF480(tFrom).Swap(*this);
    return *this;
}
