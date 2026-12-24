#include <new>

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

void sub_000000014005CDB0(String_14007A040* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct LongString_1405EE4E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x200];                    // 0x18

    LongString_1405EE4E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x80000000000001FF;
        pData[0] = 0;
    }
};

extern int g_0000000141999538;                  // 0x0000000141999538
extern const char* g_0000000141999540;          // 0x0000000141999540
extern unsigned long long g_0000000141999548;   // 0x0000000141999548

struct Name_1405EE4E0
{
    int nId;                                // 0x00
    String_14007A040 tText;                 // 0x08

    Name_1405EE4E0()
    {
        nId = g_0000000141999538;
        sub_000000014005CDB0(&tText, g_0000000141999540, g_0000000141999548);
    }
};

struct Limits_1405EE4E0
{
    int nA = 0xFF;
    int nB = 0xFF;
    int nC = 0xFF;
    int nD = 0xFF;
};

template <typename T>
struct Optional_1405EE4E0
{
    T tValue;
    bool bHasValue;

    Optional_1405EE4E0() : bHasValue(false) {}
    Optional_1405EE4E0(Optional_1405EE4E0&& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            new (&tValue) T(tOther.tValue);
    }

    Optional_1405EE4E0& operator=(Optional_1405EE4E0 tOther)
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

struct Settings_1405EE4E0
{
    LongString_1405EE4E0 tPath;                     // 0x000
    Name_1405EE4E0 tFirst;                          // 0x218
    Name_1405EE4E0 tSecond;                         // 0x248
    int nMode = 0;                                  // 0x278
    Limits_1405EE4E0 tLimits;                       // 0x27C
    long long nValue = 0;                           // 0x290
    bool bFlag = false;                             // 0x298
    Optional_1405EE4E0<long long> tOptionA;         // 0x2A0
    Optional_1405EE4E0<long long> tOptionB;         // 0x2B0
    Optional_1405EE4E0<long long> tOptionC;         // 0x2C0
    Optional_1405EE4E0<long long> tOptionD;         // 0x2D0
    bool bEnabled = false;                          // 0x2E0

    Settings_1405EE4E0(Settings_1405EE4E0&& tOther);
};

// 0x00000001405EE4E0
Settings_1405EE4E0::Settings_1405EE4E0(Settings_1405EE4E0&& tOther)
{
    reinterpret_cast<String_14007A040*>(&tPath)->MoveFrom(*reinterpret_cast<String_14007A040*>(&tOther.tPath));
    tFirst.nId = tOther.tFirst.nId;
    tFirst.tText.MoveFrom(tOther.tFirst.tText);
    tSecond.nId = tOther.tSecond.nId;
    tSecond.tText.MoveFrom(tOther.tSecond.tText);
    nMode = tOther.nMode;
    tLimits = tOther.tLimits;
    nValue = tOther.nValue;
    bFlag = tOther.bFlag;
    tOptionA = static_cast<Optional_1405EE4E0<long long>&&>(tOther.tOptionA);
    tOptionB = static_cast<Optional_1405EE4E0<long long>&&>(tOther.tOptionB);
    tOptionC = static_cast<Optional_1405EE4E0<long long>&&>(tOther.tOptionC);
    tOptionD = static_cast<Optional_1405EE4E0<long long>&&>(tOther.tOptionD);
    bEnabled = tOther.bEnabled;
}
