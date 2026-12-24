#include <utility>
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_14007A040() : pData(aBuffer), nSize(0) { nCapacity = 15; bLocal = 1; pData[0] = 0; }
    String_14007A040& operator=(String_14007A040&& tOther);   // 0x000000014007A040
};

struct Text_140156D70
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18
    bool bOwned;                            // 0x28

    Text_140156D70() : bOwned(false) {}
    Text_140156D70& operator=(Text_140156D70&& tOther);   // 0x0000000140B9D1B0
};

struct Id64
{
    unsigned long long n;                   // 0x00
};

struct OptionalInt64
{
    Id64 nValue;   // 0x00
    bool bHasValue;                         // 0x08

    OptionalInt64() : bHasValue(false) {}
    OptionalInt64(const OptionalInt64& tOther) : bHasValue(tOther.bHasValue)
    {
        if (tOther.bHasValue)
            nValue = tOther.nValue;
    }
    void Swap(OptionalInt64& tOther)
    {
        if (bHasValue && tOther.bHasValue)
            { Id64 nOld = nValue; nValue = tOther.nValue; tOther.nValue = nOld; }
        else if (bHasValue)
        {
            tOther.nValue = nValue;
            tOther.bHasValue = true;
            bHasValue = false;
        }
        else if (tOther.bHasValue)
        {
            nValue = tOther.nValue;
            bHasValue = true;
            tOther.bHasValue = false;
        }
    }
    OptionalInt64& operator=(OptionalInt64&& tOther)
    {
        OptionalInt64 t(tOther); t.Swap(*this);
        return *this;
    }
};

struct Tail_140BB3C90
{
    unsigned long long n00;                 // 0x00
    bool b08;                               // 0x08
    bool b09;                               // 0x09
    Tail_140BB3C90& operator=(const Tail_140BB3C90& t) { n00 = t.n00; b08 = t.b08; b09 = t.b09; return *this; }
};

struct Body_140BB3C90
{
    int n00;                                // 0x00
    String_14007A040 t08;                   // 0x08
    OptionalInt64 t30;                      // 0x30
    Text_140156D70 t40;                     // 0x40
    OptionalInt64 t70;                      // 0x70
    Text_140156D70 t80;                     // 0x80
    String_14007A040 tB0;                   // 0xB0
    unsigned long long nD8;                 // 0xD8
    bool bE0;                               // 0xE0
    bool bE1;                               // 0xE1
    Body_140BB3C90() : nD8(0), bE0(false), bE1(false) {}
    Body_140BB3C90& operator=(Body_140BB3C90&& tOther)
    {
        n00 = tOther.n00;
        t08 = static_cast<String_14007A040&&>(tOther.t08);
        t30 = static_cast<OptionalInt64&&>(tOther.t30);
        t40 = static_cast<Text_140156D70&&>(tOther.t40);
        t70 = static_cast<OptionalInt64&&>(tOther.t70);
        t80 = static_cast<Text_140156D70&&>(tOther.t80);
        tB0 = static_cast<String_14007A040&&>(tOther.tB0);
        nD8 = tOther.nD8;
        bE0 = tOther.bE0;
        bE1 = tOther.bE1;
        return *this;
    }
};

struct Record_140BB3C90
{
    int n00;                                // 0x00
    Body_140BB3C90 tBody;                   // 0x08

    Record_140BB3C90& operator=(Record_140BB3C90&& tOther)
{
    n00 = tOther.n00;
    tBody = static_cast<Body_140BB3C90&&>(tOther.tBody);
    return *this;
}
    Record_140BB3C90(Record_140BB3C90&& tOther);
};

// Move constructor: starts empty, then takes the other record over by assignment.
// 0x0000000140BB3B20
Record_140BB3C90::Record_140BB3C90(Record_140BB3C90&& tOther)
{
    *this = static_cast<Record_140BB3C90&&>(tOther);
}
