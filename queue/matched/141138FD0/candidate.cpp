struct Unknown_1406DCD20
{
    void* p0;
    void* p8;         // 0x08
};

struct Message_0000000141138FD0
{
    void* p0;                          // 0x00
    Unknown_1406DCD20* pInner;    // 0x08
    unsigned int aHasBits[1];          // 0x10
    char aPad14[4];
    void* pName;                       // 0x18
    unsigned long long nValue;         // 0x20

    bool HasName() const { return (aHasBits[0] & 0x1u) != 0; }
    bool HasValue() const { return (aHasBits[0] & 0x2u) != 0; }
};

void sub_0000000140A02D00(int nField, const void* pValue, void* pOutput);   // 0x0000000140A02D00
void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
void Forward(Unknown_1406DCD20** ppInner, void* pArg);   // 0x00000001409F2E00

// Writes field 1 (string) and field 2 (varint) when present, then any unknown fields.
// 0x0000000141138FD0
void sub_0000000141138FD0(Message_0000000141138FD0* pSelf, void* pOutput)
{
    if (pSelf->HasName())
        sub_0000000140A02D00(1, pSelf->pName, pOutput);
    if (pSelf->HasValue())
    {
        unsigned long long nValue = pSelf->nValue;
        sub_00000001409F1D20(pOutput, 0x10);
        sub_00000001409F1F00(pOutput, nValue);
    }
    if (pSelf->pInner && pSelf->pInner->p8)
        Forward(&pSelf->pInner, pOutput);
}
