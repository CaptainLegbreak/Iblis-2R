// Clears a small generated message: its two numbers, its two strings unless they are the shared empty string, its presence bits and its unknown fields.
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

struct sub_000000014142A9C0_Message
{
    void* pVtbl;                                  // +0x00
    ProtoString_1413B9650 tUnknown;           // +0x08
    char unk0x18[0x18];
    unsigned int aHasBits[1];                      // +0x30

    bool HasBit(int nIndex) const
    {
        return (aHasBits[nIndex / 32] & (1u << (nIndex % 32))) != 0;
    }
    char unk0x34[0x04];
    long long nValue0;                             // +0x38
    long long nValue1;                             // +0x40
    ProtoString_1413B9650* pName;             // +0x48
    ProtoString_1413B9650* pText;             // +0x50
};

// 0x000000014142A9C0
void sub_000000014142A9C0(sub_000000014142A9C0_Message* pThis)
{
    if (pThis->aHasBits[0] & 63)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        memset(&pThis->nValue0, 0, reinterpret_cast<char*>(&pThis->nValue1) - reinterpret_cast<char*>(&pThis->nValue0) + sizeof(pThis->nValue1));
        if (pThis->HasBit(4))
        {
            if (pThis->pName != pEmpty)
                pThis->pName->Clear();
        }
        if (pThis->HasBit(5))
        {
            if (pThis->pText != pEmpty)
                pThis->pText->Clear();
        }
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->tUnknown.Clear();
}
