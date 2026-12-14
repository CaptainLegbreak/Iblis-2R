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

sub_000000014122C650Res* sub_0000000140711FE0(int nField, void* pValue, sub_000000014122C650Res* pOut);   // 0x0000000140711FE0
sub_000000014122C650Res* sub_0000000140719C70(int nField, int nValue, sub_000000014122C650Res* pOut);   // 0x0000000140719C70

struct Message_14127B000
{
    void* pVtbl;                            // 0x00
    sub_000000014122C650Inner tInner;       // 0x08
    unsigned int aHasBits[1];               // 0x10
    unsigned int nCachedSize;               // 0x14
    void* pFirst;                           // 0x18
    int nSecond;                            // 0x20
    int nThird;                             // 0x24

    bool HasFirst() const { return (aHasBits[0] & 0x1u) != 0; }
    bool HasSecond() const { return (aHasBits[0] & 0x2u) != 0; }
    bool HasThird() const { return (aHasBits[0] & 0x4u) != 0; }
};

// Writes fields 1 (64-bit integer), 2 and 3 (32-bit varints) when present, then the unknown fields, returning the end of the output.
// 0x000000014127B000
sub_000000014122C650Res* sub_000000014127B000(Message_14127B000* pMessage, sub_000000014122C650Res* pTarget)
{
    if (pMessage->HasFirst())
        pTarget = sub_0000000140711FE0(1, pMessage->pFirst, pTarget);
    if (pMessage->HasSecond())
        pTarget = sub_0000000140719C70(2, pMessage->nSecond, pTarget);
    if (pMessage->HasThird())
        pTarget = sub_0000000140719C70(3, pMessage->nThird, pTarget);
    if (pMessage->tInner.pNode && pMessage->tInner.pNode->p8)
        return pMessage->tInner.Get(pTarget);
    return pTarget;
}
