// iblis: std:c++17
#include <new>

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Result_140156D70;
struct String_140B9D1B0;
Result_140156D70* sub_0000000140B9D1B0(Result_140156D70* pOut, String_140B9D1B0* pString);   // 0x0000000140B9D1B0

// An optional value with the engaged flag after it.
template <typename T>
struct Optional_140BB3C90
{
    T tValue;
    bool bHasValue;

    void Construct(const T& v)
    {
        tValue = v;
        bHasValue = true;
    }
    Optional_140BB3C90& operator=(const Optional_140BB3C90& tOther)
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

// A string moved through 0x14007A040.
struct String_140BB3C90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    unsigned char aBuffer[0x10];            // 0x18

    String_140BB3C90& operator=(String_140BB3C90&& tOther)
    {
        reinterpret_cast<String_14007A040*>(this)->MoveFrom(reinterpret_cast<String_14007A040&>(tOther));
        return *this;
    }
};

// An optional string (0x30 bytes), moved through 0x140B9D1B0.
struct Text_140BB3C90
{
    unsigned char aData[0x30];

    Text_140BB3C90& operator=(Text_140BB3C90&& tOther)
    {
        sub_0000000140B9D1B0(reinterpret_cast<Result_140156D70*>(this), reinterpret_cast<String_140B9D1B0*>(&tOther));
        return *this;
    }
};

struct Settings_140BB3C90
{
    int n00;                                // 0x00
    int n08 alignas(8);                     // 0x08
    String_140BB3C90 tName;                 // 0x10
    Optional_140BB3C90<unsigned long long> tFirst;   // 0x38
    Text_140BB3C90 tFirstText;              // 0x48
    Optional_140BB3C90<unsigned long long> tSecond;  // 0x78
    Text_140BB3C90 tSecondText;             // 0x88
    String_140BB3C90 tPath;                 // 0xB8
    unsigned long long nE0;                 // 0xE0
    bool bE8;                               // 0xE8
    bool bE9;                               // 0xE9

    Settings_140BB3C90& operator=(Settings_140BB3C90&& tOther);
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_140BB3C90(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Move assignment.
// 0x0000000140BB3C90
Settings_140BB3C90& Settings_140BB3C90::operator=(Settings_140BB3C90&& tOther)
{
    DroppedBuffer_140BB3C90(3);
    n00 = tOther.n00;
    n08 = tOther.n08;
    tName = static_cast<String_140BB3C90&&>(tOther.tName);
    tFirst = tOther.tFirst;
    tFirstText = static_cast<Text_140BB3C90&&>(tOther.tFirstText);
    tSecond = tOther.tSecond;
    tSecondText = static_cast<Text_140BB3C90&&>(tOther.tSecondText);
    tPath = static_cast<String_140BB3C90&&>(tOther.tPath);
    nE0 = tOther.nE0;
    bE8 = tOther.bE8;
    bE9 = tOther.bE9;
    return *this;
}
