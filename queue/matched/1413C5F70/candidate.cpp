extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_1413C5F70
{
    void* pVtbl;                            // 0x00
    char* pUnknown;                         // 0x08
    unsigned long long nUnknownSize;        // 0x10
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* pFirst;          // 0x38
    ProtoString_1413B9650* pSecond;         // 0x40
    ProtoString_1413B9650* pThird;          // 0x48
    int n50;                                // 0x50
};

inline bool HasBit_1413C5F70(const Message_1413C5F70* pMessage, unsigned int nBit)
{
    return ((pMessage->nHasBits >> nBit) & 1) != 0;
}

inline void ClearString_1413C5F70(ProtoString_1413B9650* pString)
{
    pString->pData[0] = '\0';
    pString->nSize = 0;
}

// Clears the message: the three string fields that are set and not the shared empty string, the number, the has
// bits and the unknown fields.
// 0x00000001413C5F70
void sub_00000001413C5F70(Message_1413C5F70* pMessage)
{
    if (pMessage->nHasBits & 0xF)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        if (HasBit_1413C5F70(pMessage, 0) && pMessage->pFirst != pEmpty)
            ClearString_1413C5F70(pMessage->pFirst);
        if (HasBit_1413C5F70(pMessage, 1) && pMessage->pSecond != pEmpty)
            ClearString_1413C5F70(pMessage->pSecond);
        if (HasBit_1413C5F70(pMessage, 2) && pMessage->pThird != pEmpty)
            ClearString_1413C5F70(pMessage->pThird);
        pMessage->n50 = 0;
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->pUnknown[0] = '\0';
    pMessage->nUnknownSize = 0;
}
