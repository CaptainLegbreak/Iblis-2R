// Ported by tools/clone_port.py from the verified 0x00000001411A2150 (sub_00000001411A2150): the same code once relocations are masked.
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

extern Message_1411A2150* g_0000000141DEB8C8;   // 0x0000000141DEB8C8
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

unsigned char* sub_000000014075AB50(int nField, Sub_1411A2150* pMessage, unsigned char* pTarget);   // 0x000000014075AB50
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// 0x0000000140D71D80
unsigned char* sub_0000000140D71D80(Message_1411A2150* pThis, unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (pThis->nHasBits & 1)
    {
        Sub_1411A2150* pMessage = pThis->pSub ? pThis->pSub : g_0000000141DEB8C8->pSub;
        pOut = sub_000000014075AB50(1, pMessage, pOut);
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pOut = pThis->tMetadata.Get(pOut);
    return pOut;
}
