struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                         // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        aBuffer[0] = 0;
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

extern const char g_0000000141631240[2];   // 0x0000000141631240

inline unsigned long long Length_141241E70(const char* szText)
{
    unsigned long long n = 0;
    while (szText[n])
        ++n;
    return n;
}

// A callback slot: the tagged word (1 = empty) and its inline storage.
struct Callback_141241E70
{
    unsigned long long aWords[5];

    Callback_141241E70()
    {
        aWords[0] = 1;
        aWords[1] = 0;
        aWords[2] = 0;
        aWords[3] = 0;
        aWords[4] = 0;
    }
};

struct Settings_141241E70
{
    bool bEnabled;                      // 0x00
    Callback_141241E70 tFirst;          // 0x08
    Callback_141241E70 tSecond;         // 0x30
    String_1400357E0 tName;             // 0x58
    String_1400357E0 tPath;             // 0x80
    String_1400357E0 tA8;               // 0xA8
    String_1400357E0 tD0;               // 0xD0
    String_1400357E0 tF8;               // 0xF8
    bool b120;                          // 0x120
    unsigned long long nTimeout;        // 0x128
    unsigned long long nLongTimeout;    // 0x130

    Settings_141241E70();
};

// 0x0000000141241E70
Settings_141241E70::Settings_141241E70()
    : bEnabled(true), b120(false), nTimeout(15000000000ull), nLongTimeout(60000000000ull)
{
    sub_000000014005CDB0(&tPath, g_0000000141631240, Length_141241E70(g_0000000141631240));
}
