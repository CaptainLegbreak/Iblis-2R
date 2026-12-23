#include <cstring>

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    void MoveFrom(String_140035890& tOther);   // 0x0000000140088E90
};
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nLength);   // 0x000000014005CEC0

// A string with its first N bytes in place; the top bit of its capacity marks storage it does not own.
template <unsigned long long N>
struct FixedString : String_140035890
{
    char aMore[N - 0x10];                   // 0x28

    __forceinline FixedString()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
        nCapacity = N - 1;
        bNotOwned = 1;
        sub_000000014005CEC0(this, 0);
        pData[0] = '\0';
        nSize = 0;
    }
};

struct Member_000000014006A120
{
    ~Member_000000014006A120();   // 0x000000014006A120
    char aData[0x38];
};

struct Object_00000001407C68F0
{
    Object_00000001407C68F0();   // 0x0000000140069180
    ~Object_00000001407C68F0() { Clear(); }
    void Clear();   // 0x0000000140069EC0

    char aHead[0x20];                       // 0x00
    Member_000000014006A120 tMember;        // 0x20
};
bool sub_00000001407C8A30(Object_00000001407C68F0* pJson, const char* szText, unsigned long long nLength, const char* szPath);   // 0x00000001407C8A30
// iblis: differs the same object under the type this unit uses

struct Names_1404E2180
{
    FixedString<32> tPc;                    // 0x000
    FixedString<32> tXboxOne;               // 0x038
    FixedString<32> tXboxSeries;            // 0x070
    FixedString<32> tPs4;                   // 0x0A8
    FixedString<32> tPs5;                   // 0x0E0
    FixedString<32> tSwitch;                // 0x118

    __forceinline Names_1404E2180() {}
    ~Names_1404E2180();   // 0x00000001404E25E0

    __forceinline Names_1404E2180& operator=(Names_1404E2180&& tOther)
    {
        tPc.MoveFrom(tOther.tPc);
        tXboxOne.MoveFrom(tOther.tXboxOne);
        tXboxSeries.MoveFrom(tOther.tXboxSeries);
        tPs4.MoveFrom(tOther.tPs4);
        tPs5.MoveFrom(tOther.tPs5);
        tSwitch.MoveFrom(tOther.tSwitch);
        return *this;
    }
};
struct Panel_1404E2B70
{
    char unk0x00[0x1A40];
    Names_1404E2180 tNames;                 // 0x1A40
};
void sub_00000001404E3AB0(void* pUnused, Object_00000001407C68F0* pJson, const char* szPlatform, String_140035890* pText);   // 0x00000001404E3AB0

// Reads the panel's text for every platform from the page's JSON value; an empty value clears them.
// 0x00000001404E3800
void sub_00000001404E3800(Panel_1404E2B70* pThis, const String_140035890* pText)
{
    pThis->tNames = Names_1404E2180();
    if (pText->nSize)
    {
        Object_00000001407C68F0 tJson;
        sub_00000001407C8A30(&tJson, pText->pData, strlen(pText->pData), "unknown file");
        sub_00000001404E3AB0(nullptr, &tJson, "pc", &pThis->tNames.tPc);
        sub_00000001404E3AB0(nullptr, &tJson, "x1", &pThis->tNames.tXboxOne);
        sub_00000001404E3AB0(nullptr, &tJson, "xsx", &pThis->tNames.tXboxSeries);
        sub_00000001404E3AB0(nullptr, &tJson, "ps4", &pThis->tNames.tPs4);
        sub_00000001404E3AB0(nullptr, &tJson, "ps5", &pThis->tNames.tPs5);
        sub_00000001404E3AB0(nullptr, &tJson, "nx", &pThis->tNames.tSwitch);
    }
}
