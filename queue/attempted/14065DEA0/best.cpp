#include <new>

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

void sub_000000014005CDA0(String_140088E90* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct LongString_14065DEA0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x200];                    // 0x18

    LongString_14065DEA0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x80000000000001FF;
        pData[0] = 0;
    }
};

extern int g_0000000141A88710;                  // 0x0000000141A88710
extern const char* g_0000000141A88718;          // 0x0000000141A88718
extern unsigned long long g_0000000141A88720;   // 0x0000000141A88720

struct Name_14065DEA0
{
    int nId;                                // 0x00
    String_140088E90 tText;                 // 0x08

    Name_14065DEA0()
    {
        nId = g_0000000141A88710;
        sub_000000014005CDA0(&tText, g_0000000141A88718, g_0000000141A88720);
    }
};

struct Limits_14065DEA0
{
    int nA = 0xFF;
    int nB = 0xFF;
    int nC = 0xFF;
    int nD = 0xFF;
};

template <typename T>
struct Optional_14065DEA0
{
    T tValue;
    bool bHasValue;

    Optional_14065DEA0() : bHasValue(false) {}
    Optional_14065DEA0(Optional_14065DEA0&& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            new (&tValue) T(tOther.tValue);
    }

    Optional_14065DEA0& operator=(Optional_14065DEA0 tOther)
    {
        if (tOther.bHasValue && bHasValue)
            tValue = tOther.tValue;
        else if (tOther.bHasValue)
        {
            new (&tValue) T(tOther.tValue);
            bHasValue = true;
        }
        else if (bHasValue)
            bHasValue = false;
        return *this;
    }
};

struct Settings_14065DEA0
{
    LongString_14065DEA0 tPath;                     // 0x000
    Name_14065DEA0 tFirst;                          // 0x218
    Name_14065DEA0 tSecond;                         // 0x248
    int nMode = 0;                                  // 0x278
    Limits_14065DEA0 tLimits;                       // 0x27C
    long long nValue = 0;                           // 0x290
    bool bFlag = false;                             // 0x298
    Optional_14065DEA0<long long> tOptionA;         // 0x2A0
    Optional_14065DEA0<long long> tOptionB;         // 0x2B0
    Optional_14065DEA0<long long> tOptionC;         // 0x2C0
    Optional_14065DEA0<long long> tOptionD;         // 0x2D0
    bool bEnabled = false;                          // 0x2E0

    Settings_14065DEA0(Settings_14065DEA0&& tOther);
};

// 0x000000014065DEA0
Settings_14065DEA0::Settings_14065DEA0(Settings_14065DEA0&& tOther)
{
    reinterpret_cast<String_140088E90*>(&tPath)->MoveFrom(*reinterpret_cast<String_140088E90*>(&tOther.tPath));
    tFirst.nId = tOther.tFirst.nId;
    tFirst.tText.MoveFrom(tOther.tFirst.tText);
    tSecond.nId = tOther.tSecond.nId;
    tSecond.tText.MoveFrom(tOther.tSecond.tText);
    nMode = tOther.nMode;
    tLimits = tOther.tLimits;
    nValue = tOther.nValue;
    bFlag = tOther.bFlag;
    tOptionA = static_cast<Optional_14065DEA0<long long>&&>(tOther.tOptionA);
    tOptionB = static_cast<Optional_14065DEA0<long long>&&>(tOther.tOptionB);
    tOptionC = static_cast<Optional_14065DEA0<long long>&&>(tOther.tOptionC);
    tOptionD = static_cast<Optional_14065DEA0<long long>&&>(tOther.tOptionD);
    bEnabled = tOther.bEnabled;
}
