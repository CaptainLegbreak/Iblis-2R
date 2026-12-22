#include <utility>
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_140088E90() : pData(aBuffer), nSize(0) { nCapacity = 15; bLocal = 1; pData[0] = 0; }
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct Text_14008DF30
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18
    bool bOwned;                            // 0x28

    Text_14008DF30() : bOwned(false) {}
};
Text_14008DF30* sub_0000000140C17E80(Text_14008DF30* pOut, Text_14008DF30* pString);   // 0x0000000140C17E80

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
    OptionalInt64& operator=(const OptionalInt64& tOther)
    {
        OptionalInt64 t(tOther); t.Swap(*this);
        return *this;
    }
};

struct Tail_140C2EBE0
{
    unsigned long long n00;                 // 0x00
    bool b08;                               // 0x08
    bool b09;                               // 0x09
    Tail_140C2EBE0() {}
    Tail_140C2EBE0(const Tail_140C2EBE0& t) { n00 = t.n00; b08 = t.b08; b09 = t.b09; }
    Tail_140C2EBE0& operator=(const Tail_140C2EBE0& o) { Tail_140C2EBE0 t(o); std::swap(n00, t.n00); std::swap(b08, t.b08); std::swap(b09, t.b09); return *this; }
};

struct Record_140C2EBE0
{
    int n00;                                // 0x00
    int unk04;                              // 0x04
    int n08;                                // 0x08
    String_140088E90 t10;                   // 0x10
    OptionalInt64 t38;                      // 0x38
    Text_14008DF30 t48;                     // 0x48
    OptionalInt64 t78;                      // 0x78
    Text_14008DF30 t88;                     // 0x88
    String_140088E90 tB8;                   // 0xB8
    Tail_140C2EBE0 tE0;                     // 0xE0

    Record_140C2EBE0& operator=(Record_140C2EBE0&& tOther);
};

// Move assignment.
// 0x0000000140C2EBE0
Record_140C2EBE0& Record_140C2EBE0::operator=(Record_140C2EBE0&& tOther)
{
    n00 = tOther.n00;
    n08 = tOther.n08;
    t10.MoveFrom(tOther.t10);
    t38 = tOther.t38;
    sub_0000000140C17E80(&t48, &tOther.t48);
    t78 = tOther.t78;
    sub_0000000140C17E80(&t88, &tOther.t88);
    tB8.MoveFrom(tOther.tB8);
    tE0 = tOther.tE0;
    return *this;
}
