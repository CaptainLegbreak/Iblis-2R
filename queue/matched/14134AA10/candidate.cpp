#include <cstring>

struct ProtoString_14132B2C0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

// A protobuf-lite message: unknown fields kept as a string, two 64-bit values, four strings, then three 64-bit values
// and a flag.
struct Message_14134AA10
{
    void* pVtbl;
    ProtoString_14132B2C0 tUnknownFields;   // 0x08
    char unk0x18[0x30 - 0x18];
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    long long n38;                          // 0x38
    long long n40;                          // 0x40
    ProtoString_14132B2C0* pString48;       // 0x48
    ProtoString_14132B2C0* pString50;       // 0x50
    ProtoString_14132B2C0* pString58;       // 0x58
    ProtoString_14132B2C0* pString60;       // 0x60
    long long n68;                          // 0x68
    long long n70;                          // 0x70
    long long n78;                          // 0x78
    bool b80;                               // 0x80

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

#define ZR_HELPER_(f) reinterpret_cast<char*>(&f)
#define ZR_(first, last) memset(&first, 0, ZR_HELPER_(last) - ZR_HELPER_(first) + sizeof(last))

// Resets every field that is set, then the presence bits and the unknown fields.
// 0x000000014134AA10
void Message_14134AA10::Clear()
{
    if (aHasBits[0] & 255u)
    {
        // The empty default is read once: LTCG knew that clearing a string leaves it alone.
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        ZR_(n38, n40);
        if (HasBit(4) && pString48 != pEmpty)
            pString48->Clear();
        if (HasBit(5) && pString50 != pEmpty)
            pString50->Clear();
        if (HasBit(6) && pString58 != pEmpty)
            pString58->Clear();
        if (HasBit(7) && pString60 != pEmpty)
            pString60->Clear();
    }
    if (aHasBits[0] & 7936u)
    {
        ZR_(n68, b80);
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknownFields.Clear();
}
