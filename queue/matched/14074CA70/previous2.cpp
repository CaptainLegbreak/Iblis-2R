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

struct Strc_14074CA70
{
    void* p0;
    sub_000000014122C650Inner tInner;
    unsigned char nFlags;
    void* pSource;
    sub_000000014122C650Res* Get(sub_000000014122C650Res* pOut);
};

// 0x000000014074CA70
sub_000000014122C650Res* Strc_14074CA70::Get(sub_000000014122C650Res* pOut)
{
    if (nFlags & 1)
        pOut = ((sub_000000014122C650Res*)sub_0000000140713C40(1, *(const string*)pSource, (uint8*)pOut));
    if (tInner.pNode && tInner.pNode->p8)
        return tInner.Get(pOut);
    return pOut;
}
