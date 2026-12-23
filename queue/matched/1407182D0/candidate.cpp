// 0x00000001407182D0: writes a nested message as field 10: the tag, its cached size, its optional field 1, then its unknown fields.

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

struct uint8;
struct string;
uint8* sub_0000000140713C40(int field_number, const string& value, uint8* target);   // 0x0000000140713C40
unsigned char* sub_0000000140A6B9B0(unsigned int nValue, unsigned char* pTarget);   // 0x0000000140A6B9B0

struct Message_1407182D0
{
    void* pVtbl;                            // 0x00
    sub_000000014122C650Inner tInner;       // 0x08
    unsigned int nHasBits;                  // 0x10
    unsigned int nCachedSize;               // 0x14
    void* pFirst;                           // 0x18
};

// 0x00000001407182D0
unsigned char* sub_00000001407182D0(int nField, const Message_1407182D0* pMessage, unsigned char* pTarget)
{
    *pTarget++ = 0x52;
    unsigned int nSize = pMessage->nCachedSize;
    if (nSize < 0x80)
        *pTarget++ = (unsigned char)nSize;
    else
        pTarget = sub_0000000140A6B9B0(nSize, pTarget);
    if (pMessage->nHasBits & 1)
        pTarget = (unsigned char*)((sub_000000014122C650Res*)sub_0000000140713C40(1, *(const string*)pMessage->pFirst, (uint8*)((sub_000000014122C650Res*)pTarget)));
    sub_000000014122C650Inner* pInner = const_cast<sub_000000014122C650Inner*>(&pMessage->tInner);
    if (pInner->pNode && pInner->pNode->p8)
        return (unsigned char*)pInner->Get((sub_000000014122C650Res*)pTarget);
    return pTarget;
}
