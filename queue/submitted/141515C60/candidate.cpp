struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_141515C60
{
    void* pVtable;                      // 0x00
    char* pUnknownData;                 // 0x08
    unsigned long long nUnknownSize;    // 0x10
    char pad18[0x18];                   // 0x18
    unsigned int nHasBits;              // 0x30
    ProtoString_1413B9650* pString38;   // 0x38
    ProtoString_1413B9650* pString40;   // 0x40
    ProtoString_1413B9650* pString48;   // 0x48
    ProtoString_1413B9650* pString50;   // 0x50
    int nValue58;                       // 0x58
};

inline void ClearString_141515C60(ProtoString_1413B9650* pString, ProtoString_1413B9650* pEmpty)
{
    if (pString != pEmpty)
    {
        pString->pData[0] = 0;
        pString->nSize = 0;
    }
}

// Clears a message with four string fields and an integer field, then its unknown fields.
// 0x0000000141515C60
void sub_0000000141515C60(Message_141515C60* pMessage)
{
    if (pMessage->nHasBits & 0x1f)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        if (pMessage->nHasBits & 1)
            ClearString_141515C60(pMessage->pString38, pEmpty);
        const bool bHas40 = ((pMessage->nHasBits >> 1) & 1) != 0;
        if (bHas40)
            ClearString_141515C60(pMessage->pString40, pEmpty);
        const bool bHas48 = ((pMessage->nHasBits >> 2) & 1) != 0;
        if (bHas48)
            ClearString_141515C60(pMessage->pString48, pEmpty);
        const bool bHas50 = ((pMessage->nHasBits >> 3) & 1) != 0;
        if (bHas50)
            ClearString_141515C60(pMessage->pString50, pEmpty);
        pMessage->nValue58 = 0;
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->pUnknownData[0] = 0;
    pMessage->nUnknownSize = 0;
}
