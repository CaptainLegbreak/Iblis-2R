// Serializes a message with three optional fields (1, 2 and 3) into the output buffer, then any unknown fields.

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

sub_00000001411A7DE0Res* sub_00000001406A22E0(int nField, void* pSource, sub_00000001411A7DE0Res* pOut);   // 0x00000001406A22E0
struct uint8;
struct string;
uint8* sub_00000001406A3F40(int field_number, const string& value, uint8* target);   // 0x00000001406A3F40

struct Strc_1412081B0
{
    void* p0;
    sub_00000001411A7DE0Inner tInner;       // 0x08
    unsigned int nFlags;                    // 0x10
    void* pFirst;                           // 0x18
    void* pSecond;                          // 0x20
    void* pThird;                           // 0x28
    sub_00000001411A7DE0Res* Get(sub_00000001411A7DE0Res* pOut);
};

// 0x00000001412081B0
sub_00000001411A7DE0Res* Strc_1412081B0::Get(sub_00000001411A7DE0Res* pOut)
{
    if (static_cast<unsigned char>(nFlags) & 1)
        pOut = ((sub_00000001411A7DE0Res*)sub_00000001406A3F40(1, *(const string*)pFirst, (uint8*)pOut));
    bool bSecond = (nFlags >> 1) & 1;
    if (bSecond)
        pOut = ((sub_00000001411A7DE0Res*)sub_00000001406A3F40(2, *(const string*)pSecond, (uint8*)pOut));
    bool bThird = (nFlags >> 2) & 1;
    if (bThird)
        pOut = ((sub_00000001411A7DE0Res*)sub_00000001406A3F40(3, *(const string*)pThird, (uint8*)pOut));
    if (tInner.pNode && tInner.pNode->p8)
        return tInner.Get(pOut);
    return pOut;
}
