// Constructor of a settings record: an empty callback, the path "./", 0x2000, three empty strings and two blocks of
// defaults.
struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000F;
        pData[0] = 0;
    }
    String_1400357E0(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};

union Tagged_140751C10
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
struct Callback_140751C10
{
    Tagged_140751C10 tTagged;
    char aStorage[0x20];
    Callback_140751C10() { tTagged.nValue = 1; }   // empty
};

struct Defaults_140751C10
{
    long long nId = -1;               // 0x00
    int nKind = 4;                    // 0x08
    int nCount = 1;                   // 0x0C
    long long n10 = 0;                // 0x10
    long long n18 = 0;                // 0x18
};

struct Settings_140751C10
{
    Callback_140751C10 tCallback;     // 0x00
    String_1400357E0 tPath;           // 0x28
    int nSize = 0x2000;               // 0x50
    bool bEnabled = true;             // 0x54
    String_1400357E0 tFirst;          // 0x58
    String_1400357E0 tSecond;         // 0x80
    String_1400357E0 tThird;          // 0xA8
    short n0D0 = 1;                   // 0xD0
    Defaults_140751C10 tFirstDefaults;    // 0xD8
    long long nId2 = -1;              // 0xF8
    int nKind2 = 4;                   // 0x100
    int nCount2 = 1;                  // 0x104
    int n108 = 0;                     // 0x108
    long long n110 = 0;               // 0x110
    long long n118 = 0;               // 0x118

    Settings_140751C10();
};

// 0x0000000140751C10
Settings_140751C10::Settings_140751C10() : tPath("./", 2)
{
}
