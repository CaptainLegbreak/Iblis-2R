struct String_140035890
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                         // 0x18

    String_140035890()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        aBuffer[0] = 0;
    }
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

extern const char g_000000014171D2C4[2];   // 0x000000014171D2C4

inline unsigned long long Length_1412C69C0(const char* szText)
{
    unsigned long long n = 0;
    while (szText[n])
        ++n;
    return n;
}

// A callback slot: the tagged word (1 = empty) and its inline storage.
struct Callback_1412C69C0
{
    unsigned long long aWords[5];

    Callback_1412C69C0()
    {
        aWords[0] = 1;
        aWords[1] = 0;
        aWords[2] = 0;
        aWords[3] = 0;
        aWords[4] = 0;
    }
};

struct Settings_1412C69C0
{
    bool bEnabled;                      // 0x00
    Callback_1412C69C0 tFirst;          // 0x08
    Callback_1412C69C0 tSecond;         // 0x30
    String_140035890 tName;             // 0x58
    String_140035890 tPath;             // 0x80
    String_140035890 tA8;               // 0xA8
    String_140035890 tD0;               // 0xD0
    String_140035890 tF8;               // 0xF8
    bool b120;                          // 0x120
    unsigned long long nTimeout;        // 0x128
    unsigned long long nLongTimeout;    // 0x130

    Settings_1412C69C0();
};

// 0x00000001412C69C0
Settings_1412C69C0::Settings_1412C69C0()
    : bEnabled(true), b120(false), nTimeout(15000000000ull), nLongTimeout(60000000000ull)
{
    sub_000000014005CDA0(&tPath, g_000000014171D2C4, Length_1412C69C0(g_000000014171D2C4));
}
