struct Unknown_14074CA20
{
    void* p0;
    void* p8;         // 0x08
};

struct Message_00000001411BD690
{
    void* p0;                          // 0x00
    Unknown_14074CA20* pInner;    // 0x08
    unsigned int aHasBits[1];          // 0x10
    char aPad14[4];
    void* pName;                       // 0x18
    unsigned long long nValue;         // 0x20

    bool HasName() const { return (aHasBits[0] & 0x1u) != 0; }
    bool HasValue() const { return (aHasBits[0] & 0x2u) != 0; }
};

void sub_0000000140A7CA10(int nField, const void* pValue, void* pOutput);   // 0x0000000140A7CA10
void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void Forward(Unknown_14074CA20** ppInner, void* pArg);   // 0x0000000140A6CB10

// Writes field 1 (string) and field 2 (varint) when present, then any unknown fields.
// 0x00000001411BD690
void sub_00000001411BD690(Message_00000001411BD690* pSelf, void* pOutput)
{
    if (pSelf->HasName())
        sub_0000000140A7CA10(1, pSelf->pName, pOutput);
    if (pSelf->HasValue())
    {
        unsigned long long nValue = pSelf->nValue;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if (pSelf->pInner && pSelf->pInner->p8)
        Forward(&pSelf->pInner, pOutput);
}
