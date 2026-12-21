// Move constructor of an object holding sixteen inline-buffer strings followed by plain data: moves each string
// (sub_00000001402A5050) and copies the rest member by member.
struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};

struct Block50_140C0FBC0 { char aData[0x50]; };
struct Block10_140C0FBC0 { char aData[0x10]; };
struct Block80_140C0FBC0 { char aData[0x80]; };
struct Block20_140C0FBC0 { char aData[0x20]; };

struct Object_140C0FBC0
{
    String_1402A5050 aStrings[16];              // 0x000
    Block50_140C0FBC0 tB80;                     // 0xB80
    Block10_140C0FBC0 tBD0;                     // 0xBD0
    Block80_140C0FBC0 tBE0;                     // 0xBE0
    int nC60;                                   // 0xC60
    Block10_140C0FBC0 tC64;                     // 0xC64
    Block20_140C0FBC0 tC74;                     // 0xC74
    Block10_140C0FBC0 tC94;                     // 0xC94
    unsigned long long nCA8;                    // 0xCA8

    Object_140C0FBC0(Object_140C0FBC0&& tOther);
};

// 0x0000000140C0FBC0
Object_140C0FBC0::Object_140C0FBC0(Object_140C0FBC0&& tOther) = default;
