// iblis: std:c++17
#include <new>

void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs the result is unused and the length is a plain integer here

struct Result_140B8AC80
{
    unsigned char a[0x10];
    Result_140B8AC80();
    Result_140B8AC80(const Result_140B8AC80& rOther);
};
struct OptionalString_140B8AC80;
Result_140B8AC80 sub_0000000140B8AC80(const OptionalString_140B8AC80& rSource);   // 0x0000000140B8AC80

// An optional value with the engaged flag after it.
template <typename T>
struct Optional_140B9F760
{
    T tValue;
    bool bHasValue;

    void Construct(const T& v)
    {
        tValue = v;
        bHasValue = true;
    }
    Optional_140B9F760& operator=(const Optional_140B9F760& tOther)
    {
        union { char cDummy; T v; } u;
        if (tOther.bHasValue)
        {
            if (bHasValue)
            {
                tValue = tOther.tValue;
                return *this;
            }
            u.v = tOther.tValue;
        }
        if (tOther.bHasValue)
            Construct(u.v);
        else if (bHasValue)
            bHasValue = false;
        return *this;
    }};

// A string assigned through 0x1400648B0.
struct String_140B9F760
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    unsigned char aBuffer[0x10];            // 0x18

    String_140B9F760& operator=(const String_140B9F760& tOther)
    {
        sub_00000001400648B0(this, tOther.pData, tOther.nSize);
        return *this;
    }
};

// An optional string (0x30 bytes), copied through 0x140B8AC80.
struct Text_140B9F760
{
    unsigned char aData[0x30];

    Text_140B9F760& operator=(const Text_140B9F760& tOther)
    {
        new (this) Result_140B8AC80(sub_0000000140B8AC80(reinterpret_cast<const OptionalString_140B8AC80&>(tOther)));
        return *this;
    }
};

struct Settings_140B9F760
{
    int n00;                                // 0x00
    int n08 alignas(8);                     // 0x08
    String_140B9F760 tName;                 // 0x10
    Optional_140B9F760<unsigned long long> tFirst;   // 0x38
    Text_140B9F760 tFirstText;              // 0x48
    Optional_140B9F760<unsigned long long> tSecond;  // 0x78
    Text_140B9F760 tSecondText;             // 0x88
    String_140B9F760 tPath;                 // 0xB8
    unsigned long long nE0;                 // 0xE0
    bool bE8;                               // 0xE8
    bool bE9;                               // 0xE9

    Settings_140B9F760& operator=(const Settings_140B9F760& tOther);
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_140B9F760(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Copy assignment.
// 0x0000000140B9F760
Settings_140B9F760& Settings_140B9F760::operator=(const Settings_140B9F760& tOther)
{
    DroppedBuffer_140B9F760(3);
    n00 = tOther.n00;
    n08 = tOther.n08;
    tName = tOther.tName;
    tFirst = tOther.tFirst;
    tFirstText = tOther.tFirstText;
    tSecond = tOther.tSecond;
    tSecondText = tOther.tSecondText;
    tPath = tOther.tPath;
    nE0 = tOther.nE0;
    bE8 = tOther.bE8;
    bE9 = tOther.bE9;
    return *this;
}
