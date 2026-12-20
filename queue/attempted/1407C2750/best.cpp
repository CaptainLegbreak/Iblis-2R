// Constructor of a settings record: an empty callback, the path "./", 0x2000, three empty strings and two blocks of
// defaults.
struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000F;
        pData[0] = 0;
    }
    String_140035890(const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};

union Tagged_1407C2750
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
struct Callback_1407C2750
{
    Tagged_1407C2750 tTagged;
    char aStorage[0x20];
    Callback_1407C2750() { tTagged.nValue = 1; }   // empty
};

struct Defaults_1407C2750
{
    long long nId = -1;               // 0x00
    int nKind = 4;                    // 0x08
    int nCount = 1;                   // 0x0C
    long long n10 = 0;                // 0x10
    long long n18 = 0;                // 0x18
};

struct Settings_1407C2750
{
    Callback_1407C2750 tCallback;     // 0x00
    String_140035890 tPath;           // 0x28
    int nSize = 0x2000;               // 0x50
    bool bEnabled = true;             // 0x54
    String_140035890 tFirst;          // 0x58
    String_140035890 tSecond;         // 0x80
    String_140035890 tThird;          // 0xA8
    short n0D0 = 1;                   // 0xD0
    Defaults_1407C2750 tFirstDefaults;    // 0xD8
    long long nId2 = -1;              // 0xF8
    int nKind2 = 4;                   // 0x100
    int nCount2 = 1;                  // 0x104
    int n108 = 0;                     // 0x108
    long long n110 = 0;               // 0x110
    long long n118 = 0;               // 0x118

    Settings_1407C2750();
};

// 0x00000001407C2750
Settings_1407C2750::Settings_1407C2750() : tPath("./", 2)
{
}
