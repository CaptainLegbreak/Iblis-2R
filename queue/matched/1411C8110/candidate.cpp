// 0x00000001411C8110: writes field 1 and optional field 2 (the default instance's value when unset), then the unknown fields.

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

struct Field2_1411ACBE0;

struct Default_1411ACBE0
{
    const void* pVtbl;                      // 0x00
    sub_000000014122C650Inner tInner;       // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    char unk0x14[4];
    void* pFirst;                           // 0x18
    Field2_1411ACBE0* pSecond;               // 0x20
};

extern Default_1411ACBE0* Attribute_default_instance_;   // 0x0000000141E0FB88
unsigned char* sub_00000001411C4B00(int nField, const Field2_1411ACBE0& tMessage, unsigned char* pTarget);   // 0x00000001411C4B00
struct uint8;
struct string;
uint8* sub_0000000140713C40(int field_number, const string& value, uint8* target);   // 0x0000000140713C40

// 0x00000001411C8110
sub_000000014122C650Res* sub_00000001411C8110(Default_1411ACBE0* pThis, sub_000000014122C650Res* pOut)
{
    if (pThis->nFirstByte & 1)
        pOut = ((sub_000000014122C650Res*)sub_0000000140713C40(1, *(const string*)pThis->pFirst, (uint8*)pOut));
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
        pOut = ((sub_000000014122C650Res*)sub_00000001411C4B00(2, *(const Field2_1411ACBE0*)(pThis->pSecond ? pThis->pSecond : Attribute_default_instance_->pSecond), (unsigned char*)pOut));
    if (pThis->tInner.pNode && pThis->tInner.pNode->p8)
        return pThis->tInner.Get(pOut);
    return pOut;
}
