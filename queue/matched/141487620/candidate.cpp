struct ProtoString_14132B2C0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Message_141487620
{
    void* pVtable;                      // 0x00
    char* pUnknownData;                 // 0x08
    unsigned long long nUnknownSize;    // 0x10
    char pad18[0x18];                   // 0x18
    unsigned int nHasBits;              // 0x30
    ProtoString_14132B2C0* pString38;   // 0x38
    ProtoString_14132B2C0* pString40;   // 0x40
    ProtoString_14132B2C0* pString48;   // 0x48
    ProtoString_14132B2C0* pString50;   // 0x50
    int nValue58;                       // 0x58
};

inline void ClearString_141487620(ProtoString_14132B2C0* pString, ProtoString_14132B2C0* pEmpty)
{
    if (pString != pEmpty)
    {
        pString->pData[0] = 0;
        pString->nSize = 0;
    }
}

// Clears a message with four string fields and an integer field, then its unknown fields.
// 0x0000000141487620
void sub_0000000141487620(Message_141487620* pMessage)
{
    if (pMessage->nHasBits & 0x1f)
    {
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        if (pMessage->nHasBits & 1)
            ClearString_141487620(pMessage->pString38, pEmpty);
        const bool bHas40 = ((pMessage->nHasBits >> 1) & 1) != 0;
        if (bHas40)
            ClearString_141487620(pMessage->pString40, pEmpty);
        const bool bHas48 = ((pMessage->nHasBits >> 2) & 1) != 0;
        if (bHas48)
            ClearString_141487620(pMessage->pString48, pEmpty);
        const bool bHas50 = ((pMessage->nHasBits >> 3) & 1) != 0;
        if (bHas50)
            ClearString_141487620(pMessage->pString50, pEmpty);
        pMessage->nValue58 = 0;
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->pUnknownData[0] = 0;
    pMessage->nUnknownSize = 0;
}
