// 0x00000001411BAA00  computes and caches a message's serialized size: optional sub-message (field 1), optional
// bool (field 2), optional bytes (field 3), plus unknown fields.

struct Unknown_14074CA20
{
    void* p0;
    void* p8;
};

struct String_1411BAA00
{
    char* pData;                    // 0x00
    unsigned int nSize;             // 0x08
};

struct Message_1411BAA00
{
    void* pVtbl;                         // 0x00
    Unknown_14074CA20* pUnknown;         // 0x08
    unsigned int nHasBits;               // 0x10
    int nCachedSize;                     // 0x14
    void* pFirst;                        // 0x18
    String_1411BAA00* pThird;            // 0x20
};

struct Default_1411BAA00
{
    char unk0x00[0x18];
    void* pFirst;                        // 0x18
};
extern Default_1411BAA00* g_0000000141E0FAC8;   // 0x0000000141E0FAC8

int sub_000000014118E1C0(void* pMessage);   // 0x000000014118E1C0
int sub_0000000140A6CFB0(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

inline int VarintSize32_1411BAA00(unsigned int nValue)
{
    if (nValue < 0x80) return 1;
    if (nValue < 0x4000) return 2;
    if (nValue < 0x200000) return 3;
    if (nValue < 0x10000000) return 4;
    return 5;
}

// 0x00000001411BAA00
int sub_00000001411BAA00(Message_1411BAA00* pThis)
{
    int nTotal = 0;
    unsigned int nBits = pThis->nHasBits;
    if ((unsigned char)nBits != 0)
    {
        if ((bool)(nBits & 1))
            nTotal = sub_000000014118E1C0(pThis->pFirst ? pThis->pFirst : g_0000000141E0FAC8->pFirst) + 1;
        nBits = pThis->nHasBits;
        if ((bool)((nBits >> 1) & 1))
            nTotal += 2;
        if ((bool)((nBits >> 2) & 1))
        {
            unsigned int nSize = pThis->pThird->nSize;
            nTotal += nSize + VarintSize32_1411BAA00(nSize) + 1;
        }
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nTotal += sub_0000000140A6CFB0(&pThis->pUnknown);
    pThis->nCachedSize = nTotal;
    return nTotal;
}
