// Protobuf (lite) message Clear(): when any of the first eight has-bits is set, zeroes the scalar fields and empties
// the two string fields that are set (unless they point at the shared empty string); then clears the has-bits and
// empties the unknown-fields string.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;                   // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_1413F0750
{
    void* pVtbl;
    ProtoString_1413B9650 tUnknownFields;            // 0x08
    char aUnk18[0x18];
    unsigned int aHasBits[1];                   // 0x30
    char aUnk34[0x4];
    unsigned long long nUnk38;                  // 0x38
    unsigned long long nUnk40;                  // 0x40
    ProtoString_1413B9650* pString48;                // 0x48
    ProtoString_1413B9650* pString50;                // 0x50
    unsigned long long nUnk58;                  // 0x58
    unsigned long long nUnk60;                  // 0x60
    int nUnk68;                                 // 0x68
};

// 0x00000001413F0750
void sub_00000001413F0750(Message_1413F0750* pMessage)
{
    if (pMessage->aHasBits[0] & 0xFF)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        memset(&pMessage->nUnk38, 0, reinterpret_cast<char*>(&pMessage->nUnk40) - reinterpret_cast<char*>(&pMessage->nUnk38) + sizeof(pMessage->nUnk40));
        memset(&pMessage->nUnk58, 0, reinterpret_cast<char*>(&pMessage->nUnk68) - reinterpret_cast<char*>(&pMessage->nUnk58) + sizeof(pMessage->nUnk68));
        unsigned int nBits = pMessage->aHasBits[0];
        if (static_cast<unsigned char>(nBits >> 4) & 1)
        {
            if (pMessage->pString48 != pEmpty)
                pMessage->pString48->Clear();
        }
        nBits = pMessage->aHasBits[0];
        if (static_cast<unsigned char>(nBits >> 5) & 1)
        {
            if (pMessage->pString50 != pEmpty)
                pMessage->pString50->Clear();
        }
    }
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    pMessage->tUnknownFields.Clear();
}
