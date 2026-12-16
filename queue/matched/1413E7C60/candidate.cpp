// Clears a generated message: its number, its two strings unless they are the shared empty string, its presence
// bits and its unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
{
    char* pData;               // +0x00
    unsigned long long nSize;  // +0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct sub_00000001413E7C60_Message
{
    void* pVtbl;                                   // +0x00
    ProtoString_1413B9650 tUnknown;          // +0x08
    char unk0x18[0x18];
    unsigned int aHasBits[1];                      // +0x30

    bool HasBit(int nIndex) const
    {
        return ((aHasBits[nIndex / 32] >> (nIndex % 32)) & 1) != 0;
    }
    char unk0x34[0x04];
    long long nValue;                              // +0x38
    ProtoString_1413B9650* pFirst;           // +0x40
    ProtoString_1413B9650* pSecond;          // +0x48
};

// 0x00000001413E7C60
void sub_00000001413E7C60(sub_00000001413E7C60_Message* pThis)
{
    if (pThis->aHasBits[0] & 7)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        pThis->nValue = 0;
        if (pThis->HasBit(1))
        {
            if (pThis->pFirst != pEmpty)
                pThis->pFirst->Clear();
        }
        if (pThis->HasBit(2))
        {
            if (pThis->pSecond != pEmpty)
                pThis->pSecond->Clear();
        }
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->tUnknown.Clear();
}
