// Move constructor of an object holding sixteen inline-buffer strings followed by plain data: moves each string
// (sub_000000014025D300) and copies the rest member by member.
struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
};

struct Block50_140B94F00 { char aData[0x50]; };
struct Block10_140B94F00 { char aData[0x10]; };
struct Block80_140B94F00 { char aData[0x80]; };
struct Block20_140B94F00 { char aData[0x20]; };

struct Object_140B94F00
{
    String_14025D300 aStrings[16];              // 0x000
    Block50_140B94F00 tB80;                     // 0xB80
    Block10_140B94F00 tBD0;                     // 0xBD0
    Block80_140B94F00 tBE0;                     // 0xBE0
    int nC60;                                   // 0xC60
    Block10_140B94F00 tC64;                     // 0xC64
    Block20_140B94F00 tC74;                     // 0xC74
    Block10_140B94F00 tC94;                     // 0xC94
    unsigned long long nCA8;                    // 0xCA8

    Object_140B94F00(Object_140B94F00&& tOther);
};

// 0x0000000140B94F00
Object_140B94F00::Object_140B94F00(Object_140B94F00&& tOther) = default;
