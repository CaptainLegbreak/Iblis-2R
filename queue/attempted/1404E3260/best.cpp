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

struct Entry_1404E2380
{
    FixedString<1024> tText;                // 0x000
    bool b418;                              // 0x418
    bool bAppendId;                         // 0x419

    __forceinline Entry_1404E2380() : b418(false), bAppendId(false) {}
    __forceinline Entry_1404E2380& operator=(Entry_1404E2380&& tOther)
    {
        tText.MoveFrom(tOther.tText);
        b418 = tOther.b418;
        bAppendId = tOther.bAppendId;
        return *this;
    }
};

struct Object_1404E2380
{
    Entry_1404E2380 tPc;                    // 0x0000
    Entry_1404E2380 tXboxOne;               // 0x0420
    Entry_1404E2380 tXboxSeries;            // 0x0840
    Entry_1404E2380 tPs4;                   // 0x0C60
    Entry_1404E2380 tPs5;                   // 0x1080
    Entry_1404E2380 tSwitch;                // 0x14A0

    __forceinline Object_1404E2380() {}
    ~Object_1404E2380();   // 0x00000001404E24F0

    __forceinline Object_1404E2380& operator=(Object_1404E2380&& tOther)
    {
        tPc = static_cast<Entry_1404E2380&&>(tOther.tPc);
        tXboxOne = static_cast<Entry_1404E2380&&>(tOther.tXboxOne);
        tXboxSeries = static_cast<Entry_1404E2380&&>(tOther.tXboxSeries);
        tPs4 = static_cast<Entry_1404E2380&&>(tOther.tPs4);
        tPs5 = static_cast<Entry_1404E2380&&>(tOther.tPs5);
        tSwitch = static_cast<Entry_1404E2380&&>(tOther.tSwitch);
        return *this;
    }
};
struct Panel_1404E2B70
{
    char unk0x00[0x180];
    Object_1404E2380 tLinks;                // 0x180
};
void sub_00000001404E3670(void* pUnused, Object_00000001407C68F0* pJson, const char* szPlatform, Entry_1404E2380* pLink);   // 0x00000001404E3670

// Reads the panel's link for every platform from the page's JSON value; an empty value clears them.
// 0x00000001404E3260
void sub_00000001404E3260(Panel_1404E2B70* pThis, const String_140035890* pText)
{
    pThis->tLinks = Object_1404E2380();
    if (pText->nSize)
    {
        Object_00000001407C68F0 tJson;
        sub_00000001407C8A30(&tJson, pText->pData, strlen(pText->pData), "unknown file");
        sub_00000001404E3670(nullptr, &tJson, "pc", &pThis->tLinks.tPc);
        sub_00000001404E3670(nullptr, &tJson, "x1", &pThis->tLinks.tXboxOne);
        sub_00000001404E3670(nullptr, &tJson, "xsx", &pThis->tLinks.tXboxSeries);
        sub_00000001404E3670(nullptr, &tJson, "ps4", &pThis->tLinks.tPs4);
        sub_00000001404E3670(nullptr, &tJson, "ps5", &pThis->tLinks.tPs5);
        sub_00000001404E3670(nullptr, &tJson, "nx", &pThis->tLinks.tSwitch);
    }
}
