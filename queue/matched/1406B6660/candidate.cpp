struct Unknown_1406DCD20
{
    void* p0;
    void* p8;
};

struct Message_1406B6660
{
    void* pVtbl;                       // 0x00
    Unknown_1406DCD20* pInner;           // 0x08
    unsigned int aHasBits[1];          // 0x10
    char aPad14[4];
    unsigned long long nValue;         // 0x18  field 1
    unsigned char bFlag;               // 0x20  field 2
};

void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
void Forward(Unknown_1406DCD20** ppInner, void* pArg);   // 0x00000001409F2E00

inline bool HasBit_1406B6660(const unsigned int* pBits, int nBit) { return (pBits[nBit / 32] >> (nBit % 32)) & 1; }

// Serializes field 1 (varint64) and field 2 (bool) when set, then any unknown fields.
// 0x00000001406B6660
void sub_00000001406B6660(Message_1406B6660* pSelf, void* pOutput)
{
    if (HasBit_1406B6660(pSelf->aHasBits, 0)) {
        unsigned long long nValue = pSelf->nValue;
        sub_00000001409F1D20(pOutput, 8);
        sub_00000001409F1F00(pOutput, nValue);
    }
    if (HasBit_1406B6660(pSelf->aHasBits, 1)) {
        unsigned char bFlag = pSelf->bFlag;
        sub_00000001409F1D20(pOutput, 0x10);
        sub_00000001409F1D20(pOutput, bFlag != 0);
    }
    if (pSelf->pInner && pSelf->pInner->p8)
        Forward(&pSelf->pInner, pOutput);
}
