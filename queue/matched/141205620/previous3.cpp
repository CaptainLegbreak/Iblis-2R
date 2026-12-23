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

struct Deletable_0000000141202AD0
{
    const void* pVtbl;                      // 0x00
    sub_000000014122C650Inner tInner;       // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    char unk0x14[4];
    Value_1411B9F50* pFirst;                // 0x18
    void* pSecond;                          // 0x20
};

extern Deletable_0000000141202AD0* SendOptions_default_instance_;   // 0x0000000141E0FE30
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
sub_000000014122C650Res* sub_000000014118E480(int nField, Value_1411B9F50* pValue, sub_000000014122C650Res* pOut);   // 0x000000014118E480
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
struct uint8;
struct string;
uint8* sub_0000000140713C40(int field_number, const string& value, uint8* target);   // 0x0000000140713C40

// 0x0000000141205620
sub_000000014122C650Res* sub_0000000141205620(Deletable_0000000141202AD0* pThis, sub_000000014122C650Res* pOut)
{
    if (pThis->nFirstByte & 1)
        pOut = sub_000000014118E480(1, pThis->pFirst ? pThis->pFirst : SendOptions_default_instance_->pFirst, pOut);
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
        pOut = ((sub_000000014122C650Res*)sub_0000000140713C40(2, *(const string*)pThis->pSecond, (uint8*)pOut));
    if (pThis->tInner.pNode && pThis->tInner.pNode->p8)
        return pThis->tInner.Get(pOut);
    return pOut;
}
