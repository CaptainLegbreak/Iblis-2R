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

struct sub_000000014122C650Strc
{
    void* p0;
    sub_000000014122C650Inner tInner;
    sub_000000014122C650Res* Get(sub_000000014122C650Res* pOut);
};

// 0x000000014122C650
sub_000000014122C650Res* sub_000000014122C650Strc::Get(sub_000000014122C650Res* pOut)
{
    if (tInner.pNode && tInner.pNode->p8)
        return tInner.Get(pOut);
    return pOut;
}
