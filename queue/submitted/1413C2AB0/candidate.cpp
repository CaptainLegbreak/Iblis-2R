extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_1413C2AB0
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
};

inline bool HasBit_1413C2AB0(const Message_1413C2AB0* pMessage, unsigned int nBit)
{
    return ((pMessage->nHasBits >> nBit) & 1) != 0;
}

inline void ClearString_1413C2AB0(ProtoString_1413B9650* pString)
{
    pString->pData[0] = '\0';
    pString->nSize = 0;
}

// Clears the message: the three string fields that are set and not the shared empty string, the has
// bits and the unknown fields.
// 0x00000001413C2AB0
void sub_00000001413C2AB0(Message_1413C2AB0* pMessage)
{
    if (pMessage->nHasBits & 7)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        if (HasBit_1413C2AB0(pMessage, 0) && pMessage->pFirst != pEmpty)
            ClearString_1413C2AB0(pMessage->pFirst);
        if (HasBit_1413C2AB0(pMessage, 1) && pMessage->pSecond != pEmpty)
            ClearString_1413C2AB0(pMessage->pSecond);
        if (HasBit_1413C2AB0(pMessage, 2) && pMessage->pThird != pEmpty)
            ClearString_1413C2AB0(pMessage->pThird);
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->pUnknown[0] = '\0';
    pMessage->nUnknownSize = 0;
}
