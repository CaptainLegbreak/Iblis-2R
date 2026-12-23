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

struct Object_14129CB00
{
    void* pUnused00;                        // 0x00
    sub_000000014122C650Inner tInner;       // 0x08
    unsigned char nFlags;                   // 0x10
    char pad11[7];                          // 0x11
    void* pContext;                         // 0x18
};

struct uint8;
struct string;
uint8* sub_0000000140713C40(int field_number, const string& value, uint8* target);   // 0x0000000140713C40

// 0x000000014129CB00
sub_000000014122C650Res* sub_000000014129CB00(Object_14129CB00* pObject, sub_000000014122C650Res* pOut)
{
    if (pObject->nFlags & 1)
        pOut = ((sub_000000014122C650Res*)sub_0000000140713C40(3, *(const string*)pObject->pContext, (uint8*)pOut));

    if (pObject->tInner.pNode && pObject->tInner.pNode->p8)
        return pObject->tInner.Get(pOut);

    return pOut;
}
