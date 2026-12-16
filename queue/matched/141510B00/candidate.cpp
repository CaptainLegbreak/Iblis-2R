extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_141510B00
{
    void* pVtbl;                            // 0x00
    char* pUnknown;                         // 0x08
    unsigned long long nUnknownSize;        // 0x10
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* pFirst;          // 0x38
    unsigned long long n40;                 // 0x40
    ProtoString_1413B9650* pThird;          // 0x48
    ProtoString_1413B9650* pFourth;         // 0x50
};

inline bool HasBit_141510B00(const Message_141510B00* pMessage, unsigned int nBit)
{
    return ((pMessage->nHasBits >> nBit) & 1) != 0;
}

inline void ClearString_141510B00(ProtoString_1413B9650* pString)
{
    pString->pData[0] = '\0';
    pString->nSize = 0;
}

// Clears the message: the three string fields that are set and not the shared empty string, the number, the has
// bits and the unknown fields.
// 0x0000000141510B00
void sub_0000000141510B00(Message_141510B00* pMessage)
{
    if (pMessage->nHasBits & 0xF)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        if (HasBit_141510B00(pMessage, 0) && pMessage->pFirst != pEmpty)
            ClearString_141510B00(pMessage->pFirst);
        pMessage->n40 = 0;
        if (HasBit_141510B00(pMessage, 2) && pMessage->pThird != pEmpty)
            ClearString_141510B00(pMessage->pThird);
        if (HasBit_141510B00(pMessage, 3) && pMessage->pFourth != pEmpty)
            ClearString_141510B00(pMessage->pFourth);
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->pUnknown[0] = '\0';
    pMessage->nUnknownSize = 0;
}
