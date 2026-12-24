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

template <class T> struct Optional_140BF68B0
{
    union { T tValue; };
    bool bHasValue;

    Optional_140BF68B0(Optional_140BF68B0&& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            new (&tValue) T(static_cast<T&&>(o.tValue));
    }
};

struct Member_140BF68B0
{
    unsigned long long an00[0x50 / 8];      // 0x00

    Member_140BF68B0(Member_140BF68B0&& tOther);   // 0x00000001407496C0
};

struct Value_140BF68B0
{
    unsigned long long an00[0x58 / 8];      // 0x00

    Value_140BF68B0(Value_140BF68B0&& tOther);   // 0x0000000140488540
};

struct Owned_140BF68B0
{
    void* p;                                // 0x00

    Owned_140BF68B0(Owned_140BF68B0&& o) : p(o.p) { o.p = nullptr; }
};

struct Entry_140BF68B0
{
    int n00;                                // 0x00
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    unsigned long long n20;                 // 0x20
    bool b28;                               // 0x28
    Member_140BF68B0 t30;                           // 0x30
    Optional_140BF68B0<Value_140BF68B0> t80;                // 0x80
    Optional_140BF68B0<Owned_140BF68B0> tE0;                // 0xE0

    Entry_140BF68B0(Entry_140BF68B0&& o)
        : n00(o.n00), n08(o.n08), n10(o.n10), n18(o.n18), n1C(o.n1C), n20(o.n20), b28(o.b28),
          t30(static_cast<Member_140BF68B0&&>(o.t30)), t80(static_cast<Optional_140BF68B0<Value_140BF68B0>&&>(o.t80)),
          tE0(static_cast<Optional_140BF68B0<Owned_140BF68B0>&&>(o.tE0))
    {
    }
    ~Entry_140BF68B0();   // 0x0000000140B8C400
};

struct Vector_140BF68B0
{
    Entry_140BF68B0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the array to hold at least nRequired elements.
// 0x0000000140BF68B0
void Vector_140BF68B0::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        Entry_140BF68B0* pNew = (Entry_140BF68B0*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140BF68B0), 8);
        Entry_140BF68B0* pOut = pNew;
        Entry_140BF68B0* pEnd = pData + nSize;
        for (Entry_140BF68B0* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Entry_140BF68B0(static_cast<Entry_140BF68B0&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140BF68B0* p = pData; p != pEnd; ++p)
                p->~Entry_140BF68B0();
            if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
