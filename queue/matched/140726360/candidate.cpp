struct Unknown_14074CA20
{
    void* p0;
    void* p8;
};

struct Message_140726360
{
    void* pVtbl;                       // 0x00
    Unknown_14074CA20* pInner;           // 0x08
    unsigned int aHasBits[1];          // 0x10
    char aPad14[4];
    unsigned long long nValue;         // 0x18  field 1
    unsigned char bFlag;               // 0x20  field 2
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void Forward(Unknown_14074CA20** ppInner, void* pArg);   // 0x0000000140A6CB10

inline bool HasBit_140726360(const unsigned int* pBits, int nBit) { return (pBits[nBit / 32] >> (nBit % 32)) & 1; }

// Serializes field 1 (varint64) and field 2 (bool) when set, then any unknown fields.
// 0x0000000140726360
void sub_0000000140726360(Message_140726360* pSelf, void* pOutput)
{
    if (HasBit_140726360(pSelf->aHasBits, 0)) {
        unsigned long long nValue = pSelf->nValue;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if (HasBit_140726360(pSelf->aHasBits, 1)) {
        unsigned char bFlag = pSelf->bFlag;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BA30(pOutput, bFlag != 0);
    }
    if (pSelf->pInner && pSelf->pInner->p8)
        Forward(&pSelf->pInner, pOutput);
}
