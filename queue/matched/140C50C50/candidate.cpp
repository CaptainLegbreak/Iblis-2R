#include <new>

struct String_140035890;
struct View_1404D54C0;
struct StringView_0000000140C02510;
String_140035890* sub_00000001404D54C0(String_140035890* pString, const View_1404D54C0* pView);   // 0x00000001404D54C0
String_140035890* sub_0000000140C02510(String_140035890* pString, const StringView_0000000140C02510* pView);   // 0x0000000140C02510

struct Text40_140C50C50
{
    unsigned long long aWords[3];           // 0x00
    char aBuffer[0x40];                     // 0x18

    Text40_140C50C50(const Text40_140C50C50& tOther) { sub_00000001404D54C0((String_140035890*)this, (const View_1404D54C0*)&tOther); }
};
struct Text38_140C50C50
{
    unsigned long long aWords[3];           // 0x00
    char aBuffer[0x38];                     // 0x18

    Text38_140C50C50(const Text38_140C50C50& tOther) { sub_0000000140C02510((String_140035890*)this, (const StringView_0000000140C02510*)&tOther); }
};

template<class T> struct Optional_140C50C50
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    __forceinline Optional_140C50C50(const Optional_140C50C50& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            new (&tValue) T(tOther.tValue);
    }
    ~Optional_140C50C50() {}
};

struct String_140C51380
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x9B];                     // 0x18
};
struct Object_140C51380
{
    String_140C51380 aStrings[16];          // 0x000
    unsigned long long aRest[0x130 / 8];    // 0xB80

    Object_140C51380(const Object_140C51380& tOther);   // 0x0000000140C51380
};

struct Record_140C0B2C0
{
    unsigned long long n00;                 // 0x00
    bool b08;                               // 0x08
    Optional_140C50C50<Text40_140C50C50> t10;     // 0x10, flag at 0x68
    Optional_140C50C50<unsigned long long> t70;   // 0x70, flag at 0x78
    Optional_140C50C50<unsigned char> t80;        // 0x80, flag at 0x81
    Optional_140C50C50<unsigned short> t82;       // 0x82, flag at 0x84
    Optional_140C50C50<Text38_140C50C50> t88;     // 0x88, flag at 0xD8
    Optional_140C50C50<int> tE0;                  // 0xE0, flag at 0xE4
    Optional_140C50C50<unsigned char> tE8;        // 0xE8, flag at 0xE9
    unsigned long long nF0;                 // 0xF0
    Object_140C51380 tF8;                   // 0xF8

    __forceinline Record_140C0B2C0(const Record_140C0B2C0& tOther)
        : n00(tOther.n00), b08(tOther.b08), t10(tOther.t10), t70(tOther.t70), t80(tOther.t80), t82(tOther.t82), t88(tOther.t88), tE0(tOther.tE0), tE8(tOther.tE8), nF0(tOther.nF0), tF8(tOther.tF8)
    {
    }
    ~Record_140C0B2C0();   // 0x0000000140C0B2C0
};

// An optional value with its flag after it.
struct Optional_140C516A0
{
    alignas(8) char aValue[0xDA8];          // 0x000
    bool bHasValue;                         // 0xDA8

    __forceinline Optional_140C516A0(const Record_140C0B2C0& tFrom) : bHasValue(true) { new (aValue) Record_140C0B2C0(tFrom); }
    ~Optional_140C516A0()
    {
        if (bHasValue)
            ((Record_140C0B2C0*)aValue)->~Record_140C0B2C0();
        bHasValue = false;
    }

    Optional_140C516A0& operator=(const Record_140C0B2C0& tFrom);
};
void sub_0000000140C516A0(Optional_140C516A0* pLeft, Optional_140C516A0* pRight);   // 0x0000000140C516A0

// Sets the optional to a copy of the value: builds a temporary and swaps the two.
// 0x0000000140C50C50
Optional_140C516A0& Optional_140C516A0::operator=(const Record_140C0B2C0& tFrom)
{
    Optional_140C516A0 tNew(tFrom);
    sub_0000000140C516A0(&tNew, this);
    return *this;
}
