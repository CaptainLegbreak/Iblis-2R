// Computes the message's serialized size (its one sub-message field plus any unknown fields) and caches it.
struct Message;
extern Message* g_0000000141E0FE88;   // 0x0000000141E0FE88

struct Node_141216410
{
    void* p0;
    void* p8;
};

struct Metadata_141216410
{
    Node_141216410* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct Proto_141216410
{
    void* pVtbl;
    Metadata_141216410 tMetadata;    // 0x08
    unsigned int nHasBits;     // 0x10
    int nCachedSize;           // 0x14
    Proto_141216410* pField;         // 0x18
};

int sub_00000001411906D0(Proto_141216410* pMessage);   // 0x00000001411906D0

// 0x0000000141216410
int sub_0000000141216410(Proto_141216410* pThis)
{
    int nSize = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if (pThis->nHasBits & 1)
        {
            Proto_141216410* pMessage = pThis->pField ? pThis->pField : reinterpret_cast<Proto_141216410*>(g_0000000141E0FE88)->pField;
            nSize = sub_00000001411906D0(pMessage) + 1;
        }
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        nSize += pThis->tMetadata.Size();
    pThis->nCachedSize = nSize;
    return nSize;
}
