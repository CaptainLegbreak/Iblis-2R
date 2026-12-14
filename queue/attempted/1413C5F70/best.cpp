// 0x00000001413C5F70: Clear() of a generated message with three string fields and one scalar.

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_1413C5F70
{
    const void* pVtbl;                      // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char aUnk18[0x18];
    unsigned aHasBits[1];                   // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* pA;              // 0x38
    ProtoString_1413B9650* pB;              // 0x40
    ProtoString_1413B9650* pC;              // 0x48
    int n50;                                // 0x50
};

static inline void ClearString(ProtoString_1413B9650* pString, ProtoString_1413B9650* pDefault)
{
    if (pString != pDefault)
    {
        pString->pData[0] = 0;
        pString->nSize = 0;
    }
}

// 0x00000001413C5F70
void sub_00000001413C5F70(Message_1413C5F70* pThis)
{
    if (pThis->aHasBits[0] & 0xF)
    {
        ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
        if (pThis->aHasBits[0] & 1)
            ClearString(pThis->pA, pDefault);
        if (static_cast<bool>((pThis->aHasBits[0] >> 1) & 1))
            ClearString(pThis->pB, pDefault);
        if (static_cast<bool>((pThis->aHasBits[0] >> 2) & 1))
            ClearString(pThis->pC, pDefault);
        pThis->n50 = 0;
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->tUnknown.pData[0] = 0;
    pThis->tUnknown.nSize = 0;
}
