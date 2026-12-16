// Writes the message's one sub-message field when it is set, then any unknown fields it carries.
struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Node_141218200
{
    void* p0;
    void* p8;
};

struct Metadata_141218200
{
    Node_141218200* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Message_141218200
{
    void* pVtbl;                    // 0x00
    Metadata_141218200 tMetadata;   // 0x08
    unsigned char nHasBits;         // 0x10
    IMessage* pSub;                 // 0x18
};

extern Message_141218200* g_0000000141E0FED8;   // 0x0000000141E0FED8
// iblis: differs this is the message's default instance; the field reads need its type

unsigned char* sub_000000014118EFD0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118EFD0

// 0x0000000141218200
unsigned char* sub_0000000141218200(Message_141218200* pThis, unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (pThis->nHasBits & 1)
    {
        IMessage* pMessage = pThis->pSub ? pThis->pSub : g_0000000141E0FED8->pSub;
        pOut = sub_000000014118EFD0(1, pMessage, pOut);
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pOut = pThis->tMetadata.Get(pOut);
    return pOut;
}
