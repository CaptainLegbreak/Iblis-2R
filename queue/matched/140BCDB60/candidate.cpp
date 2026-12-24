// 0x0000000140BCDB60  constructor: two empty strings, sixteen string slots and cleared fields.

#include <cstring>
#include <new>

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Unk1400C3E20
{
    char* pText;                            // 0x00
    unsigned __int64 nLength;               // 0x08
    unsigned __int64 nCapacity;             // 0x10
    char aBuffer[0x9A];                     // 0x18

    Unk1400C3E20();   // 0x00000001400C3E20
};

struct Object_140BCDB60
{
    String_1400357E0 tName;                 // 0x00
    int n28;                                // 0x28
    bool b2C;                               // 0x2C
    short n2E;                              // 0x2E
    bool b30;                               // 0x30
    String_1400357E0 tLabel;                // 0x38
    void* p60;                              // 0x60
    void* p68;                              // 0x68
    bool b70;                               // 0x70
    unsigned long long aSlots[16 * sizeof(Unk1400C3E20) / 8];   // 0x78  sixteen Unk1400C3E20
    unsigned char aBF8[0xE0];               // 0xBF8
    int nCD8;                               // 0xCD8
    int aCDC[17];                           // 0xCDC
    void* pD20;                             // 0xD20

    Object_140BCDB60();
};

// 0x0000000140BCDB60
Object_140BCDB60::Object_140BCDB60()
{
    sub_000000014005CDB0(&tName, "", 0);
    n28 = 0;
    b2C = false;
    n2E = 0;
    b30 = false;
    sub_000000014005CDB0(&tLabel, "", 0);
    p60 = nullptr;
    p68 = nullptr;
    b70 = false;
    Unk1400C3E20* pSlot = reinterpret_cast<Unk1400C3E20*>(aSlots);
    for (unsigned long long n = 16; n; --n, ++pSlot)
        new (pSlot) Unk1400C3E20();
    memset(aBF8, 0, sizeof(aBF8));
    nCD8 = 0;
    memset(aCDC, 0, sizeof(aCDC));
    pD20 = nullptr;
}
