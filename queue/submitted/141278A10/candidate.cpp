struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                  // 0x08
};

void sub_0000000140A7CA10(int nField, const void* pValue, void* pOutput);   // 0x0000000140A7CA10
void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B8F0(void* pTarget, unsigned long long nValue);   // 0x0000000140A6B8F0
void Forward(Unknown_14074CA20** ppInner, void* pArg);   // 0x0000000140A6CB10

struct Message_141278A10
{
    void* p0;                          // 0x00
    Unknown_14074CA20* pInner;         // 0x08
    unsigned int aHasBits[1];          // 0x10
    int nCachedSize;                   // 0x14
    unsigned long long nFirst;         // 0x18
    void* pSecond;                     // 0x20

    bool HasFirst() const { return (aHasBits[0] & 0x1u) != 0; }
    bool HasSecond() const { return (aHasBits[0] & 0x2u) != 0; }
};

// Writes field 1 (fixed 64-bit) and field 2 (string) when present, then any unknown fields.
// 0x0000000141278A10
void sub_0000000141278A10(Message_141278A10* pSelf, void* pOutput)
{
    if (pSelf->HasFirst())
    {
        unsigned long long nValue = pSelf->nFirst;
        sub_0000000140A6BA30(pOutput, 9);
        sub_0000000140A6B8F0(pOutput, nValue);
    }
    if (pSelf->HasSecond())
        sub_0000000140A7CA10(2, pSelf->pSecond, pOutput);
    if (pSelf->pInner && pSelf->pInner->p8)
        Forward(&pSelf->pInner, pOutput);
}
