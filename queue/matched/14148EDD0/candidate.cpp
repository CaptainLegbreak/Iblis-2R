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

// A protobuf-lite message: unknown fields kept as a string, then the fields below.
struct Message_14148EDD0
{
    void* pVtbl;
    ProtoString_14132B2C0 tUnknownFields;   // 0x08
    char unk0x18[0x30 - 0x18];
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_14132B2C0* pString38;       // 0x38
    ProtoString_14132B2C0* pString40;       // 0x40
    ProtoString_14132B2C0* pString48;       // 0x48
    ProtoString_14132B2C0* pString50;       // 0x50
    long long n58;                          // 0x58
    long long n60;                          // 0x60
    ProtoString_14132B2C0* pString68;       // 0x68
    long long n70;                          // 0x70
    long long n78;                          // 0x78

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

#define ZR_HELPER_(f) reinterpret_cast<char*>(&f)
#define ZR_(first, last) memset(&first, 0, ZR_HELPER_(last) - ZR_HELPER_(first) + sizeof(last))

// Resets every field that is set and the two fields without presence bits, then the presence bits and the unknown fields.
// 0x000000014148EDD0
void Message_14148EDD0::Clear()
{
    if (aHasBits[0] & 255u)
    {
        // The empty default is read once: LTCG knew that clearing a string leaves it alone.
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        ZR_(n58, n60);
        if (HasBit(0) && pString38 != pEmpty)
            pString38->Clear();
        if (HasBit(1) && pString40 != pEmpty)
            pString40->Clear();
        if (HasBit(2) && pString48 != pEmpty)
            pString48->Clear();
        if (HasBit(3) && pString50 != pEmpty)
            pString50->Clear();
        if (HasBit(7) && pString68 != pEmpty)
            pString68->Clear();
    }
    ZR_(n70, n78);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknownFields.Clear();
}
