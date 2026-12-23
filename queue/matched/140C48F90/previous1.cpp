// 0x0000000140C48F90  constructor: two empty strings, sixteen string slots and cleared fields.

#include <cstring>
#include <new>

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Unk1400DB600
{
    char* pText;                            // 0x00
    unsigned __int64 nLength;               // 0x08
    unsigned __int64 nCapacity;             // 0x10
    char aBuffer[0x9A];                     // 0x18

    Unk1400DB600();   // 0x00000001400DB600
};

struct Object_140C48F90
{
    String_140035890 tName;                 // 0x00
    int n28;                                // 0x28
    bool b2C;                               // 0x2C
    short n2E;                              // 0x2E
    bool b30;                               // 0x30
    String_140035890 tLabel;                // 0x38
    void* p60;                              // 0x60
    void* p68;                              // 0x68
    bool b70;                               // 0x70
    unsigned long long aSlots[16 * sizeof(Unk1400DB600) / 8];   // 0x78  sixteen Unk1400DB600
    unsigned char aBF8[0xE0];               // 0xBF8
    int nCD8;                               // 0xCD8
    int aCDC[17];                           // 0xCDC
    void* pD20;                             // 0xD20

    Object_140C48F90();
};

// 0x0000000140C48F90
Object_140C48F90::Object_140C48F90()
{
    sub_000000014005CDA0(&tName, g_00000001415F6C40, 0);
    n28 = 0;
    b2C = false;
    n2E = 0;
    b30 = false;
    sub_000000014005CDA0(&tLabel, g_00000001415F6C40, 0);
    p60 = nullptr;
    p68 = nullptr;
    b70 = false;
    Unk1400DB600* pSlot = reinterpret_cast<Unk1400DB600*>(aSlots);
    for (unsigned long long n = 16; n; --n, ++pSlot)
        new (pSlot) Unk1400DB600();
    memset(aBF8, 0, sizeof(aBF8));
    nCD8 = 0;
    memset(aCDC, 0, sizeof(aCDC));
    pD20 = nullptr;
}
