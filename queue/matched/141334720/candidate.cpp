extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_14132B2C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Message_141334720
{
    void* pVtbl;                            // 0x00
    char* pUnknown;                         // 0x08
    unsigned long long nUnknownSize;        // 0x10
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_14132B2C0* pFirst;          // 0x38
    ProtoString_14132B2C0* pSecond;         // 0x40
    ProtoString_14132B2C0* pThird;          // 0x48
};

inline bool HasBit_141334720(const Message_141334720* pMessage, unsigned int nBit)
{
    return ((pMessage->nHasBits >> nBit) & 1) != 0;
}

inline void ClearString_141334720(ProtoString_14132B2C0* pString)
{
    pString->pData[0] = '\0';
    pString->nSize = 0;
}

// Clears the message: the three string fields that are set and not the shared empty string, the has
// bits and the unknown fields.
// 0x0000000141334720
void sub_0000000141334720(Message_141334720* pMessage)
{
    if (pMessage->nHasBits & 7)
    {
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        if (HasBit_141334720(pMessage, 0) && pMessage->pFirst != pEmpty)
            ClearString_141334720(pMessage->pFirst);
        if (HasBit_141334720(pMessage, 1) && pMessage->pSecond != pEmpty)
            ClearString_141334720(pMessage->pSecond);
        if (HasBit_141334720(pMessage, 2) && pMessage->pThird != pEmpty)
            ClearString_141334720(pMessage->pThird);
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->pUnknown[0] = '\0';
    pMessage->nUnknownSize = 0;
}
