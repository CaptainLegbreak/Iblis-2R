// Writes the message's one sub-message field when it is set, then any unknown fields it carries.
struct Sub_1411A2150;
struct Node_1411A2150
{
    void* p0;
    void* p8;
};

struct Metadata_1411A2150
{
    Node_1411A2150* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Message_1411A2150
{
    void* pVtbl;
    Metadata_1411A2150 tMetadata;   // 0x08
    unsigned char nHasBits;   // 0x10
    Sub_1411A2150* pSub;                // 0x18
};

extern Message_1411A2150* g_0000000141E0FA30;   // 0x0000000141E0FA30

unsigned char* sub_00000001411AD100(int nField, Sub_1411A2150* pMessage, unsigned char* pTarget);   // 0x00000001411AD100

// 0x00000001411A2150
unsigned char* sub_00000001411A2150(Message_1411A2150* pThis, unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (pThis->nHasBits & 1)
    {
        Sub_1411A2150* pMessage = pThis->pSub ? pThis->pSub : g_0000000141E0FA30->pSub;
        pOut = sub_00000001411AD100(1, pMessage, pOut);
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pOut = pThis->tMetadata.Get(pOut);
    return pOut;
}
