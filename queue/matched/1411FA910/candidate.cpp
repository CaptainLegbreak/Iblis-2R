// Writes the message's optional sub-message field 1 when it is set, then any unknown fields it carries.
struct Sub_1411FA910;
struct Node_1411FA910
{
    void* p0;
    void* p8;
};

struct Metadata_1411FA910
{
    Node_1411FA910* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Message_1411FA910
{
    void* pVtbl;
    Metadata_1411FA910 tMetadata;   // 0x08
    unsigned char nHasBits;   // 0x10
    Sub_1411FA910* pSub;   // 0x18
};

extern Message_1411FA910* g_0000000141E0FDB8;   // 0x0000000141E0FDB8
// iblis: differs this unit reads the default instance's sub-message pointer at 0x18

unsigned char* sub_00000001411FE2A0(Message_1411FA910* pUnused, Sub_1411FA910* pMessage, unsigned char* pTarget);   // 0x00000001411FE2A0
// iblis: differs non-original: LTCG folded the constant field number 1 into the callee, so the caller sets no rcx

// 0x00000001411FA910
unsigned char* sub_00000001411FA910(Message_1411FA910* pThis, unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (pThis->nHasBits & 1)
    {
        Sub_1411FA910* pMessage = pThis->pSub ? pThis->pSub : g_0000000141E0FDB8->pSub;
        pOut = sub_00000001411FE2A0(pThis, pMessage, pOut);
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pOut = pThis->tMetadata.Get(pOut);
    return pOut;
}
