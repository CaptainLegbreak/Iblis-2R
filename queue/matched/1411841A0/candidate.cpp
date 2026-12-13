// Writes the message's one sub-message field when it is set, then any unknown fields it carries.
struct Sub_1411841A0;
struct Node_1411841A0
{
    void* p0;
    void* p8;
};

struct Metadata_1411841A0
{
    Node_1411841A0* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Message_1411841A0
{
    void* pVtbl;
    Metadata_1411841A0 tMetadata;   // 0x08
    unsigned char nHasBits;   // 0x10
    Sub_1411841A0* pSub;                // 0x18
};

extern Message_1411841A0* g_0000000141E0F8B0;   // 0x0000000141E0F8B0

unsigned char* sub_00000001411905F0(int nField, Sub_1411841A0* pMessage, unsigned char* pTarget);   // 0x00000001411905F0

// 0x00000001411841A0
unsigned char* sub_00000001411841A0(Message_1411841A0* pThis, unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (pThis->nHasBits & 1)
    {
        Sub_1411841A0* pMessage = pThis->pSub ? pThis->pSub : g_0000000141E0F8B0->pSub;
        pOut = sub_00000001411905F0(8, pMessage, pOut);
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pOut = pThis->tMetadata.Get(pOut);
    return pOut;
}
