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

struct Strc_1411FA910
{
    void* p0;
    sub_000000014122C650Inner tInner;       // 0x08
    bool bHas;                   // 0x10
    void* pField;                           // 0x18
    sub_000000014122C650Res* Get(sub_000000014122C650Res* pOut);
};

extern Strc_1411FA910* g_0000000141E0FDB8;   // 0x0000000141E0FDB8
sub_000000014122C650Res* sub_00000001411FE2A0(Strc_1411FA910* pThis, void* pField, sub_000000014122C650Res* pOut);   // 0x00000001411FE2A0

// 0x00000001411FA910
sub_000000014122C650Res* Strc_1411FA910::Get(sub_000000014122C650Res* pOut)
{
    if (bHas)
        pOut = sub_00000001411FE2A0(this, pField ? pField : g_0000000141E0FDB8->pField, pOut);
    if (tInner.pNode && tInner.pNode->p8)
        return tInner.Get(pOut);
    return pOut;
}
