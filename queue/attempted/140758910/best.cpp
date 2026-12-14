// Serializes a message with three optional fields (an int as 1, then 2 and 3) into the output buffer, then any unknown fields.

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

sub_000000014122C650Res* sub_0000000140719C70(int nField, int nValue, sub_000000014122C650Res* pOut);   // 0x0000000140719C70
sub_000000014122C650Res* sub_0000000140711FE0(int nField, void* pSource, sub_000000014122C650Res* pOut);   // 0x0000000140711FE0
sub_000000014122C650Res* sub_0000000140713C40(int nMode, void* pSource, sub_000000014122C650Res* pOut);   // 0x0000000140713C40

struct Strc_140758910
{
    void* p0;
    sub_000000014122C650Inner tInner;       // 0x08
    unsigned int nFlags;                    // 0x10
    void* pSecond;                          // 0x18
    void* pThird;                           // 0x20
    int nFirst;                             // 0x28
    sub_000000014122C650Res* Get(sub_000000014122C650Res* pOut);
};

// 0x0000000140758910
sub_000000014122C650Res* Strc_140758910::Get(sub_000000014122C650Res* pOut)
{
    if (static_cast<unsigned char>(nFlags) & 1)
        pOut = sub_0000000140719C70(1, nFirst, pOut);
    bool bSecond = (nFlags >> 1) & 1;
    if (bSecond)
        pOut = sub_0000000140713C40(2, pSecond, pOut);
    bool bThird = (nFlags >> 2) & 1;
    if (bThird)
        pOut = sub_0000000140711FE0(3, pThird, pOut);
    if (tInner.pNode && tInner.pNode->p8)
        return tInner.Get(pOut);
    return pOut;
}
