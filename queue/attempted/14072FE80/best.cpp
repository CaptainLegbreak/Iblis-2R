// Serializes a message with two string fields (1 and 2) and a bool field (3), then any unknown fields.
struct Node_14072FE80
{
    void* p0;
    void* p8;
};

struct Metadata_14072FE80
{
    Node_14072FE80* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

unsigned char* sub_0000000140711FE0(int nField, void* pSource, unsigned char* pTarget);   // 0x0000000140711FE0
unsigned char* sub_000000014071CC80(int nField, bool bValue, unsigned char* pTarget);   // 0x000000014071CC80

struct Message_14072FE80
{
    void* pVtbl;
    Metadata_14072FE80 tMetadata;               // 0x08
    unsigned int nFlags;                        // 0x10
    void* pFirst;                               // 0x18
    void* pSecond;                              // 0x20
    bool bThird;                                // 0x28
};

// 0x000000014072FE80
unsigned char* sub_000000014072FE80(Message_14072FE80* pThis, unsigned char* pTarget)
{
    if (static_cast<unsigned char>(pThis->nFlags) & 1)
        pTarget = sub_0000000140711FE0(1, pThis->pFirst, pTarget);
    if ((pThis->nFlags >> 1) & 1)
        pTarget = sub_0000000140711FE0(2, pThis->pSecond, pTarget);
    if ((pThis->nFlags >> 2) & 1)
        pTarget = sub_000000014071CC80(3, pThis->bThird, pTarget);
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        return pThis->tMetadata.Get(pTarget);
    return pTarget;
}
