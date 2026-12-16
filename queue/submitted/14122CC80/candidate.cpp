// Writes the message's optional sub-message field 1 when it is set, then any unknown fields it carries.
struct Sub_14122CC80;
struct Node_14122CC80
{
    void* p0;
    void* p8;
};

struct Metadata_14122CC80
{
    Node_14122CC80* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Message_14122CC80
{
    void* pVtbl;
    Metadata_14122CC80 tMetadata;   // 0x08
    unsigned char nHasBits;   // 0x10
    Sub_14122CC80* pSub;   // 0x18
};

extern Message_14122CC80* g_0000000141E0FFE0;   // 0x0000000141E0FFE0
// iblis: differs this unit reads the default instance's sub-message pointer at 0x18

unsigned char* sub_000000014122E820(Message_14122CC80* pUnused, Sub_14122CC80* pMessage, unsigned char* pTarget);   // 0x000000014122E820
// iblis: differs non-original: LTCG folded the constant field number 1 into the callee, so the caller sets no rcx

// 0x000000014122CC80
unsigned char* sub_000000014122CC80(Message_14122CC80* pThis, unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (pThis->nHasBits & 1)
    {
        Sub_14122CC80* pMessage = pThis->pSub ? pThis->pSub : g_0000000141E0FFE0->pSub;
        pOut = sub_000000014122E820(pThis, pMessage, pOut);
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pOut = pThis->tMetadata.Get(pOut);
    return pOut;
}
