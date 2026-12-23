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

struct D2Object140C60CC0Strc
{
    void* pVtbl;
    Metadata_1411FA910 tMetadata;   // 0x08
    unsigned char nHasBits;   // 0x10
    Sub_1411FA910* pSub;   // 0x18
};

extern D2Object140C60CC0Strc* SubscribeResponse_default_instance_;   // 0x0000000141E0FDB8
// iblis: differs this unit reads the default instance's sub-message pointer at 0x18

unsigned char* sub_00000001411FE2A0(D2Object140C60CC0Strc* pUnused, Sub_1411FA910* pMessage, unsigned char* pTarget);   // 0x00000001411FE2A0
// iblis: differs non-original: LTCG folded the constant field number 1 into the callee, so the caller sets no rcx

// 0x00000001411FA910
unsigned char* sub_00000001411FA910(D2Object140C60CC0Strc* pThis, unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (pThis->nHasBits & 1)
    {
        Sub_1411FA910* pMessage = pThis->pSub ? pThis->pSub : SubscribeResponse_default_instance_->pSub;
        pOut = sub_00000001411FE2A0(pThis, pMessage, pOut);
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pOut = pThis->tMetadata.Get(pOut);
    return pOut;
}
