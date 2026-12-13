// Computes the message's serialized size (its one sub-message field plus any unknown fields) and caches it.
struct Deletable_000000014122BDE0;
extern Deletable_000000014122BDE0* g_0000000141E0FFE0;   // 0x0000000141E0FFE0

struct Node_14122CCE0
{
    void* p0;
    void* p8;
};

struct Metadata_14122CCE0
{
    Node_14122CCE0* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct Proto_14122CCE0
{
    void* pVtbl;
    Metadata_14122CCE0 tMetadata;    // 0x08
    unsigned int nHasBits;     // 0x10
    int nCachedSize;           // 0x14
    Proto_14122CCE0* pField;         // 0x18
};

int sub_000000014122E8D0(Proto_14122CCE0* pMessage);   // 0x000000014122E8D0

// 0x000000014122CCE0
int sub_000000014122CCE0(Proto_14122CCE0* pThis)
{
    int nSize = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if (pThis->nHasBits & 1)
        {
            Proto_14122CCE0* pMessage = pThis->pField ? pThis->pField : reinterpret_cast<Proto_14122CCE0*>(g_0000000141E0FFE0)->pField;
            nSize = sub_000000014122E8D0(pMessage) + 1;
        }
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        nSize += pThis->tMetadata.Size();
    pThis->nCachedSize = nSize;
    return nSize;
}
