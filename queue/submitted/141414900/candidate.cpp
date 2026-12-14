struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

// The sub-message held in field 7.
struct Sub_141414900
{
    void* pVtable;                      // 0x00
    char* pUnknownData;                 // 0x08
    unsigned long long nUnknownSize;    // 0x10
    char pad18[0x18];                   // 0x18
    unsigned int nHasBits;              // 0x30
    char pad34[0x04];                   // 0x34
    char aFields[0x1C];                 // 0x38

    void Clear()
    {
        if (nHasBits & 0x7f)
            memset(aFields, 0, sizeof(aFields));
        memset(&nHasBits, 0, sizeof(nHasBits));
        pUnknownData[0] = 0;
        nUnknownSize = 0;
    }
};

struct Message_141414900
{
    void* pVtable;                      // 0x00
    char* pUnknownData;                 // 0x08
    unsigned long long nUnknownSize;    // 0x10
    char pad18[0x18];                   // 0x18
    unsigned int nHasBits;              // 0x30
    char pad34[0x04];                   // 0x34
    ProtoString_1413B9650* pName;       // 0x38
    int nValue40;                       // 0x40
    char aFields44[0x18];               // 0x44
    int nValue5C;                       // 0x5C
    Sub_141414900* pSub;                // 0x60
};

// Clears the message: scalars back to their defaults, the name, the sub-message, the has-bits and the unknown fields.
// 0x0000000141414900
void sub_0000000141414900(Message_141414900* pMessage)
{
    if (pMessage->nHasBits & 0xff)
    {
        memset(pMessage->aFields44, 0, sizeof(pMessage->aFields44));
        pMessage->nValue40 = 1;
        if ((bool)((pMessage->nHasBits >> 1) & 1))
        {
            ProtoString_1413B9650* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
            {
                pName->pData[0] = 0;
                pName->nSize = 0;
            }
        }
        if ((bool)((pMessage->nHasBits >> 6) & 1))
        {
            if (pMessage->pSub)
                pMessage->pSub->Clear();
        }
        pMessage->nValue5C = 1;
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->pUnknownData[0] = 0;
    pMessage->nUnknownSize = 0;
}
