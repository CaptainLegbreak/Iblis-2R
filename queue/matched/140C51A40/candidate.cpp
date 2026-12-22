#include <new>
#include <type_traits>

namespace
{
// An optional value: the engaged flag is copied first, the value only when engaged.
template <class T> struct Optional_140C52020
{
    T tValue;
    bool bEngaged;

    Optional_140C52020(const Optional_140C52020& o) : bEngaged(o.bEngaged)
    {
        if (bEngaged)
            tValue = o.tValue;
    }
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
    Optional_140C52020<unsigned long long> o38;     // 0x38
    Optional_140C52020<unsigned long long> o48;     // 0x48
    bool b58;                                       // 0x58
    Optional_140C52020<unsigned long long> o60;     // 0x60
    Optional_140C52020<unsigned long long> o70;     // 0x70
    Optional_140C52020<unsigned long long> o80;     // 0x80

    Record_140C52020(const Record_140C52020& o)
    : n00(o.n00), n08(o.n08), n0C(o.n0C), n10(o.n10), b14(o.b14), b15(o.b15), b16(o.b16), n18(o.n18), n20(o.n20),
      n28(o.n28), n2C(o.n2C), n30(o.n30), o38(o.o38), o48(o.o48), b58(o.b58), o60(o.o60), o70(o.o70), o80(o.o80) {}
};

// 0x0000000140C52020
__declspec(noinline) Record_140C52020* sub_0000000140C52020(Record_140C52020* pThis, const Record_140C52020& o)
{
    return new (pThis) Record_140C52020(o);
}

// An optional value: raw storage and a flag; copy assignment goes through a temporary.
template <class T>
struct Optional_140C52E10
{
    typename std::aligned_storage<sizeof(T), alignof(T)>::type tValue;   // 0x00
    bool bHasValue;                         // 0x08

    Optional_140C52E10() : bHasValue(false) {}
    Optional_140C52E10(const Optional_140C52E10& tOther) : bHasValue(tOther.bHasValue)
    {
        if (tOther.bHasValue)
            new (&tValue) T(*tOther.Get());
    }
    T* Get() { return reinterpret_cast<T*>(&tValue); }
    const T* Get() const { return reinterpret_cast<const T*>(&tValue); }
    void Reset()
    {
        if (bHasValue)
            bHasValue = false;
    }
    Optional_140C52E10& Move(Optional_140C52E10&& tOther)
    {
        if (tOther.bHasValue && bHasValue)
            *Get() = static_cast<T&&>(*tOther.Get());
        else if (tOther.bHasValue)
        {
            new (&tValue) T(static_cast<T&&>(*tOther.Get()));
            bHasValue = true;
        }
        else
            Reset();
        return *this;
    }
    Optional_140C52E10& operator=(const Optional_140C52E10& tOther) { return Move(Optional_140C52E10(tOther)); }
};
struct Record_140C52E10
{
    unsigned long long n00;                 // 0x00
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    bool b14;                               // 0x14
    bool b15;                               // 0x15
    bool b16;                               // 0x16
    unsigned long long n18;                 // 0x18
    unsigned long long n20;                 // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    Optional_140C52E10<unsigned long long> t38;                 // 0x38
    Optional_140C52E10<unsigned long long> t48;                 // 0x48
    bool b58;                               // 0x58
    Optional_140C52E10<unsigned long long> t60;                 // 0x60
    Optional_140C52E10<unsigned long long> t70;                 // 0x70
    Optional_140C52E10<unsigned long long> t80;                 // 0x80

    __forceinline Record_140C52E10& operator=(const Record_140C52E10& rOther)
    {
        n00 = rOther.n00;
        n08 = rOther.n08;
        n0C = rOther.n0C;
        n10 = rOther.n10;
        b14 = rOther.b14;
        b15 = rOther.b15;
        b16 = rOther.b16;
        n18 = rOther.n18;
        n20 = rOther.n20;
        n28 = rOther.n28;
        n2C = rOther.n2C;
        n30 = rOther.n30;
        t38 = rOther.t38;
        t48 = rOther.t48;
        b58 = rOther.b58;
        t60 = rOther.t60;
        t70 = rOther.t70;
        t80 = rOther.t80;
        return *this;
    }
};

// 0x0000000140C52E10
__declspec(noinline) Record_140C52E10& sub_0000000140C52E10(Record_140C52E10* pThis, const Record_140C52E10& rOther)
{
    *pThis = rOther;
    return *pThis;
}
}

struct Optional_140C51A40
{
    Record_140C52E10 tValue;                // 0x00
    bool bHasValue;                         // 0x90

    void Construct(const Optional_140C51A40& tOther)
    {
        sub_0000000140C52020(reinterpret_cast<Record_140C52020*>(&tValue), reinterpret_cast<const Record_140C52020&>(tOther.tValue));
        bHasValue = true;
    }
    void Reset()
    {
        if (bHasValue)
        {
            tValue.t80.bHasValue = false;
            tValue.t70.bHasValue = false;
            tValue.t60.bHasValue = false;
            tValue.t48.bHasValue = false;
            tValue.t38.bHasValue = false;
        }
        bHasValue = false;
    }
};

// Swaps two optional records.
// 0x0000000140C51A40
void sub_0000000140C51A40(Optional_140C51A40& tLeft, Optional_140C51A40& tRight)
{
    if (tLeft.bHasValue && tRight.bHasValue)
    {
        alignas(8) char aTemp[sizeof(Record_140C52E10)];
        sub_0000000140C52020(reinterpret_cast<Record_140C52020*>(aTemp), reinterpret_cast<const Record_140C52020&>(tLeft.tValue));
        sub_0000000140C52E10(&tLeft.tValue, tRight.tValue);
        sub_0000000140C52E10(&tRight.tValue, reinterpret_cast<const Record_140C52E10&>(aTemp));
    }
    else if (tLeft.bHasValue)
    {
        tRight.Construct(tLeft);
        tLeft.Reset();
    }
    else if (tRight.bHasValue)
    {
        tLeft.Construct(tRight);
        tRight.Reset();
    }
}
