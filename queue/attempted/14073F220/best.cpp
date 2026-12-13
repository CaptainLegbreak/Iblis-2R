// 0x000000014073F220  lane 2r-djd1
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
sub_000000014122C650Res* sub_0000000140719C70(int nMode, int nValue, sub_000000014122C650Res* pOut);   // 0x0000000140719C70

struct Strc_14073F220
{
    void* p0;                               // 0x00
    sub_000000014122C650Inner tInner;       // 0x08
    unsigned nFlags;                        // 0x10
    void* pSource;                          // 0x18
    int nValue;                             // 0x20
    sub_000000014122C650Res* Get(sub_000000014122C650Res* pOut);
};

// 0x000000014073F220
sub_000000014122C650Res* Strc_14073F220::Get(sub_000000014122C650Res* pTarget)
{
    sub_000000014122C650Res* pOut = pTarget;
    if ((unsigned char)nFlags & 1)
        pOut = sub_0000000140719C70(1, nValue, pOut);
    if ((unsigned char)(nFlags >> 1) & 1)
        pOut = sub_0000000140713C40(2, pSource, pOut);
    if (tInner.pNode && tInner.pNode->p8)
        return tInner.Get(pOut);
    return pOut;
}
