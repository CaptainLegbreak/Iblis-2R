// Ported by tools/clone_port.py from the verified 0x00000001411B9F50 (sub_00000001411B9F50): the same code once relocations are masked.
// 0x00000001411B9F50: writes optional field 1 (the default instance's value when unset) and field 2, then the unknown fields.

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

struct Value_1411B9F50;

struct Deletable_000000014126A160
{
    const void* pVtbl;                      // 0x00
    sub_000000014122C650Inner tInner;       // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    char unk0x14[4];
    Value_1411B9F50* pFirst;                // 0x18
    void* pSecond;                          // 0x20
};

extern Deletable_000000014126A160* ObjectAddress_default_instance_;   // 0x0000000141E10268
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
sub_000000014122C650Res* sub_00000001411AC7D0(int nField, Value_1411B9F50* pValue, sub_000000014122C650Res* pOut);   // 0x00000001411AC7D0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
sub_000000014122C650Res* sub_0000000140711FE0(int nField, void* pValue, sub_000000014122C650Res* pOut);   // 0x0000000140711FE0

// 0x000000014126B7F0
sub_000000014122C650Res* sub_000000014126B7F0(Deletable_000000014126A160* pThis, sub_000000014122C650Res* pOut)
{
    if (pThis->nFirstByte & 1)
        pOut = sub_00000001411AC7D0(1, pThis->pFirst ? pThis->pFirst : ObjectAddress_default_instance_->pFirst, pOut);
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
        pOut = sub_0000000140711FE0(2, pThis->pSecond, pOut);
    if (pThis->tInner.pNode && pThis->tInner.pNode->p8)
        return pThis->tInner.Get(pOut);
    return pOut;
}
