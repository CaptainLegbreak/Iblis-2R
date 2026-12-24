// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

#include <new>

struct RecordVtbl_140492CA0;
extern const RecordVtbl_140492CA0 g_00000001416499E8;   // 0x00000001416499E8

struct String_1400357E0;
struct View_140488DA0;
struct View_140493180;
String_1400357E0* sub_0000000140488DA0(String_1400357E0* pString, const View_140488DA0* pView);   // 0x0000000140488DA0
String_1400357E0* sub_0000000140493180(String_1400357E0* pString, const View_140493180* pView);   // 0x0000000140493180
struct Element_140488C80;
Element_140488C80* sub_0000000140488C80(const Element_140488C80* pFirst, const Element_140488C80* pLast,
                                        Element_140488C80* pDest);   // 0x0000000140488C80
struct D2Object1404817F0Strc;
void sub_00000001404817F0(D2Object1404817F0Strc* pObject);   // 0x00000001404817F0

// A string with room for 0x3C characters inside.
struct Name_140492CA0
{
    char aStorage[0x58];
    Name_140492CA0(const Name_140492CA0& tOther)
    {
        sub_0000000140488DA0(reinterpret_cast<String_1400357E0*>(this), reinterpret_cast<const View_140488DA0*>(&tOther));
    }
};
// A string with room for 0x7C characters inside.
struct Text_140492CA0
{
    char aStorage[0x98];
    Text_140492CA0(const Text_140492CA0& tOther)
    {
        sub_0000000140493180(reinterpret_cast<String_1400357E0*>(this), reinterpret_cast<const View_140493180*>(&tOther));
    }
};

struct Element_140492CA0
{
    char aStorage[0x78];
};

// An array with room for 8 elements inside; the capacity's top bit marks the inline storage.
struct Array_140492CA0
{
    Element_140492CA0* pData;                   // 0x00
    long long nCount;                           // 0x08
    unsigned long long nCapacity;               // 0x10
    Element_140492CA0 aInline[8];               // 0x18

    Array_140492CA0(const Array_140492CA0& tOther)
    {
        nCapacity = 0x8000000000000008ull;
        nCount = 0;
        pData = aInline;
        Assign(tOther.pData, tOther.pData + tOther.nCount);
    }
    void Assign(const Element_140492CA0* pFirst, const Element_140492CA0* pLast)
    {
        unsigned long long nNew = pLast - pFirst;
        if (nNew != 0)
        {
            if (nNew > 8)
            {
                Element_140492CA0* const pNew = static_cast<Element_140492CA0*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Element_140492CA0), 8));
                pData = pNew;
                nCapacity = nNew & 0x7FFFFFFFFFFFFFFFull;
            }
            sub_0000000140488C80(reinterpret_cast<const Element_140488C80*>(pFirst), reinterpret_cast<const Element_140488C80*>(pLast),
                                 reinterpret_cast<Element_140488C80*>(pData));
            nCount = nNew;
        }
    }
};

// The record's own data after the base part.
struct Data_140493080
{
    Name_140492CA0 tName;                       // 0x00
    Text_140492CA0 tText;                       // 0x58
    int nF0;                                    // 0xF0
    unsigned long long nF8;                     // 0xF8
    unsigned long long n100;                    // 0x100
    bool b108;                                  // 0x108
    bool b109;                                  // 0x109
    int n10C;                                   // 0x10C
    Array_140492CA0 tItems;                     // 0x110

    Data_140493080(const Data_140493080& tOther)
        : tName(tOther.tName), tText(tOther.tText), nF0(tOther.nF0), nF8(tOther.nF8), n100(tOther.n100),
          b108(tOther.b108), b109(tOther.b109), n10C(tOther.n10C), tItems(tOther.tItems)
    {
    }
};

struct Record_140493080;
struct RecordVtbl_140492CA0
{
    void (*pfnDestroy)(Record_140493080* pThis, unsigned int nFlags);
};
struct Base_140493080
{
    const RecordVtbl_140492CA0* pVtbl;          // 0x00
    int n08;                                    // 0x08
    unsigned long long n10;                     // 0x10
    unsigned long long n18;                     // 0x18
    unsigned long long n20;                     // 0x20
    int n28;                                    // 0x28

    Base_140493080(const Base_140493080& tOther)
        : n08(tOther.n08), n10(tOther.n10), n18(tOther.n18), n20(tOther.n20), n28(tOther.n28)
    {
        pVtbl = &g_00000001416499E8;
    }
};
struct Record_140493080 : Base_140493080
{
    Data_140493080 tData;                       // 0x30

    Record_140493080(const Record_140493080& tOther) : Base_140493080(tOther), tData(tOther.tData) {}
    Record_140493080(Record_140493080&& tOther);   // 0x0000000140493080
    ~Record_140493080() { sub_00000001404817F0(reinterpret_cast<D2Object1404817F0Strc*>(&tData)); }
    void Destroy() { pVtbl->pfnDestroy(this, 0); }
};
struct Record_140493360
{
    Record_140493360& operator=(Record_140493360&& tOther);   // 0x0000000140493360
};
inline void Move(Record_140493080& tTo, Record_140493080& tFrom)
{
    reinterpret_cast<Record_140493360&>(tTo) = reinterpret_cast<Record_140493360&&>(tFrom);
}

// A record that may be absent.
inline bool Both(bool a, bool b) { return a && b; }
struct Optional_140492CA0
{
    union
    {
        Record_140493080 tValue;                // 0x000
    };
    bool bHas;                                  // 0x518

    explicit Optional_140492CA0(const Record_140493080& tFrom) : bHas(true) { new (&tValue) Record_140493080(tFrom); }
    ~Optional_140492CA0()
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
    void Emplace(Record_140493080& tFrom)
    {
        new (&tValue) Record_140493080(static_cast<Record_140493080&&>(tFrom));
        bHas = true;
    }
    void Swap(Optional_140492CA0& tOther)
    {
        const bool bMine = bHas;
        if (Both(bMine, tOther.bHas))
        {
            Record_140493080 tSaved(static_cast<Record_140493080&&>(tValue));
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
    Optional_140492CA0& sub_0000000140492CA0(const Record_140493080& tFrom);
};

// Replaces the value with a copy of the given record: the copy is built aside and swapped in.
// 0x0000000140492CA0
Optional_140492CA0& Optional_140492CA0::sub_0000000140492CA0(const Record_140493080& tFrom)
{
    Optional_140492CA0(tFrom).Swap(*this);
    return *this;
}
