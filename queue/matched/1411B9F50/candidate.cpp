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

struct IMessage;

struct Message
{
    const void* pVtbl;                      // 0x00
    sub_000000014122C650Inner tInner;       // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; };   // 0x10
    char unk0x14[4];
    IMessage* pFirst;                // 0x18
    void* pSecond;                          // 0x20
};

extern Message* DestroySessionRequest_default_instance_;   // 0x0000000141E0FAE8
unsigned char* sub_00000001411C24E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001411C24E0
struct uint8;
struct string;
uint8* sub_0000000140713C40(int field_number, const string& value, uint8* target);   // 0x0000000140713C40

// 0x00000001411B9F50
sub_000000014122C650Res* sub_00000001411B9F50(Message* pThis, sub_000000014122C650Res* pOut)
{
    if (pThis->nFirstByte & 1)
        pOut = ((sub_000000014122C650Res*)sub_00000001411C24E0(1, pThis->pFirst ? pThis->pFirst : DestroySessionRequest_default_instance_->pFirst, (unsigned char*)pOut));
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
        pOut = ((sub_000000014122C650Res*)sub_0000000140713C40(2, *(const string*)pThis->pSecond, (uint8*)pOut));
    if (pThis->tInner.pNode && pThis->tInner.pNode->p8)
        return pThis->tInner.Get(pOut);
    return pOut;
}
