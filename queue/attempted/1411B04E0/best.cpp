// Serializes a message with three optional fields (1, 2 and 3) into the output buffer, then any unknown fields.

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

sub_000000014122C650Res* sub_0000000140713C40(int nMode, void* pSource, sub_000000014122C650Res* pOut);   // 0x0000000140713C40
sub_000000014122C650Res* sub_0000000140711FE0(int nField, void* pSource, sub_000000014122C650Res* pOut);   // 0x0000000140711FE0
sub_000000014122C650Res* sub_0000000140719C70(int nField, unsigned int nValue, sub_000000014122C650Res* pOut);   // 0x0000000140719C70

struct Strc_1411B04E0
{
    void* p0;
    sub_000000014122C650Inner tInner;       // 0x08
    unsigned int nFlags;                    // 0x10
    void* pFirst;                           // 0x18
    void* pSecond;                          // 0x20
    unsigned int nThird;                    // 0x28
    sub_000000014122C650Res* Get(sub_000000014122C650Res* pOut);
};

// 0x00000001411B04E0
sub_000000014122C650Res* Strc_1411B04E0::Get(sub_000000014122C650Res* pOut)
{
    bool bFirst = nFlags & 1;
    if (bFirst)
        pOut = sub_0000000140713C40(1, pFirst, pOut);
    bool bSecond = (nFlags >> 1) & 1;
    if (bSecond)
        pOut = sub_0000000140711FE0(2, pSecond, pOut);
    bool bThird = (nFlags >> 2) & 1;
    if (bThird)
        pOut = sub_0000000140719C70(3, nThird, pOut);
    if (tInner.pNode && tInner.pNode->p8)
        return tInner.Get(pOut);
    return pOut;
}
