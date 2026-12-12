// Clears a small generated message: its two numbers, its name unless it is the shared empty name, its presence bits and its unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct sub_000000014142EA70_String
{
    char* pData;               // +0x00
    unsigned long long nSize;  // +0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern sub_000000014142EA70_String* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct sub_000000014142EA70_Message
{
    void* pVtbl;                                  // +0x00
    sub_000000014142EA70_String tUnknown;           // +0x08
    char unk0x18[0x18];
    unsigned int aHasBits[1];                      // +0x30

    bool HasBit(int nIndex) const
    {
        return (aHasBits[nIndex / 32] & (1u << (nIndex % 32))) != 0;
    }
    char unk0x34[0x04];
    long long nValue;                              // +0x38
    sub_000000014142EA70_String* pName;             // +0x40
    int nCount;                                    // +0x48
};

// 0x000000014142EA70
void sub_000000014142EA70(sub_000000014142EA70_Message* pThis)
{
    if (pThis->aHasBits[0] & 7)
    {
        pThis->nCount = 0;
        pThis->nValue = 0;
        if (pThis->HasBit(2))
        {
            if (pThis->pName != g_0000000141DEAF58)
                pThis->pName->Clear();
        }
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->tUnknown.Clear();
}
