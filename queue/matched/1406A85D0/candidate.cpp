// 0x00000001406A85D0: writes a nested message as field 10: the tag, its cached size, its optional field 1, then its unknown fields.

struct sub_00000001411A7DE0Node
{
    void* p0;
    void* p8;
};

struct sub_00000001411A7DE0Res
{
    void* p0;
    void* p8;
};

struct sub_00000001411A7DE0Inner
{
    sub_00000001411A7DE0Node* pNode;
    sub_00000001411A7DE0Res* Get(sub_00000001411A7DE0Res* pOut);   // 0x00000001409F2F90
};

struct uint8;
struct string;
uint8* sub_00000001406A3F40(int field_number, const string& value, uint8* target);   // 0x00000001406A3F40
unsigned char* sub_00000001409F1CA0(unsigned int nValue, unsigned char* pTarget);   // 0x00000001409F1CA0

struct Message_1406A85D0
{
    void* pVtbl;                            // 0x00
    sub_00000001411A7DE0Inner tInner;       // 0x08
    unsigned int nHasBits;                  // 0x10
    unsigned int nCachedSize;               // 0x14
    void* pFirst;                           // 0x18
};

// 0x00000001406A85D0
unsigned char* sub_00000001406A85D0(int nField, const Message_1406A85D0* pMessage, unsigned char* pTarget)
{
    *pTarget++ = 0x52;
    unsigned int nSize = pMessage->nCachedSize;
    if (nSize < 0x80)
        *pTarget++ = (unsigned char)nSize;
    else
        pTarget = sub_00000001409F1CA0(nSize, pTarget);
    if (pMessage->nHasBits & 1)
        pTarget = (unsigned char*)((sub_00000001411A7DE0Res*)sub_00000001406A3F40(1, *(const string*)pMessage->pFirst, (uint8*)((sub_00000001411A7DE0Res*)pTarget)));
    sub_00000001411A7DE0Inner* pInner = const_cast<sub_00000001411A7DE0Inner*>(&pMessage->tInner);
    if (pInner->pNode && pInner->pNode->p8)
        return (unsigned char*)pInner->Get((sub_00000001411A7DE0Res*)pTarget);
    return pTarget;
}
