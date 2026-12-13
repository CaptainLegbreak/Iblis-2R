// Writes the message's set fields (1: the string, 2: the int32) to the output, then any unknown fields it carries.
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
sub_000000014122C650Res* sub_0000000140719C70(int nField, int nValue, sub_000000014122C650Res* pOut);    // 0x0000000140719C70

struct Message_14118A940
{
    void* pVtbl;
    sub_000000014122C650Inner tMetadata;   // 0x08
    unsigned int nHasBits;                 // 0x10
    void* pName;                           // 0x18
    int nValue;                            // 0x20
};

// 0x000000014118A940
sub_000000014122C650Res* sub_000000014118A940(Message_14118A940* pThis, sub_000000014122C650Res* pTarget)
{
    sub_000000014122C650Res* pOut = pTarget;
    if (static_cast<unsigned char>(pThis->nHasBits) & 1)
        pOut = sub_0000000140713C40(1, pThis->pName, pOut);
    bool bValue = (pThis->nHasBits >> 1) & 1;
    if (bValue)
        pOut = sub_0000000140719C70(2, pThis->nValue, pOut);
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        return pThis->tMetadata.Get(pOut);
    return pOut;
}
