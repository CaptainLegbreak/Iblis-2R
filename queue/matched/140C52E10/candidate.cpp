// Copy assignment of a record with five optional values.
#include <new>
#include <type_traits>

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

    Record_140C52E10& operator=(const Record_140C52E10& rOther);
};

// 0x0000000140C52E10
Record_140C52E10& Record_140C52E10::operator=(const Record_140C52E10& rOther)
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
