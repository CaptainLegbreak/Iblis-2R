struct Node_14129CB00
{
    void* pUnused00;                        // 0x00
    void* pValue;                           // 0x08
};

struct Holder_14129CB00
{
    Node_14129CB00* pNode;                  // 0x00
};

struct Object_14129CB00
{
    void* pUnused00;                        // 0x00
    Holder_14129CB00 tHolder;               // 0x08
    unsigned char nFlags;                   // 0x10
    char pad11[7];                          // 0x11
    void* pContext;                         // 0x18
};

void* sub_0000000140713C40(int nType, void* pContext, void* pDefault);   // 0x0000000140713C40
void* sub_0000000140A6CCA0(Holder_14129CB00* pHolder, void* pDefault);   // 0x0000000140A6CCA0

// 0x000000014129CB00
void* sub_000000014129CB00(Object_14129CB00* pObject, void* pDefault)
{
    if (pObject->nFlags & 1)
        pDefault = sub_0000000140713C40(3, pObject->pContext, pDefault);

    Holder_14129CB00* pHolder = &pObject->tHolder;
    if (pHolder->pNode && pHolder->pNode->pValue)
        return sub_0000000140A6CCA0(pHolder, pDefault);

    return pDefault;
}
