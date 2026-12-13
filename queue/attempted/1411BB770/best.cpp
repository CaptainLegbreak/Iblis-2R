// Writes every element of the message's repeated sub-message field, then any unknown fields it carries.
struct Sub_1411BB770;
struct Node_1411BB770
{
    void* p0;
    void* p8;
};

struct Metadata_1411BB770
{
    Node_1411BB770* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct RepeatedPtrField_1411BB770
{
    void* pArena;                       // 0x00
    Sub_1411BB770** ppElements;         // 0x08
    int nSize;                          // 0x10
    int nTotalSize;                     // 0x14
};

struct Message_1411BB770
{
    void* pVtbl;
    Metadata_1411BB770 tMetadata;       // 0x08
    RepeatedPtrField_1411BB770 tItems;  // 0x10
};

unsigned char* sub_00000001411C27D0(int nField, Sub_1411BB770* pMessage, unsigned char* pTarget);   // 0x00000001411C27D0

// 0x00000001411BB770
unsigned char* sub_00000001411BB770(Message_1411BB770* pThis, unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    for (int i = 0; i < pThis->tItems.nSize; i++)
        pOut = sub_00000001411C27D0(1, pThis->tItems.ppElements[i], pOut);
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pOut = pThis->tMetadata.Get(pOut);
    return pOut;
}
