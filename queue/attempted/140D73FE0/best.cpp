// 0x0000000140D73FE0: writes optional field 1 (the default instance's value when unset) and field 2, then the unknown fields.

struct sub_000000014122C650Node
{
    void* p0;
    void* p8;
};

struct sub_000000014122C650Res
{
    void* p0;
    void* p8;
};

struct sub_000000014122C650Inner
{
    sub_000000014122C650Node* pNode;
    sub_000000014122C650Res* Get(sub_000000014122C650Res* pOut);   // 0x0000000140A6CCA0
};

struct Value_140D73FE0;

struct Object_140D73900
{
    const void* pVtbl;                      // 0x00
    sub_000000014122C650Inner tInner;       // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    char unk0x14[4];
    Value_140D73FE0* pFirst;                // 0x18
    void* pSecond;                          // 0x20
};

extern Object_140D73900* g_0000000141DEB8D0;   // 0x0000000141DEB8D0
sub_000000014122C650Res* sub_00000001407131E0(int nField, Value_140D73FE0* pValue, sub_000000014122C650Res* pOut);   // 0x00000001407131E0
sub_000000014122C650Res* sub_0000000140711FE0(int nField, void* pValue, sub_000000014122C650Res* pOut);   // 0x0000000140711FE0

// 0x0000000140D73FE0
sub_000000014122C650Res* sub_0000000140D73FE0(Object_140D73900* pThis, sub_000000014122C650Res* pOut)
{
    if (pThis->nFirstByte & 1)
        pOut = sub_00000001407131E0(1, pThis->pFirst ? pThis->pFirst : g_0000000141DEB8D0->pFirst, pOut);
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
        pOut = sub_0000000140711FE0(2, pThis->pSecond, pOut);
    if (pThis->tInner.pNode && pThis->tInner.pNode->p8)
        return pThis->tInner.Get(pOut);
    return pOut;
}
