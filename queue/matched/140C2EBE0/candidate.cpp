// iblis: std:c++17
#include <new>

struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct Result_14008DF30;
struct String_140C17E80;
Result_14008DF30* sub_0000000140C17E80(Result_14008DF30* pOut, String_140C17E80* pString);   // 0x0000000140C17E80

// An optional value with the engaged flag after it.
template <typename T>
struct Optional_140C2EBE0
{
    T tValue;
    bool bHasValue;

    void Construct(const T& v)
    {
        tValue = v;
        bHasValue = true;
    }
    Optional_140C2EBE0& operator=(const Optional_140C2EBE0& tOther)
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

// A string moved through 0x140088E90.
struct String_140C2EBE0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    unsigned char aBuffer[0x10];            // 0x18

    String_140C2EBE0& operator=(String_140C2EBE0&& tOther)
    {
        reinterpret_cast<String_140088E90*>(this)->MoveFrom(reinterpret_cast<String_140088E90&>(tOther));
        return *this;
    }
};

// An optional string (0x30 bytes), moved through 0x140C17E80.
struct Text_140C2EBE0
{
    unsigned char aData[0x30];

    Text_140C2EBE0& operator=(Text_140C2EBE0&& tOther)
    {
        sub_0000000140C17E80(reinterpret_cast<Result_14008DF30*>(this), reinterpret_cast<String_140C17E80*>(&tOther));
        return *this;
    }
};

struct Settings_140C2EBE0
{
    int n00;                                // 0x00
    int n08 alignas(8);                     // 0x08
    String_140C2EBE0 tName;                 // 0x10
    Optional_140C2EBE0<unsigned long long> tFirst;   // 0x38
    Text_140C2EBE0 tFirstText;              // 0x48
    Optional_140C2EBE0<unsigned long long> tSecond;  // 0x78
    Text_140C2EBE0 tSecondText;             // 0x88
    String_140C2EBE0 tPath;                 // 0xB8
    unsigned long long nE0;                 // 0xE0
    bool bE8;                               // 0xE8
    bool bE9;                               // 0xE9

    Settings_140C2EBE0& operator=(Settings_140C2EBE0&& tOther);
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_140C2EBE0(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Move assignment.
// 0x0000000140C2EBE0
Settings_140C2EBE0& Settings_140C2EBE0::operator=(Settings_140C2EBE0&& tOther)
{
    DroppedBuffer_140C2EBE0(3);
    n00 = tOther.n00;
    n08 = tOther.n08;
    tName = static_cast<String_140C2EBE0&&>(tOther.tName);
    tFirst = tOther.tFirst;
    tFirstText = static_cast<Text_140C2EBE0&&>(tOther.tFirstText);
    tSecond = tOther.tSecond;
    tSecondText = static_cast<Text_140C2EBE0&&>(tOther.tSecondText);
    tPath = static_cast<String_140C2EBE0&&>(tOther.tPath);
    nE0 = tOther.nE0;
    bE8 = tOther.bE8;
    bE9 = tOther.bE9;
    return *this;
}
