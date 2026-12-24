#include <new>

struct String_1400357E0;
struct View_140488DA0;
struct StringView_0000000140B87920;
String_1400357E0* sub_0000000140488DA0(String_1400357E0* pString, const View_140488DA0* pView);   // 0x0000000140488DA0
String_1400357E0* sub_0000000140B87920(String_1400357E0* pString, const StringView_0000000140B87920* pView);   // 0x0000000140B87920

struct Text40_140BD5810
{
    unsigned long long aWords[3];           // 0x00
    char aBuffer[0x40];                     // 0x18

    Text40_140BD5810(const Text40_140BD5810& tOther) { sub_0000000140488DA0((String_1400357E0*)this, (const View_140488DA0*)&tOther); }
};
struct Text38_140BD5810
{
    unsigned long long aWords[3];           // 0x00
    char aBuffer[0x38];                     // 0x18

    Text38_140BD5810(const Text38_140BD5810& tOther) { sub_0000000140B87920((String_1400357E0*)this, (const StringView_0000000140B87920*)&tOther); }
};

template<class T> struct Optional_140BD5810
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    __forceinline Optional_140BD5810(const Optional_140BD5810& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            new (&tValue) T(tOther.tValue);
    }
    ~Optional_140BD5810() {}
};

struct String_140BD5F40
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x9B];                     // 0x18
};
struct Object_140BD5F40
{
    String_140BD5F40 aStrings[16];          // 0x000
    unsigned long long aRest[0x130 / 8];    // 0xB80

    Object_140BD5F40(const Object_140BD5F40& tOther);   // 0x0000000140BD5F40
};

struct Record_140B905F0
{
    unsigned long long n00;                 // 0x00
    bool b08;                               // 0x08
    Optional_140BD5810<Text40_140BD5810> t10;     // 0x10, flag at 0x68
    Optional_140BD5810<unsigned long long> t70;   // 0x70, flag at 0x78
    Optional_140BD5810<unsigned char> t80;        // 0x80, flag at 0x81
    Optional_140BD5810<unsigned short> t82;       // 0x82, flag at 0x84
    Optional_140BD5810<Text38_140BD5810> t88;     // 0x88, flag at 0xD8
    Optional_140BD5810<int> tE0;                  // 0xE0, flag at 0xE4
    Optional_140BD5810<unsigned char> tE8;        // 0xE8, flag at 0xE9
    unsigned long long nF0;                 // 0xF0
    Object_140BD5F40 tF8;                   // 0xF8

    __forceinline Record_140B905F0(const Record_140B905F0& tOther)
        : n00(tOther.n00), b08(tOther.b08), t10(tOther.t10), t70(tOther.t70), t80(tOther.t80), t82(tOther.t82), t88(tOther.t88), tE0(tOther.tE0), tE8(tOther.tE8), nF0(tOther.nF0), tF8(tOther.tF8)
    {
    }
    ~Record_140B905F0();   // 0x0000000140B905F0
};

// An optional value with its flag after it.
struct Optional_140BD6260
{
    alignas(8) char aValue[0xDA8];          // 0x000
    bool bHasValue;                         // 0xDA8

    __forceinline Optional_140BD6260(const Record_140B905F0& tFrom) : bHasValue(true) { new (aValue) Record_140B905F0(tFrom); }
    ~Optional_140BD6260()
    {
        if (bHasValue)
            ((Record_140B905F0*)aValue)->~Record_140B905F0();
        bHasValue = false;
    }

    Optional_140BD6260& operator=(const Record_140B905F0& tFrom);
};
void sub_0000000140BD6260(Optional_140BD6260* pLeft, Optional_140BD6260* pRight);   // 0x0000000140BD6260

// Sets the optional to a copy of the value: builds a temporary and swaps the two.
// 0x0000000140BD5810
Optional_140BD6260& Optional_140BD6260::operator=(const Record_140B905F0& tFrom)
{
    Optional_140BD6260 tNew(tFrom);
    sub_0000000140BD6260(&tNew, this);
    return *this;
}
