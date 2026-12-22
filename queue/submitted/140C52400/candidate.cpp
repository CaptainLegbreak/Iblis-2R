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

// An optional value: the engaged flag is copied first, the value only when engaged.
template <class T> struct Field_140C52020
{
    T tValue;
    bool bEngaged;

    Field_140C52020(const Field_140C52020& o) : bEngaged(o.bEngaged)
    {
        if (bEngaged)
            tValue = o.tValue;
    }

    ~Field_140C52020() { bEngaged = false; }
};

struct Record_140C52020
{
    unsigned long long n00;                         // 0x00
    unsigned int n08;                               // 0x08
    unsigned int n0C;                               // 0x0C
    unsigned int n10;                               // 0x10
    unsigned char b14;                              // 0x14
    unsigned char b15;                              // 0x15
    unsigned char b16;                              // 0x16
    unsigned long long n18;                         // 0x18
    unsigned long long n20;                         // 0x20
    unsigned int n28;                               // 0x28
    unsigned int n2C;                               // 0x2C
    unsigned int n30;                               // 0x30
    Field_140C52020<unsigned long long> o38;     // 0x38
    Field_140C52020<unsigned long long> o48;     // 0x48
    bool b58;                                       // 0x58
    Field_140C52020<unsigned long long> o60;     // 0x60
    Field_140C52020<unsigned long long> o70;     // 0x70
    Field_140C52020<unsigned long long> o80;     // 0x80

    __forceinline Record_140C52020(const Record_140C52020& o)
        : n00(o.n00), n08(o.n08), n0C(o.n0C), n10(o.n10), b14(o.b14), b15(o.b15), b16(o.b16), n18(o.n18), n20(o.n20),
      n28(o.n28), n2C(o.n2C), n30(o.n30), o38(o.o38), o48(o.o48), b58(o.b58), o60(o.o60), o70(o.o70), o80(o.o80)
    {
    }
};


// Copy constructor.
// 0x0000000140C52020
static __declspec(noinline) Record_140C52020* sub_0000000140C52020(Record_140C52020* pTo, const Record_140C52020& tFrom)
{
    return new (pTo) Record_140C52020(tFrom);
}

struct Entry_140C52400
{
    union { Record_140C52020 tValue; };     // 0x00
    bool bHasValue;                         // 0x90

    Entry_140C52400(Entry_140C52400&& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            sub_0000000140C52020(&tValue, o.tValue);
    }
    ~Entry_140C52400()
    {
        if (bHasValue)
            tValue.~Record_140C52020();
        bHasValue = false;
    }
};

struct Vector_140C52400
{
    Entry_140C52400* pData;                         // 0x00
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
            Entry_140C52400* pNew = (Entry_140C52400*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140C52400), 8);
            Entry_140C52400* pOut = pNew;
            Entry_140C52400* pEnd = pData + nSize;
            for (Entry_140C52400* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140C52400(static_cast<Entry_140C52400&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140C52400* p = pData; p != pEnd; ++p)
                p->~Entry_140C52400();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_140C52400& EmplaceBack(Entry_140C52400&& tValue);
};

// Appends an element and returns it.
// 0x0000000140C52400
Entry_140C52400& Vector_140C52400::EmplaceBack(Entry_140C52400&& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140C52400* pTo = pData + nSize;
    new (pTo) Entry_140C52400(static_cast<Entry_140C52400&&>(tValue));
    ++nSize;
    return *pTo;
}
