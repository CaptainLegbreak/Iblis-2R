// Copy constructor of an object holding sixteen inline-buffer strings followed by plain data: copies each string
// (sub_0000000140111C30) and the rest member by member.
// A string with a 0x9A-character buffer of its own; its copy is built from the other string's text and length by
// sub_0000000140111C30 (which takes them as a view).
struct String_140C51380
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_140C51380(const String_140C51380& other);   // 0x0000000140111C30
};

struct Block50_140C51380 { char aData[0x50]; };
struct Block10_140C51380 { char aData[0x10]; };
struct Block80_140C51380 { char aData[0x80]; };
struct Block20_140C51380 { char aData[0x20]; };

struct Object_140C51380
{
    String_140C51380 aStrings[16];              // 0x000
    Block50_140C51380 tB80;                     // 0xB80
    Block10_140C51380 tBD0;                     // 0xBD0
    Block80_140C51380 tBE0;                     // 0xBE0
    int nC60;                                   // 0xC60
    Block10_140C51380 tC64;                     // 0xC64
    Block20_140C51380 tC74;                     // 0xC74
    Block10_140C51380 tC94;                     // 0xC94
    unsigned long long nCA8;                    // 0xCA8

    Object_140C51380(const Object_140C51380& tOther);
};

// 0x0000000140C51380
Object_140C51380::Object_140C51380(const Object_140C51380& tOther) = default;
